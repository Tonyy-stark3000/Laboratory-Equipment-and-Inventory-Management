
#include <gtest/gtest.h>
#include "storage.h"

#include <cstring>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

class StorageTest : public ::testing::Test {
protected:
    AppData_t data{};
    const char *directory = "build/storage_test_data";

    void SetUp() override {
        fs::remove_all(directory);
        fs::create_directories(directory);

        // Sample laboratory
        std::strcpy(data.labs[0].lab_id, "LAB01");
        std::strcpy(data.labs[0].lab_name, "Electronics Lab");
        std::strcpy(data.labs[0].building, "Building A");
        data.lab_count = 1;

        // Sample equipment
        std::strcpy(data.equipment[0].equipment_id, "EQ001");
        std::strcpy(data.equipment[0].lab_id, "LAB01");
        std::strcpy(data.equipment[0].name, "Digital Multimeter");
        std::strcpy(data.equipment[0].category, "Measurement");
        data.equipment[0].status = EQUIPMENT_AVAILABLE;
        data.equipment_count = 1;

        // Sample maintenance record
        std::strcpy(data.maintenance[0].record_id, "MNT001");
        std::strcpy(data.maintenance[0].equipment_id, "EQ001");
        std::strcpy(data.maintenance[0].reported_date, "2026-12-18");
        std::strcpy(data.maintenance[0].description, "Display issue");
        std::strcpy(data.maintenance[0].action_taken, "");
        std::strcpy(data.maintenance[0].completion_date, "");
        data.maintenance[0].status = MAINTENANCE_OPEN;
        data.maintenance_count = 1;

        // Sample component
        std::strcpy(data.components[0].component_id, "RES001");
        std::strcpy(data.components[0].lab_id, "LAB01");
        std::strcpy(data.components[0].name, "Resistor");
        std::strcpy(data.components[0].category, "Passive");
        std::strcpy(data.components[0].specification, "1K Ohm");
        data.components[0].quantity = 100;
        data.components[0].minimum_stock = 20;
        data.component_count = 1;

        // Sample transaction
        std::strcpy(data.transactions[0].transaction_id, "TXN001");
        std::strcpy(data.transactions[0].component_id, "RES001");
        std::strcpy(data.transactions[0].lab_id, "LAB01");
        std::strcpy(data.transactions[0].issued_to, "Student A");
        data.transactions[0].quantity = 10;
        data.transactions[0].type = TRANSACTION_ISSUE;
        std::strcpy(data.transactions[0].date, "2026-12-19");
        data.transaction_count = 1;
    }

    void TearDown() override {
        fs::remove_all(directory);
    }
};

/* 1. Save all records successfully. */
TEST_F(StorageTest, SaveAllDataSuccessfully) {
    EXPECT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    EXPECT_TRUE(fs::exists(fs::path(directory) / "labs.txt"));
    EXPECT_TRUE(fs::exists(fs::path(directory) / "equipment.txt"));
    EXPECT_TRUE(fs::exists(fs::path(directory) / "maintenance.txt"));
    EXPECT_TRUE(fs::exists(fs::path(directory) / "components.txt"));
    EXPECT_TRUE(fs::exists(fs::path(directory) / "transactions.txt"));
}

/* 2. Load all records successfully. */
TEST_F(StorageTest, LoadAllDataSuccessfully) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_SUCCESS);

    EXPECT_EQ(loaded.lab_count, 1);
    EXPECT_EQ(loaded.equipment_count, 1);
    EXPECT_EQ(loaded.maintenance_count, 1);
    EXPECT_EQ(loaded.component_count, 1);
    EXPECT_EQ(loaded.transaction_count, 1);
}

