
#include "/mnt/d/Coding/Mini_Project/include/maintenance.h"
#include "/mnt/d/Coding/Mini_Project/include/equipment.h"

#include <ctype.h>
#include <string.h>

/* Validates IDs using letters, digits, hyphens and underscores. */
static bool isValidId(const char *id)
{
    if (id == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < ID_LEN; i++)
    {
        unsigned char ch = (unsigned char)id[i];

        if (ch == '\0')
        {
            return i > 0;
        }

        if (!isalnum(ch) && ch != '-' && ch != '_')
        {
            return false;
        }
    }

    return false;
}

/* Validates non-empty text within a fixed-size buffer. */
static bool isValidText(const char *text, size_t max_length)
{
    bool has_content = false;

    if (text == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < max_length; i++)
    {
        unsigned char ch = (unsigned char)text[i];

        if (ch == '\0')
        {
            return has_content;
        }

        if (!isspace(ch))
        {
            has_content = true;
        }
    }

    return false;
}

/* Checks whether a year is a leap year. */
static bool isLeapYear(int year)
{
    return (year % 400 == 0) ||
           (year % 4 == 0 && year % 100 != 0);
}

/*
 * Validates dates in YYYY-MM-DD format,
 * including the number of days in each month.
 */
static bool isValidDate(const char *date)
{
    if (date == NULL || strlen(date) != 10)
    {
        return false;
    }

    if (date[4] != '-' || date[7] != '-')
    {
        return false;
    }

    for (int i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
        {
            continue;
        }

        if (!isdigit((unsigned char)date[i]))
        {
            return false;
        }
    }

    int year =
        (date[0] - '0') * 1000 +
        (date[1] - '0') * 100 +
        (date[2] - '0') * 10 +
        (date[3] - '0');

    int month =
        (date[5] - '0') * 10 +
        (date[6] - '0');

    int day =
        (date[8] - '0') * 10 +
        (date[9] - '0');

    if (year < 1 || month < 1 || month > 12)
    {
        return false;
    }

    const int days_in_month[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int max_days = days_in_month[month - 1];

    if (month == 2 && isLeapYear(year))
    {
        max_days = 29;
    }

    return day >= 1 && day <= max_days;
}

/* Finds a maintenance record by its ID. */
MaintenanceRecord_t *findMaintenanceById(
    AppData_t *data,
    const char *record_id)
{
    if (data == NULL || !isValidId(record_id))
    {
        return NULL;
    }

    if (data->maintenance_count < 0 ||
        data->maintenance_count > MAX_MAINTENANCE)
    {
        return NULL;
    }

    for (int i = 0; i < data->maintenance_count; i++)
    {
        if (strcmp(data->maintenance[i].record_id,
                   record_id) == 0)
        {
            return &data->maintenance[i];
        }
    }

    return NULL;
}

/*
 * Reports a fault and creates an OPEN maintenance record.
 */
Status_t reportFault(
    AppData_t *data,
    const char *record_id,
    const char *equipment_id,
    const char *reported_date,
    const char *description)
{
    if (data == NULL)
    {
        return STATUS_INVALID_INPUT;
    }

    if (data->maintenance_count < 0 ||
        data->maintenance_count > MAX_MAINTENANCE)
    {
        return STATUS_INVALID_STATE;
    }

    if (!isValidId(record_id) ||
        !isValidId(equipment_id) ||
        !isValidDate(reported_date) ||
        !isValidText(description, DESC_LEN))
    {
        return STATUS_INVALID_INPUT;
    }

    /* Check for duplicate maintenance record ID. */
    if (findMaintenanceById(data, record_id) != NULL)
    {
        return STATUS_DUPLICATE;
    }

    /* Find the associated equipment. */
    Equipment_t *equipment =
        findEquipmentById(data, equipment_id);

    if (equipment == NULL)
    {
        return STATUS_NOT_FOUND;
    }

    /* Only available equipment can be reported faulty. */
    if (equipment->status != EQUIPMENT_AVAILABLE)
    {
        return STATUS_INVALID_STATE;
    }

    /* Only one unresolved maintenance record per equipment. */
    for (int i = 0; i < data->maintenance_count; i++)
    {
        if (strcmp(data->maintenance[i].equipment_id,
                   equipment_id) == 0 &&
            data->maintenance[i].status != MAINTENANCE_RESOLVED)
        {
            return STATUS_INVALID_STATE;
        }
    }

    if (data->maintenance_count >= MAX_MAINTENANCE)
    {
        return STATUS_CAPACITY_FULL;
    }

    /* Prepare a new maintenance record. */
    MaintenanceRecord_t record = {0};

    strcpy(record.record_id, record_id);
    strcpy(record.equipment_id, equipment_id);
    strcpy(record.reported_date, reported_date);
    strcpy(record.description, description);

    record.status = MAINTENANCE_OPEN;

    /* Save record and update equipment status. */
    data->maintenance[data->maintenance_count] = record;
    data->maintenance_count++;

    equipment->status = EQUIPMENT_FAULTY;

    return STATUS_SUCCESS;
}

/*
 * Updates maintenance status while synchronising
 * the associated equipment status.
 */
Status_t updateMaintenanceStatus(
    AppData_t *data,
    const char *record_id,
    MaintenanceStatus_t new_status,
    const char *action_taken,
    const char *completion_date)
{
    if (data == NULL || !isValidId(record_id))
    {
        return STATUS_INVALID_INPUT;
    }

    MaintenanceRecord_t *record =
        findMaintenanceById(data, record_id);

    if (record == NULL)
    {
        return STATUS_NOT_FOUND;
    }

    Equipment_t *equipment =
        findEquipmentById(data, record->equipment_id);

    if (equipment == NULL)
    {
        return STATUS_INVALID_STATE;
    }

    /* OPEN -> IN_PROGRESS */
    if (record->status == MAINTENANCE_OPEN &&
        new_status == MAINTENANCE_IN_PROGRESS)
    {
        if (equipment->status != EQUIPMENT_FAULTY)
        {
            return STATUS_INVALID_STATE;
        }

        record->status = MAINTENANCE_IN_PROGRESS;
        equipment->status = EQUIPMENT_UNDER_MAINTENANCE;

        return STATUS_SUCCESS;
    }

    /* IN_PROGRESS -> RESOLVED */
    if (record->status == MAINTENANCE_IN_PROGRESS &&
        new_status == MAINTENANCE_RESOLVED)
    {
        if (equipment->status != EQUIPMENT_UNDER_MAINTENANCE)
        {
            return STATUS_INVALID_STATE;
        }

        if (!isValidText(action_taken, DESC_LEN) ||
            !isValidDate(completion_date))
        {
            return STATUS_INVALID_INPUT;
        }

        /* YYYY-MM-DD dates can be compared lexicographically. */
        if (strcmp(completion_date, record->reported_date) < 0)
        {
            return STATUS_INVALID_DATE;
        }

        strcpy(record->action_taken, action_taken);
        strcpy(record->completion_date, completion_date);

        record->status = MAINTENANCE_RESOLVED;
        equipment->status = EQUIPMENT_AVAILABLE;

        return STATUS_SUCCESS;
    }

    /* All other transitions are invalid. */
    return STATUS_INVALID_STATE;
}

/*
 * Counts maintenance records associated with an equipment item.
 */
int countMaintenanceByEquipment(
    const AppData_t *data,
    const char *equipment_id)
{
    if (data == NULL || !isValidId(equipment_id))
    {
        return -1;
    }

    if (data->maintenance_count < 0 ||
        data->maintenance_count > MAX_MAINTENANCE)
    {
        return -1;
    }

    int count = 0;

    for (int i = 0; i < data->maintenance_count; i++)
    {
        if (strcmp(data->maintenance[i].equipment_id,
                   equipment_id) == 0)
        {
            count++;
        }
    }

    return count;
}
