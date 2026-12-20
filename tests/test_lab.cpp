
#include <gtest/gtest.h>
#include <cstring>

extern "C"
{
    #include "/mnt/d/Coding/Mini_Project/include/lab.h"
}

/* Helper function to create a valid lab record. */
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

/* Lab ID validation tests */

TEST(LabValidationTest, AcceptsValidLabId)
{
    EXPECT_TRUE(isLabIdValid("LAB001"));
}

TEST(LabValidationTest, AcceptsHyphenAndUnderscore)
{
    EXPECT_TRUE(isLabIdValid("LAB_01-A"));
}

TEST(LabValidationTest, RejectsEmptyLabId)
{
    EXPECT_FALSE(isLabIdValid(""));
}

TEST(LabValidationTest, RejectsNullLabId)
{
    EXPECT_FALSE(isLabIdValid(nullptr));
}

TEST(LabValidationTest, RejectsInvalidCharacters)
{
    EXPECT_FALSE(isLabIdValid("LAB 001"));
    EXPECT_FALSE(isLabIdValid("LAB@001"));
}

TEST(LabValidationTest, RejectsOverlengthLabId)
{
    EXPECT_FALSE(isLabIdValid("LABORATORY_12345"));
}

/* Lab addition tests */

TEST(LabAdditionTest, AddsValidLab)
{
    AppData_t data = {};
    Lab_t lab = createLab("LAB001", "Electronics Lab", "Block A");

    EXPECT_EQ(addLab(&data, &lab), STATUS_SUCCESS);
    EXPECT_EQ(data.lab_count, 1);
    EXPECT_STREQ(data.labs[0].lab_id, "LAB001");
}

TEST(LabAdditionTest, RejectsDuplicateLabId)
{
    AppData_t data = {};

    Lab_t lab1 = createLab("LAB001", "Electronics Lab", "Block A");
    Lab_t lab2 = createLab("LAB001", "Communication Lab", "Block B");

    EXPECT_EQ(addLab(&data, &lab1), STATUS_SUCCESS);
    EXPECT_EQ(addLab(&data, &lab2), STATUS_DUPLICATE);

    EXPECT_EQ(data.lab_count, 1);
}

TEST(LabAdditionTest, RejectsEmptyLabName)
{
    AppData_t data = {};
    Lab_t lab = createLab("LAB001", "", "Block A");

    EXPECT_EQ(addLab(&data, &lab), STATUS_INVALID_INPUT);
    EXPECT_EQ(data.lab_count, 0);
}

TEST(LabAdditionTest, RejectsEmptyBuilding)
{
    AppData_t data = {};
    Lab_t lab = createLab("LAB001", "Electronics Lab", "");

    EXPECT_EQ(addLab(&data, &lab), STATUS_INVALID_INPUT);
    EXPECT_EQ(data.lab_count, 0);
}

TEST(LabAdditionTest, RejectsNullPointers)
{
    AppData_t data = {};
    Lab_t lab = createLab("LAB001", "Electronics Lab", "Block A");

    EXPECT_EQ(addLab(nullptr, &lab), STATUS_INVALID_INPUT);
    EXPECT_EQ(addLab(&data, nullptr), STATUS_INVALID_INPUT);
}

/* Lab search tests */

TEST(LabSearchTest, FindsExistingLab)
{
    AppData_t data = {};
    Lab_t lab = createLab("LAB001", "Electronics Lab", "Block A");

    addLab(&data, &lab);

    Lab_t *found = findLabById(&data, "LAB001");

    ASSERT_NE(found, nullptr);
    EXPECT_STREQ(found->lab_name, "Electronics Lab");
}

TEST(LabSearchTest, ReturnsNullForMissingLab)
{
    AppData_t data = {};
    Lab_t lab = createLab("LAB001", "Electronics Lab", "Block A");

    addLab(&data, &lab);

    EXPECT_EQ(findLabById(&data, "LAB999"), nullptr);
}

TEST(LabSearchTest, RejectsInvalidApplicationState)
{
    AppData_t data = {};
    data.lab_count = MAX_LABS + 1;

    EXPECT_EQ(findLabById(&data, "LAB001"), nullptr);
    EXPECT_EQ(addLab(&data, nullptr), STATUS_INVALID_INPUT);

    Lab_t lab = createLab("LAB001", "Electronics Lab", "Block A");

    EXPECT_EQ(addLab(&data, &lab), STATUS_INVALID_STATE);
}

/* Capacity test */

TEST(LabAdditionTest, RejectsLabWhenCapacityIsFull)
{
    AppData_t data = {};

    for (int i = 0; i < MAX_LABS; i++)
    {
        Lab_t lab = {};

        std::snprintf(
            lab.lab_id,
            ID_LEN,
            "LAB%03d",
            i + 1
        );

        std::strncpy(
            lab.lab_name,
            "Electronics Lab",
            NAME_LEN - 1
        );

        std::strncpy(
            lab.building,
            "Block A",
            BUILDING_LEN - 1
        );

        ASSERT_EQ(addLab(&data, &lab), STATUS_SUCCESS);
    }

    Lab_t extraLab = createLab(
        "LAB011",
        "Extra Lab",
        "Block B"
    );

    EXPECT_EQ(addLab(&data, &extraLab), STATUS_CAPACITY_FULL);
    EXPECT_EQ(data.lab_count, MAX_LABS);
}