/* 3. Verify every field after save and load. */
TEST_F(StorageTest, SaveAndLoadPreservesAllFields) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    AppData_t loaded{};
    ASSERT_EQ(loadAllData(&loaded, directory), STATUS_SUCCESS);

    EXPECT_STREQ(loaded.labs[0].lab_id, data.labs[0].lab_id);
    EXPECT_STREQ(loaded.labs[0].lab_name, data.labs[0].lab_name);
    EXPECT_STREQ(loaded.labs[0].building, data.labs[0].building);

    EXPECT_STREQ(loaded.equipment[0].equipment_id,
                 data.equipment[0].equipment_id);
    EXPECT_STREQ(loaded.equipment[0].lab_id,
                 data.equipment[0].lab_id);
    EXPECT_STREQ(loaded.equipment[0].name,
                 data.equipment[0].name);
    EXPECT_STREQ(loaded.equipment[0].category,
                 data.equipment[0].category);
    EXPECT_EQ(loaded.equipment[0].status, data.equipment[0].status);

    EXPECT_STREQ(loaded.maintenance[0].record_id,
                 data.maintenance[0].record_id);
    EXPECT_STREQ(loaded.maintenance[0].equipment_id,
                 data.maintenance[0].equipment_id);
    EXPECT_STREQ(loaded.maintenance[0].reported_date,
                 data.maintenance[0].reported_date);
    EXPECT_STREQ(loaded.maintenance[0].description,
                 data.maintenance[0].description);
    EXPECT_STREQ(loaded.maintenance[0].action_taken,
                 data.maintenance[0].action_taken);
    EXPECT_STREQ(loaded.maintenance[0].completion_date,
                 data.maintenance[0].completion_date);
    EXPECT_EQ(loaded.maintenance[0].status,
              data.maintenance[0].status);

    EXPECT_STREQ(loaded.components[0].component_id,
                 data.components[0].component_id);
    EXPECT_STREQ(loaded.components[0].lab_id,
                 data.components[0].lab_id);
    EXPECT_STREQ(loaded.components[0].name,
                 data.components[0].name);
    EXPECT_STREQ(loaded.components[0].category,
                 data.components[0].category);
    EXPECT_STREQ(loaded.components[0].specification,
                 data.components[0].specification);
    EXPECT_EQ(loaded.components[0].quantity,
              data.components[0].quantity);
    EXPECT_EQ(loaded.components[0].minimum_stock,
              data.components[0].minimum_stock);

    EXPECT_STREQ(loaded.transactions[0].transaction_id,
                 data.transactions[0].transaction_id);
    EXPECT_STREQ(loaded.transactions[0].component_id,
                 data.transactions[0].component_id);
    EXPECT_STREQ(loaded.transactions[0].lab_id,
                 data.transactions[0].lab_id);
    EXPECT_STREQ(loaded.transactions[0].issued_to,
                 data.transactions[0].issued_to);
    EXPECT_EQ(loaded.transactions[0].quantity,
              data.transactions[0].quantity);
    EXPECT_EQ(loaded.transactions[0].type,
              data.transactions[0].type);
    EXPECT_STREQ(loaded.transactions[0].date,
                 data.transactions[0].date);
}

/* 4. Verify empty fields are preserved. */
TEST_F(StorageTest, PreservesEmptyMaintenanceFields) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    AppData_t loaded{};
    ASSERT_EQ(loadAllData(&loaded, directory), STATUS_SUCCESS);

    EXPECT_STREQ(loaded.maintenance[0].action_taken, "");
    EXPECT_STREQ(loaded.maintenance[0].completion_date, "");
}

/* 5. Save and load an empty database. */
TEST_F(StorageTest, HandlesEmptyDatabase) {
    AppData_t empty{};

    EXPECT_EQ(saveAllData(&empty, directory), STATUS_SUCCESS);

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_SUCCESS);

    EXPECT_EQ(loaded.lab_count, 0);
    EXPECT_EQ(loaded.equipment_count, 0);
    EXPECT_EQ(loaded.maintenance_count, 0);
    EXPECT_EQ(loaded.component_count, 0);
    EXPECT_EQ(loaded.transaction_count, 0);
}

/* 6. Reject null data while saving. */
TEST_F(StorageTest, RejectsNullDataDuringSave) {
    EXPECT_EQ(saveAllData(nullptr, directory), STATUS_INVALID_INPUT);
}

/* 7. Reject null data while loading. */
TEST_F(StorageTest, RejectsNullDataDuringLoad) {
    EXPECT_EQ(loadAllData(nullptr, directory), STATUS_INVALID_INPUT);
}

/* 8. Reject empty directory path. */
TEST_F(StorageTest, RejectsEmptyDirectory) {
    EXPECT_EQ(saveAllData(&data, ""), STATUS_INVALID_INPUT);
    EXPECT_EQ(loadAllData(&data, ""), STATUS_INVALID_INPUT);
}

/* 9. Return file error when directory does not exist. */
TEST_F(StorageTest, HandlesMissingDirectory) {
    const char *missing = "build/nonexistent_storage_directory";

    fs::remove_all(missing);

    EXPECT_EQ(saveAllData(&data, missing), STATUS_FILE_ERROR);
    EXPECT_EQ(loadAllData(&data, missing), STATUS_FILE_ERROR);
}

