
#include "include/transaction.h"
#include "include/inventory.h"

#include <ctype.h>
#include <limits.h>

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

/* Validate non-empty text */
static bool isValidText(const char *text, size_t max_length)
{
    if (text == NULL || text[0] == '\0') {
        return false;
    }

    size_t length = strlen(text);

    return length < max_length;
}

/* Validate date in YYYY-MM-DD format */
static bool isValidDate(const char *date)
{
    if (date == NULL || strlen(date) != 10) {
        return false;
    }

    if (date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (!isdigit((unsigned char)date[i])) {
            return false;
        }
    }

    int year = (date[0] - '0') * 1000 +
               (date[1] - '0') * 100 +
               (date[2] - '0') * 10 +
               (date[3] - '0');

    int month = (date[5] - '0') * 10 +
                (date[6] - '0');

    int day = (date[8] - '0') * 10 +
              (date[9] - '0');

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    int days_in_month[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leap_year = (year % 400 == 0) ||
                     (year % 4 == 0 && year % 100 != 0);

    if (leap_year) {
        days_in_month[1] = 29;
    }

    return day >= 1 && day <= days_in_month[month - 1];
}

/* Find transaction by unique ID */
Transaction_t *findTransactionById(
    AppData_t *data,
    const char *transaction_id)
{
    if (data == NULL || !isValidId(transaction_id)) {
        return NULL;
    }

    if (data->transaction_count < 0 ||
        data->transaction_count > MAX_TRANSACTIONS) {
        return NULL;
    }

    for (int i = 0; i < data->transaction_count; i++) {
        if (strcmp(data->transactions[i].transaction_id,
                   transaction_id) == 0) {
            return &data->transactions[i];
        }
    }

    return NULL;
}

/* Calculate total outstanding issued quantity */
int getOutstandingQuantity(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id)
{
    if (data == NULL ||
        !isValidId(component_id) ||
        !isValidId(lab_id)) {
        return -1;
    }

    if (data->transaction_count < 0 ||
        data->transaction_count > MAX_TRANSACTIONS) {
        return -1;
    }

    long long outstanding = 0;

    for (int i = 0; i < data->transaction_count; i++) {
        const Transaction_t *transaction = &data->transactions[i];

        if (strcmp(transaction->component_id, component_id) != 0 ||
            strcmp(transaction->lab_id, lab_id) != 0) {
            continue;
        }

        if (transaction->type == TRANSACTION_ISSUE) {
            outstanding += transaction->quantity;
        }
        else if (transaction->type == TRANSACTION_RETURN) {
            outstanding -= transaction->quantity;
        }
        else {
            return -1;
        }

        if (outstanding < 0 || outstanding > INT_MAX) {
            return -1;
        }
    }

    return (int)outstanding;
}

/* Add a transaction record */
static Status_t addTransaction(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *issued_to,
    int quantity,
    TransactionType_t type,
    const char *date)
{
    if (data->transaction_count < 0 ||
        data->transaction_count > MAX_TRANSACTIONS) {
        return STATUS_INVALID_INPUT;
    }

    if (data->transaction_count >= MAX_TRANSACTIONS) {
        return STATUS_CAPACITY_FULL;
    }

    if (findTransactionById(data, transaction_id) != NULL) {
        return STATUS_DUPLICATE;
    }

    Transaction_t transaction = {0};

    strcpy(transaction.transaction_id, transaction_id);
    strcpy(transaction.component_id, component_id);
    strcpy(transaction.lab_id, lab_id);
    strcpy(transaction.issued_to, issued_to);

    transaction.quantity = quantity;
    transaction.type = type;

    strcpy(transaction.date, date);

    data->transactions[data->transaction_count] = transaction;
    data->transaction_count++;

    return STATUS_SUCCESS;
}

/* Issue components from laboratory stock */
Status_t issueComponent(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *issued_to,
    int quantity,
    const char *date)
{
    if (data == NULL ||
        !isValidId(transaction_id) ||
        !isValidId(component_id) ||
        !isValidId(lab_id) ||
        !isValidText(issued_to, NAME_LEN) ||
        !isValidDate(date) ||
        quantity <= 0) {
        return STATUS_INVALID_INPUT;
    }

    if (data->transaction_count < 0 ||
        data->transaction_count > MAX_TRANSACTIONS) {
        return STATUS_INVALID_INPUT;
    }

    if (findTransactionById(data, transaction_id) != NULL) {
        return STATUS_DUPLICATE;
    }

    Component_t *component = findComponent(data, component_id, lab_id);

    if (component == NULL) {
        return STATUS_NOT_FOUND;
    }

    if (component->quantity < quantity) {
        return STATUS_INSUFFICIENT_STOCK;
    }

    Status_t stock_status = updateComponentStock(
        data, component_id, lab_id, -quantity
    );

    if (stock_status != STATUS_SUCCESS) {
        return stock_status;
    }

    Status_t transaction_status = addTransaction(
        data,
        transaction_id,
        component_id,
        lab_id,
        issued_to,
        quantity,
        TRANSACTION_ISSUE,
        date
    );

    if (transaction_status != STATUS_SUCCESS) {
        updateComponentStock(data, component_id, lab_id, quantity);
        return transaction_status;
    }

    return STATUS_SUCCESS;
}

/* Return previously issued components */
Status_t returnComponent(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *issued_to,
    int quantity,
    const char *date)
{
    if (data == NULL ||
        !isValidId(transaction_id) ||
        !isValidId(component_id) ||
        !isValidId(lab_id) ||
        !isValidText(issued_to, NAME_LEN) ||
        !isValidDate(date) ||
        quantity <= 0) {
        return STATUS_INVALID_INPUT;
    }

    if (data->transaction_count < 0 ||
        data->transaction_count > MAX_TRANSACTIONS) {
        return STATUS_INVALID_INPUT;
    }

    if (findTransactionById(data, transaction_id) != NULL) {
        return STATUS_DUPLICATE;
    }

    Component_t *component = findComponent(data, component_id, lab_id);

    if (component == NULL) {
        return STATUS_NOT_FOUND;
    }

    int outstanding = getOutstandingQuantity(data, component_id, lab_id);

    if (outstanding < 0) {
        return STATUS_INVALID_STATE;
    }

    if (quantity > outstanding) {
        return STATUS_INVALID_STATE;
    }

    Status_t stock_status = updateComponentStock(
        data, component_id, lab_id, quantity
    );

    if (stock_status != STATUS_SUCCESS) {
        return stock_status;
    }

    Status_t transaction_status = addTransaction(
        data,
        transaction_id,
        component_id,
        lab_id,
        issued_to,
        quantity,
        TRANSACTION_RETURN,
        date
    );

    if (transaction_status != STATUS_SUCCESS) {
        updateComponentStock(data, component_id, lab_id, -quantity);
        return transaction_status;
    }

    return STATUS_SUCCESS;
}

/* Count transactions for a component in a laboratory */
int countTransactionsByComponent(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id)
{
    if (data == NULL ||
        !isValidId(component_id) ||
        !isValidId(lab_id)) {
        return -1;
    }

    if (data->transaction_count < 0 ||
        data->transaction_count > MAX_TRANSACTIONS) {
        return -1;
    }

    int count = 0;

    for (int i = 0; i < data->transaction_count; i++) {
        if (strcmp(data->transactions[i].component_id, component_id) == 0 &&
            strcmp(data->transactions[i].lab_id, lab_id) == 0) {
            count++;
        }
    }

    return count;
}
