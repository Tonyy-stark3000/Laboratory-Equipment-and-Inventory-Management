
#include "include/storage.h"

#include <errno.h>
#include <limits.h>

/* Maximum length of one stored record. */
#define STORAGE_LINE_LEN 512
#define STORAGE_PATH_LEN 512

/* ---------------------------------------------------------
   Helper functions
   --------------------------------------------------------- */

/* Creates a complete file path from directory and filename. */
static bool buildPath(char *path, size_t size,
                      const char *directory, const char *filename)
{
    int result;

    if (path == NULL || directory == NULL || filename == NULL ||
        directory[0] == '\0' || filename[0] == '\0') {
        return false;
    }

    result = snprintf(path, size, "%s/%s", directory, filename);

    return result >= 0 && (size_t)result < size;
}

/* Checks whether a field can safely be stored in our format. */
static bool isSafeField(const char *value, bool allow_empty)
{
    if (value == NULL) {
        return false;
    }

    if (!allow_empty && value[0] == '\0') {
        return false;
    }

    return strpbrk(value, "|\r\n") == NULL;
}

/* Copies a field only if it fits in the destination. */
static bool copyField(char *destination, size_t size,
                      const char *source, bool allow_empty)
{
    size_t length;

    if (destination == NULL || source == NULL || size == 0 ||
        !isSafeField(source, allow_empty)) {
        return false;
    }

    length = strlen(source);

    if (length >= size) {
        return false;
    }

    strcpy(destination, source);
    return true;
}

/* Converts a string to an integer safely. */
static bool parseInteger(const char *value, int *result)
{
    char *end;
    long number;

    if (value == NULL || result == NULL || value[0] == '\0') {
        return false;
    }

    errno = 0;
    number = strtol(value, &end, 10);

    if (errno != 0 || *end != '\0' ||
        number < INT_MIN || number > INT_MAX) {
        return false;
    }

    *result = (int)number;
    return true;
}

/*
 * Reads one record and separates its fields using '|'.
 * Empty fields are preserved.
 *
 * Returns:
 *   1  = record successfully read
 *   0  = end of file
 *  -1  = read or format error
 */
static int readRecord(FILE *file, char *line, size_t line_size,
                      char *fields[], int field_count)
{
    char *position;
    char *separator;
    size_t length;
    int i;

    if (fgets(line, (int)line_size, file) == NULL) {
        return feof(file) ? 0 : -1;
    }

    length = strlen(line);

    if (length > 0 && line[length - 1] == '\n') {
        line[--length] = '\0';
    } else if (!feof(file) && length == line_size - 1) {
        return -1;
    }

    if (length > 0 && line[length - 1] == '\r') {
        line[--length] = '\0';
    }

    if (length == 0) {
        return -1;
    }

    position = line;

    for (i = 0; i < field_count; i++) {
        fields[i] = position;

        separator = strchr(position, '|');

        if (i < field_count - 1) {
            if (separator == NULL) {
                return -1;
            }

            *separator = '\0';
            position = separator + 1;
        } else if (separator != NULL) {
            return -1;
        }
    }

    return 1;
}

/* ---------------------------------------------------------
   Save functions
   --------------------------------------------------------- */

