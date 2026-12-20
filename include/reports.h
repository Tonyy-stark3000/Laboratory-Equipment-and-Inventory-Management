
#ifndef REPORTS_H
#define REPORTS_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

Status_t generateLowStockReport(
    const AppData_t *data,
    FILE *output
);

Status_t generateEquipmentStatusReport(
    const AppData_t *data,
    FILE *output
);

Status_t generateMaintenanceHistoryReport(
    const AppData_t *data,
    const char *equipment_id,
    FILE *output
);

Status_t generateTransactionHistoryReport(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id,
    FILE *output
);

#ifdef __cplusplus
}
#endif

#endif
