
#include <gtest/gtest.h>
#include <cstring>
#include <string>
#include <cstdio>

extern "C" {
#include "reports.h"
#include "lab.h"
#include "equipment.h"
#include "inventory.h"
#include "maintenance.h"
#include "transaction.h"
}

class ReportsTest : public ::testing::Test {
protected:
    AppData_t data{};

    void SetUp() override {
        // Create laboratories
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

        // Create equipment
        Equipment_t e1{};
        strcpy(e1.equipment_id, "EQ001");
        strcpy(e1.lab_id, "LAB01");
        strcpy(e1.name, "Oscilloscope");
        strcpy(e1.category, "Testing");
        e1.status = EQUIPMENT_AVAILABLE;
        ASSERT_EQ(addEquipment(&data, &e1), STATUS_SUCCESS);

        Equipment_t e2{};
        strcpy(e2.equipment_id, "EQ002");
        strcpy(e2.lab_id, "LAB01");
        strcpy(e2.name, "Multimeter");
        strcpy(e2.category, "Testing");
        e2.status = EQUIPMENT_AVAILABLE;
        ASSERT_EQ(addEquipment(&data, &e2), STATUS_SUCCESS);

        Equipment_t e3{};
        strcpy(e3.equipment_id, "EQ003");
        strcpy(e3.lab_id, "LAB02");
        strcpy(e3.name, "Function Generator");
        strcpy(e3.category, "Testing");
        e3.status = EQUIPMENT_AVAILABLE;
        ASSERT_EQ(addEquipment(&data, &e3), STATUS_SUCCESS);

        // Create components
        Component_t c1{};
        strcpy(c1.component_id, "RES001");
        strcpy(c1.lab_id, "LAB01");
        strcpy(c1.name, "Resistor");
        strcpy(c1.category, "Passive");
        strcpy(c1.specification, "1K Ohm");
        c1.quantity = 5;
        c1.minimum_stock = 10;
        ASSERT_EQ(addComponent(&data, &c1), STATUS_SUCCESS);

        Component_t c2{};
        strcpy(c2.component_id, "CAP001");
        strcpy(c2.lab_id, "LAB01");
        strcpy(c2.name, "Capacitor");
        strcpy(c2.category, "Passive");
        strcpy(c2.specification, "100uF");
        c2.quantity = 100;
        c2.minimum_stock = 20;
        ASSERT_EQ(addComponent(&data, &c2), STATUS_SUCCESS);

        Component_t c3{};
        strcpy(c3.component_id, "RES001");
        strcpy(c3.lab_id, "LAB02");
        strcpy(c3.name, "Resistor");
        strcpy(c3.category, "Passive");
        strcpy(c3.specification, "1K Ohm");
        c3.quantity = 8;
        c3.minimum_stock = 10;
        ASSERT_EQ(addComponent(&data, &c3), STATUS_SUCCESS);
    }

    // Capture generated report output
    std::string captureReport(
        Status_t (*reportFunction)(const AppData_t*, FILE*)
    ) {
        FILE* file = tmpfile();
        EXPECT_NE(file, nullptr);

        if (file == nullptr) {
            return "";
        }

        Status_t status = reportFunction(&data, file);
        EXPECT_EQ(status, STATUS_SUCCESS);

        fflush(file);
        rewind(file);

        char buffer[4096];
        std::string output;

        size_t bytesRead;

        while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
            output.append(buffer, bytesRead);
        }

        fclose(file);

        return output;
    }
};

// 1. Low stock report generation
TEST_F(ReportsTest, GenerateLowStockReportSuccessfully) {
    std::string output = captureReport(generateLowStockReport);

    EXPECT_NE(output.find("LOW STOCK REPORT"), std::string::npos);
    EXPECT_NE(output.find("RES001"), std::string::npos);
    EXPECT_NE(output.find("Resistor"), std::string::npos);
}

// 2. Low stock report excludes healthy stock
TEST_F(ReportsTest, LowStockReportExcludesHealthyComponents) {
    std::string output = captureReport(generateLowStockReport);

    EXPECT_EQ(output.find("CAP001"), std::string::npos);
}

// 3. Low stock report includes components from multiple labs
TEST_F(ReportsTest, LowStockReportIncludesMultipleLabs) {
    std::string output = captureReport(generateLowStockReport);

    EXPECT_NE(output.find("LAB01"), std::string::npos);
    EXPECT_NE(output.find("LAB02"), std::string::npos);
}

// 4. Low stock report with no low stock components
TEST_F(ReportsTest, LowStockReportWithNoLowStockComponents) {
    for (int i = 0; i < data.component_count; i++) {
        data.components[i].quantity = 100;
    }

    std::string output = captureReport(generateLowStockReport);

    EXPECT_NE(output.find("Total low-stock components: 0"),
              std::string::npos);
}

// 5. Low stock report with null data
TEST_F(ReportsTest, LowStockReportWithNullData) {
    EXPECT_EQ(generateLowStockReport(nullptr, stdout),
              STATUS_INVALID_INPUT);
}

