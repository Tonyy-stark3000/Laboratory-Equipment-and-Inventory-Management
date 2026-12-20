
#include "include/common.h"
#include "include/lab.h"
#include "include/equipment.h"
#include "include/maintenance.h"
#include "include/inventory.h"
#include "include/transaction.h"
#include "include/reports.h"
#include "include/storage.h"

#include <ctype.h>
#include <limits.h>
#include <errno.h>

/* ---------------------------------------------------------
   Input helpers
   --------------------------------------------------------- */

static bool readString(const char *prompt, char *buffer, size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL) {
        return false;
    }

    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
        return true;
    }

    /*
     * Buffer may be full even though the input is valid.
     * Check whether the next character is just a newline.
     */
    int ch = getchar();

    if (ch == '\n' || ch == EOF) {
        return true;
    }

    /* Actual input is longer than the buffer. */
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }

    printf("Input too long. Maximum allowed length: %zu characters.\n",
           size - 1);

    buffer[0] = '\0';
    return false;
}

static bool readInteger(const char *prompt, int *value)
{
    char input[32];
    char *end;
    long number;

    if (!readString(prompt, input, sizeof(input))) {
        return false;
    }

    errno = 0;
    number = strtol(input, &end, 10);

    if (input[0] == '\0' || errno != 0 ||
        *end != '\0' || number < INT_MIN || number > INT_MAX) {
        printf("Invalid number. Please try again.\n");
        return false;
    }

    *value = (int)number;
    return true;
}

static bool readPositiveInteger(const char *prompt, int *value)
{
    if (!readInteger(prompt, value)) {
        return false;
    }

    if (*value <= 0) {
        printf("Please enter a positive number.\n");
        return false;
    }

    return true;
}

static bool readRequiredString(const char *prompt,
                               char *buffer, size_t size)
{
    if (!readString(prompt, buffer, size)) {
        return false;
    }

    if (buffer[0] == '\0') {
        printf("This field cannot be empty.\n");
        return false;
    }

    return true;
}

static void printStatus(Status_t status)
{
    switch (status) {
        case STATUS_SUCCESS:
            printf("\nSuccess!\n");
            break;

        case STATUS_INVALID_INPUT:
            printf("\nError: Invalid input.\n");
            break;

        case STATUS_DUPLICATE:
            printf("\nError: Record already exists.\n");
            break;

        case STATUS_NOT_FOUND:
            printf("\nError: Record not found.\n");
            break;

        case STATUS_INSUFFICIENT_STOCK:
            printf("\nError: Insufficient stock or outstanding quantity.\n");
            break;

        case STATUS_CAPACITY_FULL:
            printf("\nError: Maximum record capacity reached.\n");
            break;

        case STATUS_FILE_ERROR:
            printf("\nError: File operation failed.\n");
            break;

        case STATUS_INVALID_STATE:
            printf("\nError: Invalid status transition.\n");
            break;

        case STATUS_INVALID_DATE:
            printf("\nError: Invalid date.\n");
            break;

        case STATUS_UNAVAILABLE:
            printf("\nError: Requested resource is unavailable.\n");
            break;

        default:
            printf("\nAn unknown error occurred.\n");
            break;
    }
}

/* ---------------------------------------------------------
   Laboratory management
   --------------------------------------------------------- */

static void handleAddLab(AppData_t *data)
{
    Lab_t lab = {0};

    printf("\n--- Add Laboratory ---\n");

    if (!readRequiredString("Lab ID: ", lab.lab_id, sizeof(lab.lab_id)) ||
        !readRequiredString("Lab name: ", lab.lab_name, sizeof(lab.lab_name)) ||
        !readRequiredString("Building: ", lab.building, sizeof(lab.building))) {
        return;
    }

    printStatus(addLab(data, &lab));
}

/* ---------------------------------------------------------
   Equipment management
   --------------------------------------------------------- */

static void handleAddEquipment(AppData_t *data)
{
    Equipment_t item = {0};

    printf("\n--- Add Equipment ---\n");

    if (!readRequiredString("Equipment ID: ", item.equipment_id,
                            sizeof(item.equipment_id)) ||
        !readRequiredString("Lab ID: ", item.lab_id, sizeof(item.lab_id)) ||
        !readRequiredString("Equipment name: ", item.name, sizeof(item.name)) ||
        !readRequiredString("Category: ", item.category,
                            sizeof(item.category))) {
        return;
    }

    item.status = EQUIPMENT_AVAILABLE;

    printStatus(addEquipment(data, &item));
}

/* ---------------------------------------------------------
   Maintenance management
   --------------------------------------------------------- */