/* 10. Return file error when one required file is missing. */
TEST_F(StorageTest, HandlesMissingFileDuringLoad) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    fs::remove(fs::path(directory) / "maintenance.txt");

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_FILE_ERROR);
}

/* 11. Do not modify existing data when loading fails. */
TEST_F(StorageTest, PreservesExistingDataOnLoadFailure) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    {
        std::ofstream file(fs::path(directory) / "components.txt");
        file << "INVALID|RECORD\n";
    }

    AppData_t existing{};
    std::strcpy(existing.labs[0].lab_id, "KEEP01");
    existing.lab_count = 1;

    EXPECT_EQ(loadAllData(&existing, directory), STATUS_FILE_ERROR);

    EXPECT_EQ(existing.lab_count, 1);
    EXPECT_STREQ(existing.labs[0].lab_id, "KEEP01");
}

/* 12. Reject records with incorrect number of fields. */
TEST_F(StorageTest, RejectsMalformedRecord) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    {
        std::ofstream file(fs::path(directory) / "labs.txt");
        file << "LAB01|Electronics Lab\n";
    }

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_FILE_ERROR);
}

/* 13. Reject invalid enum values. */
TEST_F(StorageTest, RejectsInvalidEquipmentStatus) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    {
        std::ofstream file(fs::path(directory) / "equipment.txt");
        file << "EQ001|LAB01|Multimeter|Measurement|99\n";
    }

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_FILE_ERROR);
}

/* 14. Reject negative component quantities. */
TEST_F(StorageTest, RejectsNegativeComponentQuantity) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    {
        std::ofstream file(fs::path(directory) / "components.txt");
        file << "RES001|LAB01|Resistor|Passive|1K Ohm|-5|10\n";
    }

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_FILE_ERROR);
}

/* 15. Reject invalid transaction types. */
TEST_F(StorageTest, RejectsInvalidTransactionType) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    {
        std::ofstream file(fs::path(directory) / "transactions.txt");
        file << "TXN001|RES001|LAB01|Student A|10|99|2026-12-19\n";
    }

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_FILE_ERROR);
}

/* 16. Reject counts exceeding array capacity while saving. */
TEST_F(StorageTest, RejectsInvalidRecordCount) {
    data.lab_count = MAX_LABS + 1;

    EXPECT_EQ(saveAllData(&data, directory), STATUS_INVALID_INPUT);
}

/* 17. Reject data fields containing the delimiter. */
TEST_F(StorageTest, RejectsDelimiterInField) {
    std::strcpy(data.labs[0].lab_name, "Electronics|Lab");

    EXPECT_EQ(saveAllData(&data, directory), STATUS_FILE_ERROR);
}

/* 18. Reject component records with invalid integer fields. */
TEST_F(StorageTest, RejectsInvalidComponentQuantityFormat) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    {
        std::ofstream file(fs::path(directory) / "components.txt");
        file << "RES001|LAB01|Resistor|Passive|1K Ohm|abc|10\n";
    }

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_FILE_ERROR);
}

/* 19. Reject records exceeding array capacity. */
TEST_F(StorageTest, RejectsTooManyLabRecords) {
    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    {
        std::ofstream file(fs::path(directory) / "labs.txt");

        for (int i = 0; i <= MAX_LABS; i++) {
            file << "LAB01|Electronics Lab|Building A\n";
        }
    }

    AppData_t loaded{};
    EXPECT_EQ(loadAllData(&loaded, directory), STATUS_CAPACITY_FULL);
}

/* 20. Save and load multiple records. */
TEST_F(StorageTest, HandlesMultipleRecords) {
    std::strcpy(data.labs[1].lab_id, "LAB02");
    std::strcpy(data.labs[1].lab_name, "Digital Lab");
    std::strcpy(data.labs[1].building, "Building B");
    data.lab_count = 2;

    ASSERT_EQ(saveAllData(&data, directory), STATUS_SUCCESS);

    AppData_t loaded{};
    ASSERT_EQ(loadAllData(&loaded, directory), STATUS_SUCCESS);

    EXPECT_EQ(loaded.lab_count, 2);
    EXPECT_STREQ(loaded.labs[1].lab_id, "LAB02");
}
