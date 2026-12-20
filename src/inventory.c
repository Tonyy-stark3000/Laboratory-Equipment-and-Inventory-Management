
#include "include/inventory.h"
#include "include/lab.h"

#include <ctype.h>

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

/*
 * Finds a component using both Component ID and Lab ID.
 * This allows the same Component ID in different labs.
 */
Component_t *findComponent(
    AppData_t *data,
    const char *component_id,
    const char *lab_id)
{
    if (data == NULL ||
        !isValidId(component_id) ||
        !isLabIdValid(lab_id))
    {
        return NULL;
    }

    if (data->component_count < 0 ||
        data->component_count > MAX_COMPONENTS)
    {
        return NULL;
    }

    for (int i = 0; i < data->component_count; i++)
    {
        if (strcmp(data->components[i].component_id, component_id) == 0 &&
            strcmp(data->components[i].lab_id, lab_id) == 0)
        {
            return &data->components[i];
        }
    }

    return NULL;
}

/*
 * Adds a new component to a registered laboratory.
 */
Status_t addComponent(
    AppData_t *data,
    const Component_t *component)
{
    if (data == NULL || component == NULL)
    {
        return STATUS_INVALID_INPUT;
    }

    if (data->component_count < 0 ||
        data->component_count > MAX_COMPONENTS)
    {
        return STATUS_INVALID_STATE;
    }

    /* Validate component and laboratory IDs. */
    if (!isValidId(component->component_id) ||
        !isLabIdValid(component->lab_id))
    {
        return STATUS_INVALID_INPUT;
    }

    /* Validate component details. */
    if (!isValidText(component->name, NAME_LEN) ||
        !isValidText(component->category, CATEGORY_LEN) ||
        !isValidText(component->specification, SPEC_LEN))
    {
        return STATUS_INVALID_INPUT;
    }

    /* Stock values cannot be negative. */
    if (component->quantity < 0 ||
        component->minimum_stock < 0)
    {
        return STATUS_INVALID_INPUT;
    }

    /* Referenced laboratory must exist. */
    if (findLabById(data, component->lab_id) == NULL)
    {
        return STATUS_NOT_FOUND;
    }

    /* Component ID must be unique within the same lab. */
    if (findComponent(
            data,
            component->component_id,
            component->lab_id) != NULL)
    {
        return STATUS_DUPLICATE;
    }

    if (data->component_count >= MAX_COMPONENTS)
    {
        return STATUS_CAPACITY_FULL;
    }

    /* Store the component record. */
    data->components[data->component_count] = *component;
    data->component_count++;

    return STATUS_SUCCESS;
}

/*
 * Checks whether stock has reached its minimum threshold.
 */
bool checkLowStock(const Component_t *component)
{
    if (component == NULL ||
        component->quantity < 0 ||
        component->minimum_stock < 0)
    {
        return false;
    }

    return component->quantity <= component->minimum_stock;
}

/*
 * Updates component stock by a positive or negative amount.
 */
Status_t updateComponentStock(
    AppData_t *data,
    const char *component_id,
    const char *lab_id,
    int quantity_change)
{
    if (data == NULL ||
        !isValidId(component_id) ||
        !isLabIdValid(lab_id))
    {
        return STATUS_INVALID_INPUT;
    }

    if (data->component_count < 0 ||
        data->component_count > MAX_COMPONENTS)
    {
        return STATUS_INVALID_STATE;
    }

    Component_t *component =
        findComponent(data, component_id, lab_id);

    if (component == NULL)
    {
        return STATUS_NOT_FOUND;
    }

    /* Calculate using long long to prevent integer overflow. */
    long long updated_quantity =
        (long long)component->quantity + quantity_change;

    if (updated_quantity < 0)
    {
        return STATUS_INSUFFICIENT_STOCK;
    }

    if (updated_quantity > 2147483647LL)
    {
        return STATUS_INVALID_INPUT;
    }

    component->quantity = (int)updated_quantity;

    return STATUS_SUCCESS;
}

/*
 * Counts the number of component records in a laboratory.
 */
int countComponentsByLab(
    const AppData_t *data,
    const char *lab_id)
{
    if (data == NULL || !isLabIdValid(lab_id))
    {
        return -1;
    }

    if (data->component_count < 0 ||
        data->component_count > MAX_COMPONENTS ||
        data->lab_count < 0 ||
        data->lab_count > MAX_LABS)
    {
        return -1;
    }

    /* Verify laboratory existence. */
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

    for (int i = 0; i < data->component_count; i++)
    {
        if (strcmp(data->components[i].lab_id, lab_id) == 0)
        {
            count++;
        }
    }

    return count;
}