static void handleReportFault(AppData_t *data)
{
    char record_id[ID_LEN];
    char equipment_id[ID_LEN];
    char date[DATE_LEN];
    char description[DESC_LEN];

    printf("\n--- Report Equipment Fault ---\n");

    if (!readRequiredString("Maintenance record ID: ",
                            record_id, sizeof(record_id)) ||
        !readRequiredString("Equipment ID: ",
                            equipment_id, sizeof(equipment_id)) ||
        !readRequiredString("Reported date (YYYY-MM-DD): ",
                            date, sizeof(date)) ||
        !readRequiredString("Fault description: ",
                            description, sizeof(description))) {
        return;
    }

    printStatus(reportFault(data, record_id, equipment_id,
                            date, description));
}

static void handleUpdateMaintenance(AppData_t *data)
{
    char record_id[ID_LEN];
    char action[DESC_LEN];
    char completion_date[DATE_LEN] = "";
    int choice;
    MaintenanceStatus_t new_status;

    printf("\n--- Update Maintenance Record ---\n");
    printf("1. Mark as In Progress\n");
    printf("2. Mark as Resolved\n");

    if (!readRequiredString("Maintenance record ID: ",
                            record_id, sizeof(record_id))) {
        return;
    }

    if (!readInteger("Choose status: ", &choice)) {
        return;
    }

    if (choice == 1) {
        new_status = MAINTENANCE_IN_PROGRESS;
    } else if (choice == 2) {
        new_status = MAINTENANCE_RESOLVED;
    } else {
        printf("Invalid choice.\n");
        return;
    }

    if (!readRequiredString("Action taken / work performed: ",
                            action, sizeof(action))) {
        return;
    }

    if (new_status == MAINTENANCE_RESOLVED) {
        if (!readRequiredString("Completion date (YYYY-MM-DD): ",
                                completion_date,
                                sizeof(completion_date))) {
            return;
        }
    }

    printStatus(updateMaintenanceStatus(data, record_id,
                                        new_status, action,
                                        completion_date));
}

/* ---------------------------------------------------------
   Component inventory management
   --------------------------------------------------------- */

static void handleAddComponent(AppData_t *data)
{
    Component_t item = {0};

    printf("\n--- Add Component ---\n");

    if (!readRequiredString("Component ID: ",
                            item.component_id, sizeof(item.component_id)) ||
        !readRequiredString("Lab ID: ",
                            item.lab_id, sizeof(item.lab_id)) ||
        !readRequiredString("Component name: ",
                            item.name, sizeof(item.name)) ||
        !readRequiredString("Category: ",
                            item.category, sizeof(item.category)) ||
        !readRequiredString("Specification: ",
                            item.specification, sizeof(item.specification))) {
        return;
    }

    if (!readInteger("Initial quantity: ", &item.quantity) ||
        !readInteger("Minimum stock level: ", &item.minimum_stock)) {
        return;
    }

    printStatus(addComponent(data, &item));
}

static void handleUpdateStock(AppData_t *data)
{
    char component_id[ID_LEN];
    char lab_id[ID_LEN];
    int quantity_change;

    printf("\n--- Update Component Stock ---\n");
    printf("Use a positive number to add stock.\n");
    printf("Use a negative number to remove stock.\n");

    if (!readRequiredString("Component ID: ",
                            component_id, sizeof(component_id)) ||
        !readRequiredString("Lab ID: ", lab_id, sizeof(lab_id)) ||
        !readInteger("Quantity change: ", &quantity_change)) {
        return;
    }

    if (quantity_change == 0) {
        printf("Quantity change cannot be zero.\n");
        return;
    }

    printStatus(updateComponentStock(data, component_id,
                                     lab_id, quantity_change));
}

/* ---------------------------------------------------------
   Component issue and return
   --------------------------------------------------------- */

static void handleTransaction(AppData_t *data, bool is_return)
{
    char transaction_id[ID_LEN];
    char component_id[ID_LEN];
    char lab_id[ID_LEN];
    char issued_to[NAME_LEN];
    char date[DATE_LEN];
    int quantity;
    Status_t status;

    printf("\n--- %s Component ---\n",
           is_return ? "Return" : "Issue");

    if (!readRequiredString("Transaction ID: ",
                            transaction_id, sizeof(transaction_id)) ||
        !readRequiredString("Component ID: ",
                            component_id, sizeof(component_id)) ||
        !readRequiredString("Lab ID: ", lab_id, sizeof(lab_id)) ||
        !readRequiredString("Issued to / Returned by: ",
                            issued_to, sizeof(issued_to)) ||
        !readPositiveInteger("Quantity: ", &quantity) ||
        !readRequiredString("Date (YYYY-MM-DD): ",
                            date, sizeof(date))) {
        return;
    }

    if (is_return) {
        status = returnComponent(data, transaction_id,
                                 component_id, lab_id,
                                 issued_to, quantity, date);
    } else {
        status = issueComponent(data, transaction_id,
                                component_id, lab_id,
                                issued_to, quantity, date);
    }

    printStatus(status);
}

