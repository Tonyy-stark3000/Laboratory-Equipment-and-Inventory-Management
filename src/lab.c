#include "/mnt/d/Coding/Mini_Project/include/lab.h"
#include <ctype.h>

/*
 * Checks whether a string is non-empty, contains at least
 * one non-whitespace character, and is null-terminated
 * within its allocated buffer.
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

    /* No null terminator found within the buffer. */
    return false;
}

/*
 * Validates a Lab ID.
 * IDs must contain 1 to 15 characters.
 */
bool isLabIdValid(const char *lab_id)
{
    if (lab_id == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < ID_LEN; i++)
    {
        unsigned char ch = (unsigned char)lab_id[i];

        if (ch == '\0')
        {
            return (i > 0);
        }

        if (!isalnum(ch) && ch != '-' && ch != '_')
        {
            return false;
        }
    }

    /* ID exceeds the maximum allowed length. */
    return false;
}

/* Finds a lab by its unique ID. */
Lab_t *findLabById(AppData_t *data, const char *lab_id)
{
    if (data == NULL || !isLabIdValid(lab_id))
    {
        return NULL;
    }

    if (data->lab_count < 0 || data->lab_count > MAX_LABS)
    {
        return NULL;
    }

    for (int i = 0; i < data->lab_count; i++)
    {
        if (strcmp(data->labs[i].lab_id, lab_id) == 0)
        {
            return &data->labs[i];
        }
    }

    return NULL;
}

/* Adds a new laboratory to the application. */
Status_t addLab(AppData_t *data, const Lab_t *lab)
{
    if (data == NULL || lab == NULL)
    {
        return STATUS_INVALID_INPUT;
    }

    if (data->lab_count < 0 || data->lab_count > MAX_LABS)
    {
        return STATUS_INVALID_STATE;
    }

    /* Validate Lab ID. */
    if (!isLabIdValid(lab->lab_id))
    {
        return STATUS_INVALID_INPUT;
    }

    /* Validate laboratory name and building. */
    if (!isValidText(lab->lab_name, NAME_LEN) ||
        !isValidText(lab->building, BUILDING_LEN))
    {
        return STATUS_INVALID_INPUT;
    }

    /* Check for duplicate Lab ID. */
    if (findLabById(data, lab->lab_id) != NULL)
    {
        return STATUS_DUPLICATE;
    }

    /* Check available storage capacity. */
    if (data->lab_count >= MAX_LABS)
    {
        return STATUS_CAPACITY_FULL;
    }

    /* Store the new laboratory. */
    data->labs[data->lab_count] = *lab;
    data->lab_count++;

    return STATUS_SUCCESS;
}
