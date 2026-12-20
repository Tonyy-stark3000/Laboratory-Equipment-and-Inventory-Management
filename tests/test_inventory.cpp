
#include <gtest/gtest.h>
#include <climits>

extern "C" {
#include "inventory.h"
#include "lab.h"
}

// Test fixture
class InventoryTest : public ::testing::Test {
protected:
    AppData_t data{};

    void SetUp() override {
        Lab_t lab1{};
        strcpy(lab1.lab_id, "LAB01");
        strcpy(lab1.lab_name, "Electronics Lab");
        strcpy(lab1.building, "Building A");
        ASSERT_EQ(addLab(&data, &lab1), STATUS_SUCCESS);

        Lab_t lab2{};
        strcpy(lab2.lab_id, "LAB02");
        strcpy(lab2.lab_name, "Digital Lab");
        strcpy(lab2.building, "Building B");
        ASSERT_EQ(addLab(&data, &lab2), STATUS_SUCCESS);
    }

    Component_t createComponent(
        const char* id = "RES001",
        const char* lab = "LAB01",
        const char* name = "Resistor",
        int quantity = 100,
        int minimum = 10
    ) {
        Component_t component{};

        strcpy(component.component_id, id);
        strcpy(component.lab_id, lab);
        strcpy(component.name, name);
        strcpy(component.category, "Passive");
        strcpy(component.specification, "1K Ohm");
        component.quantity = quantity;
        component.minimum_stock = minimum;

        return component;
    }
};

// 1. Add component successfully
TEST_F(InventoryTest, AddComponentSuccessfully) {
    Component_t component = createComponent();

    EXPECT_EQ(addComponent(&data, &component), STATUS_SUCCESS);
    EXPECT_EQ(data.component_count, 1);
}

// 2. Null data pointer
TEST_F(InventoryTest, AddComponentWithNullData) {
    Component_t component = createComponent();

    EXPECT_EQ(addComponent(nullptr, &component), STATUS_INVALID_INPUT);
}

// 3. Null component pointer
TEST_F(InventoryTest, AddComponentWithNullComponent) {
    EXPECT_EQ(addComponent(&data, nullptr), STATUS_INVALID_INPUT);
}

// 4. Invalid component ID
TEST_F(InventoryTest, AddComponentWithInvalidId) {
    Component_t component = createComponent("INVALID@ID");

    EXPECT_EQ(addComponent(&data, &component), STATUS_INVALID_INPUT);
}

// 5. Empty component name
TEST_F(InventoryTest, AddComponentWithEmptyName) {
    Component_t component = createComponent();
    component.name[0] = '\0';

    EXPECT_EQ(addComponent(&data, &component), STATUS_INVALID_INPUT);
}

// 6. Non-existent laboratory
TEST_F(InventoryTest, AddComponentToNonExistingLab) {
    Component_t component = createComponent("RES002", "LAB99");

    EXPECT_EQ(addComponent(&data, &component), STATUS_NOT_FOUND);
}

// 7. Duplicate component in same lab
TEST_F(InventoryTest, RejectDuplicateComponentInSameLab) {
    Component_t component = createComponent();

    ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);
    EXPECT_EQ(addComponent(&data, &component), STATUS_DUPLICATE);
}

// 8. Same component ID in different labs
TEST_F(InventoryTest, AllowSameComponentInDifferentLabs) {
    Component_t component1 = createComponent("RES001", "LAB01");
    Component_t component2 = createComponent("RES001", "LAB02");

    EXPECT_EQ(addComponent(&data, &component1), STATUS_SUCCESS);
    EXPECT_EQ(addComponent(&data, &component2), STATUS_SUCCESS);
    EXPECT_EQ(data.component_count, 2);
}

// 9. Negative initial quantity
TEST_F(InventoryTest, RejectNegativeQuantity) {
    Component_t component = createComponent("RES002", "LAB01", "Resistor", -5);

    EXPECT_EQ(addComponent(&data, &component), STATUS_INVALID_INPUT);
}

// 10. Negative minimum stock
TEST_F(InventoryTest, RejectNegativeMinimumStock) {
    Component_t component = createComponent();
    component.minimum_stock = -1;

    EXPECT_EQ(addComponent(&data, &component), STATUS_INVALID_INPUT);
}

// 11. Find existing component
TEST_F(InventoryTest, FindExistingComponent) {
    Component_t component = createComponent();
    ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);

    Component_t* found = findComponent(&data, "RES001", "LAB01");

    ASSERT_NE(found, nullptr);
    EXPECT_STREQ(found->name, "Resistor");
}

// 12. Find component in correct lab
TEST_F(InventoryTest, FindComponentInCorrectLab) {
    Component_t component1 = createComponent("RES001", "LAB01");
    Component_t component2 = createComponent("RES001", "LAB02");

    ASSERT_EQ(addComponent(&data, &component1), STATUS_SUCCESS);
    ASSERT_EQ(addComponent(&data, &component2), STATUS_SUCCESS);

    Component_t* found = findComponent(&data, "RES001", "LAB02");

    ASSERT_NE(found, nullptr);
    EXPECT_STREQ(found->lab_id, "LAB02");
}

