
#include <gtest/gtest.h>
#include <cstring>
#include <cstdio>

extern "C"
{
    #include "/mnt/d/Coding/Mini_Project/include/equipment.h"
    #include "/mnt/d/Coding/Mini_Project/include/lab.h"
}

/* Helper function to create a valid lab. */
static Lab_t createLab(
    const char *id,
    const char *name,
    const char *building)
{
    Lab_t lab = {};

    std::strncpy(lab.lab_id, id, ID_LEN - 1);
    std::strncpy(lab.lab_name, name, NAME_LEN - 1);
    std::strncpy(lab.building, building, BUILDING_LEN - 1);

    return lab;
}

/* Helper function to create valid equipment. */
static Equipment_t createEquipment(
    const char *id,
    const char *lab_id,
    const char *name,
    const char *category)
{
    Equipment_t equipment = {};

    std::strncpy(equipment.equipment_id, id, ID_LEN - 1);
    std::strncpy(equipment.lab_id, lab_id, ID_LEN - 1);
    std::strncpy(equipment.name, name, NAME_LEN - 1);
    std::strncpy(equipment.category, category, CATEGORY_LEN - 1);

    equipment.status = EQUIPMENT_AVAILABLE;

    return equipment;
}

/* Helper function to initialise test data with two labs. */
static void setupLabs(AppData_t *data)
{
    Lab_t lab1 = createLab(
        "LAB001", "Electronics Lab", "Block A"
    );

    Lab_t lab2 = createLab(
        "LAB002", "Communication Lab", "Block B"
    );

    addLab(data, &lab1);
    addLab(data, &lab2);
}

/* Equipment addition tests */

TEST(EquipmentAdditionTest, AddsValidEquipment)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ001", "LAB001", "Digital Multimeter", "Measuring Instrument"
    );

    EXPECT_EQ(addEquipment(&data, &equipment), STATUS_SUCCESS);
    EXPECT_EQ(data.equipment_count, 1);
    EXPECT_STREQ(data.equipment[0].equipment_id, "EQ001");
}

TEST(EquipmentAdditionTest, RejectsDuplicateEquipmentId)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t eq1 = createEquipment(
        "EQ001", "LAB001", "Digital Multimeter", "Measuring Instrument"
    );

    Equipment_t eq2 = createEquipment(
        "EQ001", "LAB002", "Digital Multimeter", "Measuring Instrument"
    );

    EXPECT_EQ(addEquipment(&data, &eq1), STATUS_SUCCESS);
    EXPECT_EQ(addEquipment(&data, &eq2), STATUS_DUPLICATE);

    EXPECT_EQ(data.equipment_count, 1);
}

TEST(EquipmentAdditionTest, AllowsSameEquipmentTypeInDifferentLabs)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t eq1 = createEquipment(
        "EQ001", "LAB001", "Digital Multimeter", "Measuring Instrument"
    );

    Equipment_t eq2 = createEquipment(
        "EQ002", "LAB002", "Digital Multimeter", "Measuring Instrument"
    );

    EXPECT_EQ(addEquipment(&data, &eq1), STATUS_SUCCESS);
    EXPECT_EQ(addEquipment(&data, &eq2), STATUS_SUCCESS);

    EXPECT_EQ(data.equipment_count, 2);
}

TEST(EquipmentAdditionTest, RejectsEquipmentForNonexistentLab)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ001", "LAB999", "Oscilloscope", "Measuring Instrument"
    );

    EXPECT_EQ(addEquipment(&data, &equipment), STATUS_NOT_FOUND);
    EXPECT_EQ(data.equipment_count, 0);
}

TEST(EquipmentAdditionTest, RejectsInvalidEquipmentId)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ 001", "LAB001", "Oscilloscope", "Measuring Instrument"
    );

    EXPECT_EQ(addEquipment(&data, &equipment), STATUS_INVALID_INPUT);
}

TEST(EquipmentAdditionTest, RejectsEmptyEquipmentName)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ001", "LAB001", "", "Measuring Instrument"
    );

    EXPECT_EQ(addEquipment(&data, &equipment), STATUS_INVALID_INPUT);
}

TEST(EquipmentAdditionTest, RejectsEmptyCategory)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ001", "LAB001", "Oscilloscope", ""
    );

    EXPECT_EQ(addEquipment(&data, &equipment), STATUS_INVALID_INPUT);
}

TEST(EquipmentAdditionTest, RejectsNonAvailableInitialStatus)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ001", "LAB001", "Oscilloscope", "Measuring Instrument"
    );

    equipment.status = EQUIPMENT_FAULTY;

    EXPECT_EQ(addEquipment(&data, &equipment), STATUS_INVALID_STATE);
}