// 6. Low stock report with null output
TEST_F(ReportsTest, LowStockReportWithNullOutput) {
    EXPECT_EQ(generateLowStockReport(&data, nullptr),
              STATUS_INVALID_INPUT);
}

// 7. Equipment status report generation
TEST_F(ReportsTest, GenerateEquipmentStatusReportSuccessfully) {
    std::string output = captureReport(generateEquipmentStatusReport);

    EXPECT_NE(output.find("EQUIPMENT STATUS REPORT"), std::string::npos);
    EXPECT_NE(output.find("Oscilloscope"), std::string::npos);
    EXPECT_NE(output.find("Multimeter"), std::string::npos);
    EXPECT_NE(output.find("Function Generator"), std::string::npos);
}

// 8. Equipment status counts
TEST_F(ReportsTest, EquipmentStatusReportShowsCorrectCounts) {
    data.equipment[0].status = EQUIPMENT_AVAILABLE;
    data.equipment[1].status = EQUIPMENT_FAULTY;
    data.equipment[2].status = EQUIPMENT_RETIRED;

    std::string output = captureReport(generateEquipmentStatusReport);

    EXPECT_NE(output.find("Available: 1"), std::string::npos);
    EXPECT_NE(output.find("Faulty: 1"), std::string::npos);
    EXPECT_NE(output.find("Under Maintenance: 0"), std::string::npos);
    EXPECT_NE(output.find("Retired: 1"), std::string::npos);
}

// 9. Equipment status report with empty equipment list
TEST_F(ReportsTest, EquipmentStatusReportWithNoEquipment) {
    data.equipment_count = 0;

    std::string output = captureReport(generateEquipmentStatusReport);

    EXPECT_NE(output.find("Available: 0"), std::string::npos);
    EXPECT_NE(output.find("Faulty: 0"), std::string::npos);
}

// 10. Equipment status report with invalid status
TEST_F(ReportsTest, EquipmentStatusReportWithInvalidStatus) {
    data.equipment[0].status = static_cast<EquipmentStatus_t>(99);

    FILE* file = tmpfile();
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(generateEquipmentStatusReport(&data, file),
              STATUS_INVALID_INPUT);

    fclose(file);
}

// 11. Equipment status report with null data
TEST_F(ReportsTest, EquipmentStatusReportWithNullData) {
    EXPECT_EQ(generateEquipmentStatusReport(nullptr, stdout),
              STATUS_INVALID_INPUT);
}

// 12. Maintenance history report generation
TEST_F(ReportsTest, GenerateMaintenanceHistorySuccessfully) {
    ASSERT_EQ(reportFault(
        &data, "MNT001", "EQ001",
        "2026-12-18", "Display not working"
    ), STATUS_SUCCESS);

    FILE* file = tmpfile();
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(generateMaintenanceHistoryReport(
        &data, "EQ001", file
    ), STATUS_SUCCESS);

    rewind(file);

    char buffer[2048]{};
    fread(buffer, 1, sizeof(buffer) - 1, file);

    std::string output(buffer);

    EXPECT_NE(output.find("MAINTENANCE HISTORY"), std::string::npos);
    EXPECT_NE(output.find("MNT001"), std::string::npos);
    EXPECT_NE(output.find("Open"), std::string::npos);

    fclose(file);
}

// 13. Maintenance history with resolved record
TEST_F(ReportsTest, MaintenanceHistoryShowsResolvedStatus) {
    ASSERT_EQ(reportFault(
        &data, "MNT001", "EQ001",
        "2026-12-18", "Display not working"
    ), STATUS_SUCCESS);

    ASSERT_EQ(updateMaintenanceStatus(
        &data, "MNT001", MAINTENANCE_IN_PROGRESS,
        "Inspection started", nullptr
    ), STATUS_SUCCESS);

    ASSERT_EQ(updateMaintenanceStatus(
        &data, "MNT001", MAINTENANCE_RESOLVED,
        "Display repaired", "2026-12-19"
    ), STATUS_SUCCESS);

    FILE* file = tmpfile();
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(generateMaintenanceHistoryReport(
        &data, "EQ001", file
    ), STATUS_SUCCESS);

    rewind(file);

    char buffer[2048]{};
    fread(buffer, 1, sizeof(buffer) - 1, file);

    std::string output(buffer);

    EXPECT_NE(output.find("Resolved"), std::string::npos);
    EXPECT_NE(output.find("2026-12-19"), std::string::npos);

    fclose(file);
}

// 14. Maintenance history for equipment without records
TEST_F(ReportsTest, MaintenanceHistoryWithNoRecords) {
    FILE* file = tmpfile();
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(generateMaintenanceHistoryReport(
        &data, "EQ001", file
    ), STATUS_SUCCESS);

    rewind(file);

    char buffer[2048]{};
    fread(buffer, 1, sizeof(buffer) - 1, file);

    EXPECT_NE(std::string(buffer).find(
        "Total maintenance records: 0"), std::string::npos);

    fclose(file);
}