/* ---------------------------------------------------------
   Reports
   --------------------------------------------------------- */

static void handleReports(AppData_t *data)
{
    int choice;
    char equipment_id[ID_LEN];
    char component_id[ID_LEN];
    char lab_id[ID_LEN];
    Status_t status;

    printf("\n========== REPORTS ==========\n");
    printf("1. Low Stock Report\n");
    printf("2. Equipment Status Report\n");
    printf("3. Maintenance History\n");
    printf("4. Component Transaction History\n");
    printf("0. Back to Main Menu\n");

    if (!readInteger("Choose an option: ", &choice)) {
        return;
    }

    switch (choice) {
        case 1:
            status = generateLowStockReport(data, stdout);
            break;

        case 2:
            status = generateEquipmentStatusReport(data, stdout);
            break;

        case 3:
            if (!readRequiredString("Equipment ID: ",
                                    equipment_id, sizeof(equipment_id))) {
                return;
            }

            status = generateMaintenanceHistoryReport(
                data, equipment_id, stdout);
            break;

        case 4:
            if (!readRequiredString("Component ID: ",
                                    component_id, sizeof(component_id)) ||
                !readRequiredString("Lab ID: ", lab_id, sizeof(lab_id))) {
                return;
            }

            status = generateTransactionHistoryReport(
                data, component_id, lab_id, stdout);
            break;

        case 0:
            return;

        default:
            printf("Invalid choice.\n");
            return;
    }

    if (status != STATUS_SUCCESS) {
        printStatus(status);
    }
}

/* ---------------------------------------------------------
   Main menu
   --------------------------------------------------------- */

static void displayMenu(void)
{
    printf("\n");
    printf("============================================\n");
    printf(" ELECTRONIC LAB MANAGEMENT SYSTEM\n");
    printf("============================================\n");
    printf(" 1. Add Laboratory\n");
    printf(" 2. Add Equipment\n");
    printf(" 3. Report Equipment Fault\n");
    printf(" 4. Update Maintenance Status\n");
    printf(" 5. Add Component\n");
    printf(" 6. Update Component Stock\n");
    printf(" 7. Issue Component\n");
    printf(" 8. Return Component\n");
    printf(" 9. Generate Reports\n");
    printf("10. Save Data\n");
    printf(" 0. Save and Exit\n");
    printf("--------------------------------------------\n");
}

int main(void)
{
    AppData_t data = {0};
    Status_t status;
    int choice;

    printf("\nLoading application data...\n");

    status = loadAllData(&data, "data");

    if (status != STATUS_SUCCESS) {
        printf("Unable to load application data.\n");
        printStatus(status);
        printf("Please check that all five data files exist in the data directory.\n");
        return EXIT_FAILURE;
    }

    printf("Data loaded successfully.\n");
    printf("Labs: %d | Equipment: %d | Components: %d\n",
           data.lab_count, data.equipment_count,
           data.component_count);

    while (1) {
        displayMenu();

        if (!readInteger("Enter your choice: ", &choice)) {
            if (feof(stdin)) {
                printf("\nInput ended. Saving before exit...\n");
                choice = 0;
            } else {
                continue;
            }
        }

        switch (choice) {
            case 1:
                handleAddLab(&data);
                break;

            case 2:
                handleAddEquipment(&data);
                break;

            case 3:
                handleReportFault(&data);
                break;

            case 4:
                handleUpdateMaintenance(&data);
                break;

            case 5:
                handleAddComponent(&data);
                break;

            case 6:
                handleUpdateStock(&data);
                break;

            case 7:
                handleTransaction(&data, false);
                break;

            case 8:
                handleTransaction(&data, true);
                break;

            case 9:
                handleReports(&data);
                break;

            case 10:
                printStatus(saveAllData(&data, "data"));
                break;

            case 0:
                printf("\nSaving application data...\n");
                status = saveAllData(&data, "data");

                if (status == STATUS_SUCCESS) {
                    printf("All data saved successfully.\n");
                    printf("Thank you for using the application!\n");
                    return EXIT_SUCCESS;
                }

                printStatus(status);
                printf("Application will remain open so you can retry saving.\n");
                break;

            default:
                printf("Invalid choice. Please select a valid option.\n");
                break;
        }
    }
}
