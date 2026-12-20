
#include "/mnt/d/Coding/Mini_Project/include/equipment.h"
#include "/mnt/d/Coding/Mini_Project/include/lab.h"

#include <ctype.h>

/*
 * Validates an ID.
 * Allowed characters: letters, digits, hyphens and underscores.
 */
static bool isEquipmentIdValid(const char *equipment_id)
{
    if (equipment_id == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < ID_LEN; i++)
    {
        unsigned char ch = (unsigned char)equipment_id[i];

        if (ch == '\0')
        {
            return (i > 0);
        }

        if (!isalnum(ch) && ch != '-' && ch != '_')
        {
            return false;
        }
    }

    return false;
}

/*
 * Checks whether a text field contains valid non-empty text
 * and has a null terminator within its allocated buffer.
 */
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

/*
 * Finds equipment using its unique ID.
 */
Equipment_t *findEquipmentById(
    AppData_t *data,
    const char *equipment_id)
{
    if (data == NULL || !isEquipmentIdValid(equipment_id))
    {
        return NULL;
    }

    if (data->equipment_count < 0 ||
        data->equipment_count > MAX_EQUIPMENT)
    {
        return NULL;
    }

    for (int i = 0; i < data->equipment_count; i++)
    {
        if (strcmp(data->equipment[i].equipment_id,
                   equipment_id) == 0)
        {
            return &data->equipment[i];
        }
    }

    return NULL;
}

/*
 * Adds new equipment to a registered laboratory.
 */
Status_t addEquipment(
    AppData_t *data,
    const Equipment_t *equipment)
{
    if (data == NULL || equipment == NULL)
    {
        return STATUS_INVALID_INPUT;
    }

    if (data->equipment_count < 0 ||
        data->equipment_count > MAX_EQUIPMENT)
    {
        return STATUS_INVALID_STATE;
    }

    /* Validate equipment ID. */
    if (!isEquipmentIdValid(equipment->equipment_id))
    {
        return STATUS_INVALID_INPUT;
    }

    /* Validate associated laboratory ID. */
    if (!isLabIdValid(equipment->lab_id))
    {
        return STATUS_INVALID_INPUT;
    }

    /* Validate equipment name and category. */
    if (!isValidText(equipment->name, NAME_LEN) ||
        !isValidText(equipment->category, CATEGORY_LEN))
    {
        return STATUS_INVALID_INPUT;
    }

    /* New equipment must initially be available. */
    if (equipment->status != EQUIPMENT_AVAILABLE)
    {
        return STATUS_INVALID_STATE;
    }

    /* Ensure that the referenced laboratory exists. */
    if (findLabById(data, equipment->lab_id) == NULL)
    {
        return STATUS_NOT_FOUND;
    }

    /* Equipment IDs must be unique across all laboratories. */
    if (findEquipmentById(data, equipment->equipment_id) != NULL)
    {
        return STATUS_DUPLICATE;
    }

    /* Check available storage capacity. */
    if (data->equipment_count >= MAX_EQUIPMENT)
    {
        return STATUS_CAPACITY_FULL;
    }

    /* Store equipment record. */
    data->equipment[data->equipment_count] = *equipment;
    data->equipment_count++;

    return STATUS_SUCCESS;
}

/*
 * Counts equipment records belonging to a particular lab.
 */
int countEquipmentByLab(
    const AppData_t *data,
    const char *lab_id)
{
    if (data == NULL || !isLabIdValid(lab_id))
    {
        return -1;
    }

    if (data->equipment_count < 0 ||
        data->equipment_count > MAX_EQUIPMENT ||
        data->lab_count < 0 ||
        data->lab_count > MAX_LABS)
    {
        return -1;
    }

    /* Verify that the laboratory exists. */
    bool lab_exists = false;

    for (int i = 0; i < data->lab_count; i++)
    {
        if (strcmp(data->labs[i].lab_id, lab_id) == 0)
        {
            lab_exists = true;
            break;
        }
    }

    if (!lab_exists)
    {
        return -1;
    }

    int count = 0;

    for (int i = 0; i < data->equipment_count; i++)
    {
        if (strcmp(data->equipment[i].lab_id, lab_id) == 0)
        {
            count++;
        }
    }

    return count;
}
