
#include <gtest/gtest.h>
#include <cstring>
#include <cstdio>

extern "C"
{
    #include "maintenance.h"
    #include "equipment.h"
    #include "lab.h"
}

/* Creates a valid laboratory. */
static Lab_t createLab()
{
    Lab_t lab = {};

    std::strcpy(lab.lab_id, "LAB001");
    std::strcpy(lab.lab_name, "Electronics Lab");
    std::strcpy(lab.building, "Block A");

    return lab;
}

/* Creates valid equipment. */
static Equipment_t createEquipment()
{
    Equipment_t equipment = {};

    std::strcpy(equipment.equipment_id, "EQ001");
    std::strcpy(equipment.lab_id, "LAB001");
    std::strcpy(equipment.name, "Digital Multimeter");
    std::strcpy(equipment.category, "Measuring Instrument");

    equipment.status = EQUIPMENT_AVAILABLE;

    return equipment;
}

/* Initialises application data with one lab and one equipment item. */
static void setupData(AppData_t *data)
{
    Lab_t lab = createLab();
    Equipment_t equipment = createEquipment();

    addLab(data, &lab);
    addEquipment(data, &equipment);
}

/* Reports a standard fault for EQ001. */
static Status_t reportStandardFault(AppData_t *data)
{
    return reportFault(
        data,
        "MT001",
        "EQ001",
        "2026-12-19",
        "Display is not functioning"
    );
}

/* Fault reporting tests */

TEST(MaintenanceReportTest, ReportsFaultSuccessfully)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    EXPECT_EQ(data.maintenance_count, 1);
    EXPECT_EQ(data.maintenance[0].status, MAINTENANCE_OPEN);
    EXPECT_STREQ(data.maintenance[0].record_id, "MT001");

    Equipment_t *equipment = findEquipmentById(&data, "EQ001");

    ASSERT_NE(equipment, nullptr);
    EXPECT_EQ(equipment->status, EQUIPMENT_FAULTY);
}

TEST(MaintenanceReportTest, RejectsNullApplicationData)
{
    EXPECT_EQ(
        reportFault(
            nullptr,
            "MT001",
            "EQ001",
            "2026-12-19",
            "Display issue"
        ),
        STATUS_INVALID_INPUT
    );
}

TEST(MaintenanceReportTest, RejectsInvalidRecordId)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        reportFault(
            &data,
            "MT 001",
            "EQ001",
            "2026-12-19",
            "Display issue"
        ),
        STATUS_INVALID_INPUT
    );

    EXPECT_EQ(data.maintenance_count, 0);
}

TEST(MaintenanceReportTest, RejectsInvalidEquipmentId)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        reportFault(
            &data,
            "MT001",
            "EQ 001",
            "2026-12-19",
            "Display issue"
        ),
        STATUS_INVALID_INPUT
    );
}

TEST(MaintenanceReportTest, RejectsInvalidDate)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        reportFault(
            &data,
            "MT001",
            "EQ001",
            "2026-02-30",
            "Display issue"
        ),
        STATUS_INVALID_INPUT
    );

    EXPECT_EQ(data.maintenance_count, 0);
}

TEST(MaintenanceReportTest, RejectsInvalidDateFormat)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        reportFault(
            &data,
            "MT001",
            "EQ001",
            "19-12-2026",
            "Display issue"
        ),
        STATUS_INVALID_INPUT
    );
}

TEST(MaintenanceReportTest, RejectsEmptyDescription)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        reportFault(
            &data,
            "MT001",
            "EQ001",
            "2026-12-19",
            ""
        ),
        STATUS_INVALID_INPUT
    );
}

TEST(MaintenanceReportTest, RejectsNonexistentEquipment)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        reportFault(
            &data,
            "MT001",
            "EQ999",
            "2026-12-19",
            "Display issue"
        ),
        STATUS_NOT_FOUND
    );

    EXPECT_EQ(data.maintenance_count, 0);
}

