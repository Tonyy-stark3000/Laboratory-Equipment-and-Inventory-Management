
#include "include/reports.h"
#include "include/inventory.h"

#include <ctype.h>

/* Validate an ID */
static bool isValidId(const char *id)
{
    if (id == NULL || id[0] == '\0') {
        return false;
    }

    size_t length = strlen(id);

    if (length >= ID_LEN) {
        return false;
    }

    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)id[i]) &&
            id[i] != '-' && id[i] != '_') {
            return false;
        }
    }

    return true;
}

/* Convert equipment status to readable text */
static const char *getEquipmentStatusName(EquipmentStatus_t status)
{
    switch (status) {
        case EQUIPMENT_AVAILABLE:
            return "Available";

        case EQUIPMENT_FAULTY:
            return "Faulty";

        case EQUIPMENT_UNDER_MAINTENANCE:
            return "Under Maintenance";

        case EQUIPMENT_RETIRED:
            return "Retired";

        default:
            return "Unknown";
    }
}

/* Convert maintenance status to readable text */
static const char *getMaintenanceStatusName(MaintenanceStatus_t status)
{
    switch (status) {
        case MAINTENANCE_OPEN:
            return "Open";

        case MAINTENANCE_IN_PROGRESS:
            return "In Progress";

        case MAINTENANCE_RESOLVED:
            return "Resolved";

        default:
            return "Unknown";
    }
}

/* Convert transaction type to readable text */
static const char *getTransactionTypeName(TransactionType_t type)
{
    switch (type) {
        case TRANSACTION_ISSUE:
            return "Issue";

        case TRANSACTION_RETURN:
            return "Return";

        default:
            return "Unknown";
    }
}

/* Generate low stock report */
Status_t generateLowStockReport(
    const AppData_t *data,
    FILE *output)
{
    if (data == NULL || output == NULL) {
        return STATUS_INVALID_INPUT;
    }

    if (data->component_count < 0 ||
        data->component_count > MAX_COMPONENTS) {
        return STATUS_INVALID_INPUT;
    }

    if (fprintf(output, "\n========== LOW STOCK REPORT ==========\n") < 0) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(output,
                "%-12s %-12s %-20s %-12s %-12s\n",
                "Component ID", "Lab ID", "Name",
                "Quantity", "Minimum") < 0) {
        return STATUS_FILE_ERROR;
    }

    int count = 0;

    for (int i = 0; i < data->component_count; i++) {
        const Component_t *component = &data->components[i];

        if (component->quantity < 0 ||
            component->minimum_stock < 0) {
            return STATUS_INVALID_INPUT;
        }

        if (checkLowStock(component)) {
            if (fprintf(output,
                        "%-12s %-12s %-20s %-12d %-12d\n",
                        component->component_id,
                        component->lab_id,
                        component->name,
                        component->quantity,
                        component->minimum_stock) < 0) {
                return STATUS_FILE_ERROR;
            }

            count++;
        }
    }

    if (fprintf(output, "\nTotal low-stock components: %d\n", count) < 0) {
        return STATUS_FILE_ERROR;
    }

    return STATUS_SUCCESS;
}

/* Generate equipment status report */
Status_t generateEquipmentStatusReport(
    const AppData_t *data,
    FILE *output)
{
    if (data == NULL || output == NULL) {
        return STATUS_INVALID_INPUT;
    }

    if (data->equipment_count < 0 ||
        data->equipment_count > MAX_EQUIPMENT) {
        return STATUS_INVALID_INPUT;
    }

    int counts[4] = {0};

    if (fprintf(output, "\n========== EQUIPMENT STATUS REPORT ==========\n") < 0) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(output,
                "%-12s %-12s %-20s %-15s\n",
                "Equipment ID", "Lab ID", "Name", "Status") < 0) {
        return STATUS_FILE_ERROR;
    }

    for (int i = 0; i < data->equipment_count; i++) {
        const Equipment_t *equipment = &data->equipment[i];

        if (equipment->status < EQUIPMENT_AVAILABLE ||
            equipment->status > EQUIPMENT_RETIRED) {
            return STATUS_INVALID_INPUT;
        }

        if (fprintf(output,
                    "%-12s %-12s %-20s %-15s\n",
                    equipment->equipment_id,
                    equipment->lab_id,
                    equipment->name,
                    getEquipmentStatusName(equipment->status)) < 0) {
            return STATUS_FILE_ERROR;
        }

        counts[equipment->status]++;
    }

    if (fprintf(output, "\n---------- SUMMARY ----------\n") < 0) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(output, "Available: %d\n", counts[EQUIPMENT_AVAILABLE]) < 0 ||
        fprintf(output, "Faulty: %d\n", counts[EQUIPMENT_FAULTY]) < 0 ||
        fprintf(output, "Under Maintenance: %d\n",
                counts[EQUIPMENT_UNDER_MAINTENANCE]) < 0 ||
        fprintf(output, "Retired: %d\n", counts[EQUIPMENT_RETIRED]) < 0) {
        return STATUS_FILE_ERROR;
    }

    return STATUS_SUCCESS;
}