TEST(EquipmentAdditionTest, RejectsNullPointers)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ001", "LAB001", "Oscilloscope", "Measuring Instrument"
    );

    EXPECT_EQ(addEquipment(nullptr, &equipment), STATUS_INVALID_INPUT);
    EXPECT_EQ(addEquipment(&data, nullptr), STATUS_INVALID_INPUT);
}

TEST(EquipmentAdditionTest, RejectsEquipmentWhenCapacityIsFull)
{
    AppData_t data = {};
    setupLabs(&data);

    for (int i = 0; i < MAX_EQUIPMENT; i++)
    {
        char id[ID_LEN];

        std::snprintf(id, sizeof(id), "EQ%03d", i + 1);

        Equipment_t equipment = createEquipment(
            id, "LAB001", "Test Equipment", "Testing"
        );

        ASSERT_EQ(addEquipment(&data, &equipment), STATUS_SUCCESS);
    }

    Equipment_t extra = createEquipment(
        "EQ999", "LAB001", "Extra Equipment", "Testing"
    );

    EXPECT_EQ(addEquipment(&data, &extra), STATUS_CAPACITY_FULL);
    EXPECT_EQ(data.equipment_count, MAX_EQUIPMENT);
}

/* Equipment search tests */

TEST(EquipmentSearchTest, FindsExistingEquipment)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t equipment = createEquipment(
        "EQ001", "LAB001", "Digital Multimeter", "Measuring Instrument"
    );

    addEquipment(&data, &equipment);

    Equipment_t *found = findEquipmentById(&data, "EQ001");

    ASSERT_NE(found, nullptr);
    EXPECT_STREQ(found->name, "Digital Multimeter");
}

TEST(EquipmentSearchTest, ReturnsNullForMissingEquipment)
{
    AppData_t data = {};
    setupLabs(&data);

    EXPECT_EQ(findEquipmentById(&data, "EQ999"), nullptr);
}

TEST(EquipmentSearchTest, RejectsNullOrInvalidInput)
{
    AppData_t data = {};

    EXPECT_EQ(findEquipmentById(nullptr, "EQ001"), nullptr);
    EXPECT_EQ(findEquipmentById(&data, nullptr), nullptr);
    EXPECT_EQ(findEquipmentById(&data, "EQ 001"), nullptr);
}

TEST(EquipmentSearchTest, RejectsInvalidApplicationState)
{
    AppData_t data = {};
    data.equipment_count = MAX_EQUIPMENT + 1;

    EXPECT_EQ(findEquipmentById(&data, "EQ001"), nullptr);
}

/* Equipment counting tests */

TEST(EquipmentCountTest, CountsEquipmentInSpecificLab)
{
    AppData_t data = {};
    setupLabs(&data);

    Equipment_t eq1 = createEquipment(
        "EQ001", "LAB001", "Oscilloscope", "Measuring Instrument"
    );

    Equipment_t eq2 = createEquipment(
        "EQ002", "LAB001", "Digital Multimeter", "Measuring Instrument"
    );

    Equipment_t eq3 = createEquipment(
        "EQ003", "LAB002", "Function Generator", "Signal Generator"
    );

    addEquipment(&data, &eq1);
    addEquipment(&data, &eq2);
    addEquipment(&data, &eq3);

    EXPECT_EQ(countEquipmentByLab(&data, "LAB001"), 2);
    EXPECT_EQ(countEquipmentByLab(&data, "LAB002"), 1);
}

TEST(EquipmentCountTest, ReturnsZeroWhenLabHasNoEquipment)
{
    AppData_t data = {};
    setupLabs(&data);

    EXPECT_EQ(countEquipmentByLab(&data, "LAB001"), 0);
}

TEST(EquipmentCountTest, ReturnsMinusOneForNonexistentLab)
{
    AppData_t data = {};
    setupLabs(&data);

    EXPECT_EQ(countEquipmentByLab(&data, "LAB999"), -1);
}

TEST(EquipmentCountTest, RejectsInvalidInput)
{
    AppData_t data = {};

    EXPECT_EQ(countEquipmentByLab(nullptr, "LAB001"), -1);
    EXPECT_EQ(countEquipmentByLab(&data, nullptr), -1);
    EXPECT_EQ(countEquipmentByLab(&data, "LAB 001"), -1);
}

TEST(EquipmentCountTest, RejectsInvalidApplicationState)
{
    AppData_t data = {};
    setupLabs(&data);

    data.equipment_count = MAX_EQUIPMENT + 1;

    EXPECT_EQ(countEquipmentByLab(&data, "LAB001"), -1);
}