TEST(MaintenanceReportTest, RejectsDuplicateMaintenanceRecordId)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    /*
     * Resolve the first record so that EQ001 becomes available.
     * This allows us to test the duplicate record ID independently.
     */
    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "Display repaired",
            "2026-12-20"
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        reportStandardFault(&data),
        STATUS_DUPLICATE
    );

    EXPECT_EQ(data.maintenance_count, 1);
}

TEST(MaintenanceReportTest, RejectsFaultForNonAvailableEquipment)
{
    AppData_t data = {};
    setupData(&data);

    Equipment_t *equipment = findEquipmentById(&data, "EQ001");
    ASSERT_NE(equipment, nullptr);

    equipment->status = EQUIPMENT_FAULTY;

    EXPECT_EQ(reportStandardFault(&data), STATUS_INVALID_STATE);
    EXPECT_EQ(data.maintenance_count, 0);
}

TEST(MaintenanceReportTest, RejectsMultipleUnresolvedRecordsForSameEquipment)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    EXPECT_EQ(
        reportFault(
            &data,
            "MT002",
            "EQ001",
            "2026-12-20",
            "Power supply issue"
        ),
        STATUS_INVALID_STATE
    );

    EXPECT_EQ(data.maintenance_count, 1);
}

TEST(MaintenanceReportTest, RejectsReportWhenCapacityIsFull)
{
    AppData_t data = {};
    setupData(&data);

    data.maintenance_count = MAX_MAINTENANCE;

    EXPECT_EQ(reportStandardFault(&data), STATUS_CAPACITY_FULL);
    EXPECT_EQ(data.maintenance_count, MAX_MAINTENANCE);
}

/* Maintenance record search tests */

TEST(MaintenanceSearchTest, FindsExistingRecord)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    MaintenanceRecord_t *record =
        findMaintenanceById(&data, "MT001");

    ASSERT_NE(record, nullptr);
    EXPECT_STREQ(record->equipment_id, "EQ001");
}

TEST(MaintenanceSearchTest, ReturnsNullForMissingRecord)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(findMaintenanceById(&data, "MT999"), nullptr);
}

TEST(MaintenanceSearchTest, RejectsInvalidSearchInput)
{
    AppData_t data = {};

    EXPECT_EQ(findMaintenanceById(nullptr, "MT001"), nullptr);
    EXPECT_EQ(findMaintenanceById(&data, nullptr), nullptr);
    EXPECT_EQ(findMaintenanceById(&data, "MT 001"), nullptr);
}

TEST(MaintenanceSearchTest, RejectsInvalidApplicationState)
{
    AppData_t data = {};
    data.maintenance_count = MAX_MAINTENANCE + 1;

    EXPECT_EQ(findMaintenanceById(&data, "MT001"), nullptr);
}

/* Maintenance lifecycle tests */

TEST(MaintenanceLifecycleTest, StartsMaintenanceSuccessfully)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(data.maintenance[0].status, MAINTENANCE_IN_PROGRESS);

    Equipment_t *equipment = findEquipmentById(&data, "EQ001");

    ASSERT_NE(equipment, nullptr);
    EXPECT_EQ(equipment->status, EQUIPMENT_UNDER_MAINTENANCE);
}

TEST(MaintenanceLifecycleTest, ResolvesMaintenanceSuccessfully)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "Replaced faulty display",
            "2026-12-20"
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(data.maintenance[0].status, MAINTENANCE_RESOLVED);
    EXPECT_STREQ(
        data.maintenance[0].action_taken,
        "Replaced faulty display"
    );
    EXPECT_STREQ(data.maintenance[0].completion_date, "2026-12-20");

    Equipment_t *equipment = findEquipmentById(&data, "EQ001");

    ASSERT_NE(equipment, nullptr);
    EXPECT_EQ(equipment->status, EQUIPMENT_AVAILABLE);
}

