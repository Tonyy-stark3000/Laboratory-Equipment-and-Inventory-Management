
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

Status_t issueComponent(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *issued_to,
    int quantity,
    const char *date
);

Status_t returnComponent(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *issued_to,
    int quantity,
    const char *date
);

Transaction_t *findTransactionById(
    AppData_t *data,
    const char *transaction_id
);

int getOutstandingQuantity(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id
);

int countTransactionsByComponent(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id
);

#ifdef __cplusplus
}
#endif

#endif