// 13. Find non-existing component
TEST_F(InventoryTest, FindNonExistingComponent) {
    EXPECT_EQ(findComponent(&data, "RES999", "LAB01"), nullptr);
}

// 14. Low stock when quantity equals minimum
TEST_F(InventoryTest, DetectLowStockAtMinimumLevel) {
    Component_t component = createComponent("RES001", "LAB01", "Resistor", 10, 10);

    EXPECT_TRUE(checkLowStock(&component));
}

// 15. Low stock when quantity is below minimum
TEST_F(InventoryTest, DetectLowStockBelowMinimum) {
    Component_t component = createComponent("RES001", "LAB01", "Resistor", 5, 10);

    EXPECT_TRUE(checkLowStock(&component));
}

// 16. Stock is not low
TEST_F(InventoryTest, StockAboveMinimumIsNotLow) {
    Component_t component = createComponent();

    EXPECT_FALSE(checkLowStock(&component));
}

// 17. Null component in low stock check
TEST_F(InventoryTest, CheckLowStockWithNullPointer) {
    EXPECT_FALSE(checkLowStock(nullptr));
}

// 18. Increase stock
TEST_F(InventoryTest, IncreaseComponentStock) {
    Component_t component = createComponent();
    ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);

    EXPECT_EQ(updateComponentStock(&data, "RES001", "LAB01", 50), STATUS_SUCCESS);
    EXPECT_EQ(findComponent(&data, "RES001", "LAB01")->quantity, 150);
}

// 19. Decrease stock
TEST_F(InventoryTest, DecreaseComponentStock) {
    Component_t component = createComponent();
    ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);

    EXPECT_EQ(updateComponentStock(&data, "RES001", "LAB01", -30), STATUS_SUCCESS);
    EXPECT_EQ(findComponent(&data, "RES001", "LAB01")->quantity, 70);
}

// 20. Reject stock reduction below zero
TEST_F(InventoryTest, RejectInsufficientStock) {
    Component_t component = createComponent();
    ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);

    EXPECT_EQ(updateComponentStock(&data, "RES001", "LAB01", -150),
              STATUS_INSUFFICIENT_STOCK);

    EXPECT_EQ(findComponent(&data, "RES001", "LAB01")->quantity, 100);
}

// 21. Update non-existing component
TEST_F(InventoryTest, UpdateNonExistingComponent) {
    EXPECT_EQ(updateComponentStock(&data, "RES999", "LAB01", 10),
              STATUS_NOT_FOUND);
}

// 22. Update stock with zero change
TEST_F(InventoryTest, UpdateStockWithZeroChange) {
    Component_t component = createComponent();
    ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);

    EXPECT_EQ(updateComponentStock(&data, "RES001", "LAB01", 0), STATUS_SUCCESS);
    EXPECT_EQ(findComponent(&data, "RES001", "LAB01")->quantity, 100);
}

// 23. Reject integer overflow
TEST_F(InventoryTest, RejectStockIntegerOverflow) {
    Component_t component = createComponent(
        "RES001", "LAB01", "Resistor", INT_MAX
    );
    ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);

    EXPECT_EQ(updateComponentStock(&data, "RES001", "LAB01", 1),
              STATUS_INVALID_INPUT);

    EXPECT_EQ(findComponent(&data, "RES001", "LAB01")->quantity, INT_MAX);
}

// 24. Count components in a laboratory
TEST_F(InventoryTest, CountComponentsByLab) {
    Component_t c1 = createComponent("RES001", "LAB01");
    Component_t c2 = createComponent("CAP001", "LAB01", "Capacitor");
    Component_t c3 = createComponent("RES002", "LAB02");

    ASSERT_EQ(addComponent(&data, &c1), STATUS_SUCCESS);
    ASSERT_EQ(addComponent(&data, &c2), STATUS_SUCCESS);
    ASSERT_EQ(addComponent(&data, &c3), STATUS_SUCCESS);

    EXPECT_EQ(countComponentsByLab(&data, "LAB01"), 2);
    EXPECT_EQ(countComponentsByLab(&data, "LAB02"), 1);
}

// 25. Count components in empty laboratory
TEST_F(InventoryTest, CountComponentsInEmptyLab) {
    EXPECT_EQ(countComponentsByLab(&data, "LAB01"), 0);
}

// 26. Count components in non-existing laboratory
TEST_F(InventoryTest, CountComponentsInNonExistingLab) {
    EXPECT_EQ(countComponentsByLab(&data, "LAB99"), -1);
}

// 27. Component capacity limit
TEST_F(InventoryTest, RejectComponentWhenCapacityFull) {
    for (int i = 0; i < MAX_COMPONENTS; i++) {
        char id[ID_LEN];
        snprintf(id, sizeof(id), "C%04d", i);

        Component_t component = createComponent(id);
        ASSERT_EQ(addComponent(&data, &component), STATUS_SUCCESS);
    }

    Component_t extra = createComponent("EXTRA01");

    EXPECT_EQ(addComponent(&data, &extra), STATUS_CAPACITY_FULL);
    EXPECT_EQ(data.component_count, MAX_COMPONENTS);
}