// 15. Maintenance history for non-existing equipment
TEST_F(ReportsTest, MaintenanceHistoryForMissingEquipment) {
    EXPECT_EQ(generateMaintenanceHistoryReport(
        &data, "EQ999", stdout
    ), STATUS_NOT_FOUND);
}

// 16. Maintenance history with invalid ID
TEST_F(ReportsTest, MaintenanceHistoryWithInvalidId) {
    EXPECT_EQ(generateMaintenanceHistoryReport(
        &data, "EQ@001", stdout
    ), STATUS_INVALID_INPUT);
}

// 17. Maintenance history with null output
TEST_F(ReportsTest, MaintenanceHistoryWithNullOutput) {
    EXPECT_EQ(generateMaintenanceHistoryReport(
        &data, "EQ001", nullptr
    ), STATUS_INVALID_INPUT);
}

// 18. Transaction history report generation
TEST_F(ReportsTest, GenerateTransactionHistorySuccessfully) {
    findComponent(&data, "RES001", "LAB01")->quantity = 100;
    ASSERT_EQ(issueComponent(
        &data, "ISS001", "RES001", "LAB01",
        "Student A", 20, "2026-12-20"
    ), STATUS_SUCCESS);

    ASSERT_EQ(returnComponent(
        &data, "RET001", "RES001", "LAB01",
        "Student A", 5, "2026-12-20"
    ), STATUS_SUCCESS);

    FILE* file = tmpfile();
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(generateTransactionHistoryReport(
        &data, "RES001", "LAB01", file
    ), STATUS_SUCCESS);

    rewind(file);

    char buffer[2048]{};
    fread(buffer, 1, sizeof(buffer) - 1, file);

    std::string output(buffer);

    EXPECT_NE(output.find("TRANSACTION HISTORY"), std::string::npos);
    EXPECT_NE(output.find("ISS001"), std::string::npos);
    EXPECT_NE(output.find("RET001"), std::string::npos);
    EXPECT_NE(output.find("Issue"), std::string::npos);
    EXPECT_NE(output.find("Return"), std::string::npos);

    fclose(file);
}

// 19. Transaction history only shows requested component and lab
TEST_F(ReportsTest, TransactionHistoryFiltersByComponentAndLab) {
    findComponent(&data, "RES001", "LAB01")->quantity = 100;
    findComponent(&data, "RES001", "LAB02")->quantity = 100;
    ASSERT_EQ(issueComponent(
        &data, "ISS001", "RES001", "LAB01",
        "Student A", 10, "2026-12-20"
    ), STATUS_SUCCESS);

    ASSERT_EQ(issueComponent(
        &data, "ISS002", "RES001", "LAB02",
        "Student B", 20, "2026-12-20"
    ), STATUS_SUCCESS);

    FILE* file = tmpfile();
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(generateTransactionHistoryReport(
        &data, "RES001", "LAB01", file
    ), STATUS_SUCCESS);

    rewind(file);

    char buffer[2048]{};
    fread(buffer, 1, sizeof(buffer) - 1, file);

    std::string output(buffer);

    EXPECT_NE(output.find("ISS001"), std::string::npos);
    EXPECT_EQ(output.find("ISS002"), std::string::npos);

    fclose(file);
}

// 20. Transaction history with no transactions
TEST_F(ReportsTest, TransactionHistoryWithNoTransactions) {
    FILE* file = tmpfile();
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(generateTransactionHistoryReport(
        &data, "RES001", "LAB01", file
    ), STATUS_SUCCESS);

    rewind(file);

    char buffer[2048]{};
    fread(buffer, 1, sizeof(buffer) - 1, file);

    EXPECT_NE(std::string(buffer).find(
        "Total transactions: 0"), std::string::npos);

    fclose(file);
}

// 21. Transaction history for non-existing component
TEST_F(ReportsTest, TransactionHistoryForMissingComponent) {
    EXPECT_EQ(generateTransactionHistoryReport(
        &data, "RES999", "LAB01", stdout
    ), STATUS_NOT_FOUND);
}

// 22. Transaction history with invalid component ID
TEST_F(ReportsTest, TransactionHistoryWithInvalidComponentId) {
    EXPECT_EQ(generateTransactionHistoryReport(
        &data, "RES@001", "LAB01", stdout
    ), STATUS_INVALID_INPUT);
}

// 23. Transaction history with null output
TEST_F(ReportsTest, TransactionHistoryWithNullOutput) {
    EXPECT_EQ(generateTransactionHistoryReport(
        &data, "RES001", "LAB01", nullptr
    ), STATUS_INVALID_INPUT);
}

// 24. Transaction history with null data
TEST_F(ReportsTest, TransactionHistoryWithNullData) {
    EXPECT_EQ(generateTransactionHistoryReport(
        nullptr, "RES001", "LAB01", stdout
    ), STATUS_INVALID_INPUT);
}