static Status_t saveLabs(const AppData_t *data, const char *directory)
{
    char path[STORAGE_PATH_LEN];
    FILE *file;
    int i;

    if (!buildPath(path, sizeof(path), directory, "labs.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "w");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    for (i = 0; i < data->lab_count; i++) {
        const Lab_t *lab = &data->labs[i];

        if (!isSafeField(lab->lab_id, false) ||
            !isSafeField(lab->lab_name, false) ||
            !isSafeField(lab->building, false) ||
            fprintf(file, "%s|%s|%s\n",
                    lab->lab_id, lab->lab_name,
                    lab->building) < 0) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t saveEquipment(const AppData_t *data, const char *directory)
{
    char path[STORAGE_PATH_LEN];
    FILE *file;
    int i;

    if (!buildPath(path, sizeof(path), directory, "equipment.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "w");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    for (i = 0; i < data->equipment_count; i++) {
        const Equipment_t *item = &data->equipment[i];

        if (!isSafeField(item->equipment_id, false) ||
            !isSafeField(item->lab_id, false) ||
            !isSafeField(item->name, false) ||
            !isSafeField(item->category, false) ||
            item->status < EQUIPMENT_AVAILABLE ||
            item->status > EQUIPMENT_RETIRED ||
            fprintf(file, "%s|%s|%s|%s|%d\n",
                    item->equipment_id, item->lab_id,
                    item->name, item->category,
                    (int)item->status) < 0) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t saveMaintenance(const AppData_t *data,
                                const char *directory)
{
    char path[STORAGE_PATH_LEN];
    FILE *file;
    int i;

    if (!buildPath(path, sizeof(path), directory, "maintenance.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "w");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    for (i = 0; i < data->maintenance_count; i++) {
        const MaintenanceRecord_t *item = &data->maintenance[i];

        if (!isSafeField(item->record_id, false) ||
            !isSafeField(item->equipment_id, false) ||
            !isSafeField(item->reported_date, false) ||
            !isSafeField(item->description, false) ||
            !isSafeField(item->action_taken, true) ||
            !isSafeField(item->completion_date, true) ||
            item->status < MAINTENANCE_OPEN ||
            item->status > MAINTENANCE_RESOLVED ||
            fprintf(file, "%s|%s|%s|%s|%s|%s|%d\n",
                    item->record_id, item->equipment_id,
                    item->reported_date, item->description,
                    item->action_taken, item->completion_date,
                    (int)item->status) < 0) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t saveComponents(const AppData_t *data,
                               const char *directory)
{
    char path[STORAGE_PATH_LEN];
    FILE *file;
    int i;

    if (!buildPath(path, sizeof(path), directory, "components.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "w");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    for (i = 0; i < data->component_count; i++) {
        const Component_t *item = &data->components[i];

        if (!isSafeField(item->component_id, false) ||
            !isSafeField(item->lab_id, false) ||
            !isSafeField(item->name, false) ||
            !isSafeField(item->category, false) ||
            !isSafeField(item->specification, false) ||
            item->quantity < 0 || item->minimum_stock < 0 ||
            fprintf(file, "%s|%s|%s|%s|%s|%d|%d\n",
                    item->component_id, item->lab_id,
                    item->name, item->category,
                    item->specification, item->quantity,
                    item->minimum_stock) < 0) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t saveTransactions(const AppData_t *data,
                                 const char *directory)
{
    char path[STORAGE_PATH_LEN];
    FILE *file;
    int i;

    if (!buildPath(path, sizeof(path), directory, "transactions.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "w");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    for (i = 0; i < data->transaction_count; i++) {
        const Transaction_t *item = &data->transactions[i];

        if (!isSafeField(item->transaction_id, false) ||
            !isSafeField(item->component_id, false) ||
            !isSafeField(item->lab_id, false) ||
            !isSafeField(item->issued_to, false) ||
            !isSafeField(item->date, false) ||
            item->quantity <= 0 ||
            (item->type != TRANSACTION_ISSUE &&
             item->type != TRANSACTION_RETURN) ||
            fprintf(file, "%s|%s|%s|%s|%d|%d|%s\n",
                    item->transaction_id, item->component_id,
                    item->lab_id, item->issued_to,
                    item->quantity, (int)item->type,
                    item->date) < 0) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

/* ---------------------------------------------------------
   Load functions
   --------------------------------------------------------- */

static Status_t loadLabs(AppData_t *data, const char *directory)
{
    char path[STORAGE_PATH_LEN];
    char line[STORAGE_LINE_LEN];
    char *fields[3];
    FILE *file;
    int result;

    if (!buildPath(path, sizeof(path), directory, "labs.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "r");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    while ((result = readRecord(file, line, sizeof(line), fields, 3)) == 1) {
        Lab_t *item;

        if (data->lab_count >= MAX_LABS) {
            fclose(file);
            return STATUS_CAPACITY_FULL;
        }

        item = &data->labs[data->lab_count];

        if (!copyField(item->lab_id, sizeof(item->lab_id), fields[0], false) ||
            !copyField(item->lab_name, sizeof(item->lab_name), fields[1], false) ||
            !copyField(item->building, sizeof(item->building), fields[2], false)) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        data->lab_count++;
    }

    fclose(file);
    return result == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t loadEquipment(AppData_t *data, const char *directory)
{
    char path[STORAGE_PATH_LEN];
    char line[STORAGE_LINE_LEN];
    char *fields[5];
    FILE *file;
    int result;

    if (!buildPath(path, sizeof(path), directory, "equipment.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "r");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    while ((result = readRecord(file, line, sizeof(line), fields, 5)) == 1) {
        Equipment_t *item;
        int status;

        if (data->equipment_count >= MAX_EQUIPMENT) {
            fclose(file);
            return STATUS_CAPACITY_FULL;
        }

        if (!parseInteger(fields[4], &status) ||
            status < EQUIPMENT_AVAILABLE || status > EQUIPMENT_RETIRED) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item = &data->equipment[data->equipment_count];

        if (!copyField(item->equipment_id, sizeof(item->equipment_id), fields[0], false) ||
            !copyField(item->lab_id, sizeof(item->lab_id), fields[1], false) ||
            !copyField(item->name, sizeof(item->name), fields[2], false) ||
            !copyField(item->category, sizeof(item->category), fields[3], false)) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item->status = (EquipmentStatus_t)status;
        data->equipment_count++;
    }

    fclose(file);
    return result == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t loadMaintenance(AppData_t *data, const char *directory)
{
    char path[STORAGE_PATH_LEN];
    char line[STORAGE_LINE_LEN];
    char *fields[7];
    FILE *file;
    int result;

    if (!buildPath(path, sizeof(path), directory, "maintenance.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "r");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    while ((result = readRecord(file, line, sizeof(line), fields, 7)) == 1) {
        MaintenanceRecord_t *item;
        int status;

        if (data->maintenance_count >= MAX_MAINTENANCE) {
            fclose(file);
            return STATUS_CAPACITY_FULL;
        }

        if (!parseInteger(fields[6], &status) ||
            status < MAINTENANCE_OPEN || status > MAINTENANCE_RESOLVED) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item = &data->maintenance[data->maintenance_count];

        if (!copyField(item->record_id, sizeof(item->record_id), fields[0], false) ||
            !copyField(item->equipment_id, sizeof(item->equipment_id), fields[1], false) ||
            !copyField(item->reported_date, sizeof(item->reported_date), fields[2], false) ||
            !copyField(item->description, sizeof(item->description), fields[3], false) ||
            !copyField(item->action_taken, sizeof(item->action_taken), fields[4], true) ||
            !copyField(item->completion_date, sizeof(item->completion_date), fields[5], true)) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item->status = (MaintenanceStatus_t)status;
        data->maintenance_count++;
    }

    fclose(file);
    return result == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t loadComponents(AppData_t *data, const char *directory)
{
    char path[STORAGE_PATH_LEN];
    char line[STORAGE_LINE_LEN];
    char *fields[7];
    FILE *file;
    int result;

    if (!buildPath(path, sizeof(path), directory, "components.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "r");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    while ((result = readRecord(file, line, sizeof(line), fields, 7)) == 1) {
        Component_t *item;
        int quantity;
        int minimum_stock;

        if (data->component_count >= MAX_COMPONENTS) {
            fclose(file);
            return STATUS_CAPACITY_FULL;
        }

        if (!parseInteger(fields[5], &quantity) ||
            !parseInteger(fields[6], &minimum_stock) ||
            quantity < 0 || minimum_stock < 0) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item = &data->components[data->component_count];

        if (!copyField(item->component_id, sizeof(item->component_id), fields[0], false) ||
            !copyField(item->lab_id, sizeof(item->lab_id), fields[1], false) ||
            !copyField(item->name, sizeof(item->name), fields[2], false) ||
            !copyField(item->category, sizeof(item->category), fields[3], false) ||
            !copyField(item->specification, sizeof(item->specification), fields[4], false)) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item->quantity = quantity;
        item->minimum_stock = minimum_stock;
        data->component_count++;
    }

    fclose(file);
    return result == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

static Status_t loadTransactions(AppData_t *data, const char *directory)
{
    char path[STORAGE_PATH_LEN];
    char line[STORAGE_LINE_LEN];
    char *fields[7];
    FILE *file;
    int result;

    if (!buildPath(path, sizeof(path), directory, "transactions.txt")) {
        return STATUS_INVALID_INPUT;
    }

    file = fopen(path, "r");

    if (file == NULL) {
        return STATUS_FILE_ERROR;
    }

    while ((result = readRecord(file, line, sizeof(line), fields, 7)) == 1) {
        Transaction_t *item;
        int quantity;
        int type;

        if (data->transaction_count >= MAX_TRANSACTIONS) {
            fclose(file);
            return STATUS_CAPACITY_FULL;
        }

        if (!parseInteger(fields[4], &quantity) ||
            !parseInteger(fields[5], &type) ||
            quantity <= 0 ||
            (type != TRANSACTION_ISSUE && type != TRANSACTION_RETURN)) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item = &data->transactions[data->transaction_count];

        if (!copyField(item->transaction_id, sizeof(item->transaction_id), fields[0], false) ||
            !copyField(item->component_id, sizeof(item->component_id), fields[1], false) ||
            !copyField(item->lab_id, sizeof(item->lab_id), fields[2], false) ||
            !copyField(item->issued_to, sizeof(item->issued_to), fields[3], false) ||
            !copyField(item->date, sizeof(item->date), fields[6], false)) {
            fclose(file);
            return STATUS_FILE_ERROR;
        }

        item->quantity = quantity;
        item->type = (TransactionType_t)type;
        data->transaction_count++;
    }

    fclose(file);
    return result == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

/* ---------------------------------------------------------
   Public functions
   --------------------------------------------------------- */

Status_t saveAllData(const AppData_t *data, const char *directory)
{
    Status_t status;

    if (data == NULL || directory == NULL || directory[0] == '\0') {
        return STATUS_INVALID_INPUT;
    }

    if (data->lab_count < 0 || data->lab_count > MAX_LABS ||
        data->equipment_count < 0 || data->equipment_count > MAX_EQUIPMENT ||
        data->maintenance_count < 0 || data->maintenance_count > MAX_MAINTENANCE ||
        data->component_count < 0 || data->component_count > MAX_COMPONENTS ||
        data->transaction_count < 0 || data->transaction_count > MAX_TRANSACTIONS) {
        return STATUS_INVALID_INPUT;
    }

    status = saveLabs(data, directory);
    if (status != STATUS_SUCCESS) return status;

    status = saveEquipment(data, directory);
    if (status != STATUS_SUCCESS) return status;

    status = saveMaintenance(data, directory);
    if (status != STATUS_SUCCESS) return status;

    status = saveComponents(data, directory);
    if (status != STATUS_SUCCESS) return status;

    return saveTransactions(data, directory);
}

Status_t loadAllData(AppData_t *data, const char *directory)
{
    AppData_t temporary = {0};
    Status_t status;

    if (data == NULL || directory == NULL || directory[0] == '\0') {
        return STATUS_INVALID_INPUT;
    }

    status = loadLabs(&temporary, directory);
    if (status != STATUS_SUCCESS) return status;

    status = loadEquipment(&temporary, directory);
    if (status != STATUS_SUCCESS) return status;

    status = loadMaintenance(&temporary, directory);
    if (status != STATUS_SUCCESS) return status;

    status = loadComponents(&temporary, directory);
    if (status != STATUS_SUCCESS) return status;

    status = loadTransactions(&temporary, directory);
    if (status != STATUS_SUCCESS) return status;

    /* Update the application's data only after every file loads. */
    *data = temporary;

    return STATUS_SUCCESS;
}