/* Generate maintenance history for one equipment */
Status_t generateMaintenanceHistoryReport(
    const AppData_t *data,
    const char *equipment_id,
    FILE *output)
{
    if (data == NULL || output == NULL ||
        !isValidId(equipment_id)) {
        return STATUS_INVALID_INPUT;
    }

    if (data->equipment_count < 0 ||
        data->equipment_count > MAX_EQUIPMENT ||
        data->maintenance_count < 0 ||
        data->maintenance_count > MAX_MAINTENANCE) {
        return STATUS_INVALID_INPUT;
    }

    bool equipment_found = false;

    for (int i = 0; i < data->equipment_count; i++) {
        if (strcmp(data->equipment[i].equipment_id, equipment_id) == 0) {
            equipment_found = true;
            break;
        }
    }

    if (!equipment_found) {
        return STATUS_NOT_FOUND;
    }

    if (fprintf(output,
                "\n========== MAINTENANCE HISTORY ==========\n") < 0) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(output,
                "Equipment ID: %s\n\n", equipment_id) < 0) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(output,
                "%-12s %-12s %-15s %-15s\n",
                "Record ID", "Reported", "Completed", "Status") < 0) {
        return STATUS_FILE_ERROR;
    }

    int count = 0;

    for (int i = 0; i < data->maintenance_count; i++) {
        const MaintenanceRecord_t *record = &data->maintenance[i];

        if (strcmp(record->equipment_id, equipment_id) == 0) {
            if (record->status < MAINTENANCE_OPEN ||
                record->status > MAINTENANCE_RESOLVED) {
                return STATUS_INVALID_INPUT;
            }

            if (fprintf(output,
                        "%-12s %-12s %-15s %-15s\n",
                        record->record_id,
                        record->reported_date,
                        record->completion_date[0] != '\0'
                            ? record->completion_date : "-",
                        getMaintenanceStatusName(record->status)) < 0) {
                return STATUS_FILE_ERROR;
            }

            count++;
        }
    }

    if (fprintf(output,
                "\nTotal maintenance records: %d\n", count) < 0) {
        return STATUS_FILE_ERROR;
    }

    return STATUS_SUCCESS;
}

/* Generate transaction history for one component in one lab */
Status_t generateTransactionHistoryReport(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id,
    FILE *output)
{
    if (data == NULL || output == NULL ||
        !isValidId(component_id) ||
        !isValidId(lab_id)) {
        return STATUS_INVALID_INPUT;
    }

    if (data->component_count < 0 ||
        data->component_count > MAX_COMPONENTS ||
        data->transaction_count < 0 ||
        data->transaction_count > MAX_TRANSACTIONS) {
        return STATUS_INVALID_INPUT;
    }

    bool component_found = false;

    for (int i = 0; i < data->component_count; i++) {
        if (strcmp(data->components[i].component_id, component_id) == 0 &&
            strcmp(data->components[i].lab_id, lab_id) == 0) {
            component_found = true;
            break;
        }
    }

    if (!component_found) {
        return STATUS_NOT_FOUND;
    }

    if (fprintf(output,
                "\n========== TRANSACTION HISTORY ==========\n") < 0) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(output,
                "Component ID: %s | Lab ID: %s\n\n",
                component_id, lab_id) < 0) {
        return STATUS_FILE_ERROR;
    }

    if (fprintf(output,
                "%-12s %-10s %-20s %-10s %-12s\n",
                "Trans. ID", "Type", "Issued To",
                "Quantity", "Date") < 0) {
        return STATUS_FILE_ERROR;
    }

    int count = 0;

    for (int i = 0; i < data->transaction_count; i++) {
        const Transaction_t *transaction = &data->transactions[i];

        if (strcmp(transaction->component_id, component_id) == 0 &&
            strcmp(transaction->lab_id, lab_id) == 0) {

            if (transaction->type != TRANSACTION_ISSUE &&
                transaction->type != TRANSACTION_RETURN) {
                return STATUS_INVALID_INPUT;
            }

            if (fprintf(output,
                        "%-12s %-10s %-20s %-10d %-12s\n",
                        transaction->transaction_id,
                        getTransactionTypeName(transaction->type),
                        transaction->issued_to,
                        transaction->quantity,
                        transaction->date) < 0) {
                return STATUS_FILE_ERROR;
            }

            count++;
        }
    }

    if (fprintf(output,
                "\nTotal transactions: %d\n", count) < 0) {
        return STATUS_FILE_ERROR;
    }

    return STATUS_SUCCESS;
}