TEST(MaintenanceLifecycleTest, RejectsSkippingMaintenanceStage)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "Repaired",
            "2026-12-20"
        ),
        STATUS_INVALID_STATE
    );

    EXPECT_EQ(data.maintenance[0].status, MAINTENANCE_OPEN);
}

TEST(MaintenanceLifecycleTest, RejectsInvalidStatusTransition)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_OPEN,
            nullptr,
            nullptr
        ),
        STATUS_INVALID_STATE
    );
}

TEST(MaintenanceLifecycleTest, RejectsUnknownMaintenanceRecord)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT999",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_NOT_FOUND
    );
}

TEST(MaintenanceLifecycleTest, RejectsNullAndInvalidRecordId)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(
        updateMaintenanceStatus(
            nullptr,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_INVALID_INPUT
    );

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT 001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_INVALID_INPUT
    );
}

TEST(MaintenanceLifecycleTest, RejectsResolutionWithoutActionTaken)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "",
            "2026-12-20"
        ),
        STATUS_INVALID_INPUT
    );

    EXPECT_EQ(data.maintenance[0].status, MAINTENANCE_IN_PROGRESS);
}

TEST(MaintenanceLifecycleTest, RejectsInvalidCompletionDate)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "Repaired",
            "2026-02-30"
        ),
        STATUS_INVALID_INPUT
    );

    EXPECT_EQ(data.maintenance[0].status, MAINTENANCE_IN_PROGRESS);
}

TEST(MaintenanceLifecycleTest, RejectsCompletionDateBeforeReportedDate)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "Repaired",
            "2026-12-18"
        ),
        STATUS_INVALID_DATE
    );

    EXPECT_EQ(data.maintenance[0].status, MAINTENANCE_IN_PROGRESS);
}

TEST(MaintenanceLifecycleTest, AllowsNewMaintenanceAfterPreviousRecordIsResolved)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "Repaired",
            "2026-12-20"
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(
        reportFault(
            &data,
            "MT002",
            "EQ001",
            "2026-12-21",
            "New power supply fault"
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(data.maintenance_count, 2);
}

/* Maintenance record counting tests */

TEST(MaintenanceCountTest, CountsRecordsForEquipment)
{
    AppData_t data = {};
    setupData(&data);

    ASSERT_EQ(reportStandardFault(&data), STATUS_SUCCESS);

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_IN_PROGRESS,
            nullptr,
            nullptr
        ),
        STATUS_SUCCESS
    );

    ASSERT_EQ(
        updateMaintenanceStatus(
            &data,
            "MT001",
            MAINTENANCE_RESOLVED,
            "Repaired",
            "2026-12-20"
        ),
        STATUS_SUCCESS
    );

    ASSERT_EQ(
        reportFault(
            &data,
            "MT002",
            "EQ001",
            "2026-12-21",
            "New fault"
        ),
        STATUS_SUCCESS
    );

    EXPECT_EQ(countMaintenanceByEquipment(&data, "EQ001"), 2);
}

TEST(MaintenanceCountTest, ReturnsZeroWhenNoRecordsExist)
{
    AppData_t data = {};
    setupData(&data);

    EXPECT_EQ(countMaintenanceByEquipment(&data, "EQ001"), 0);
}

TEST(MaintenanceCountTest, RejectsInvalidInput)
{
    AppData_t data = {};

    EXPECT_EQ(countMaintenanceByEquipment(nullptr, "EQ001"), -1);
    EXPECT_EQ(countMaintenanceByEquipment(&data, nullptr), -1);
    EXPECT_EQ(countMaintenanceByEquipment(&data, "EQ 001"), -1);
}

TEST(MaintenanceCountTest, RejectsInvalidApplicationState)
{
    AppData_t data = {};
    setupData(&data);

    data.maintenance_count = MAX_MAINTENANCE + 1;

    EXPECT_EQ(countMaintenanceByEquipment(&data, "EQ001"), -1);
}
