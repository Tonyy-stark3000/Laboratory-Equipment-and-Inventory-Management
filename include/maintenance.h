
#ifndef MAINTENANCE_H
#define MAINTENANCE_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Reports a fault and creates an OPEN maintenance record.
 * The associated equipment status becomes FAULTY.
 */
Status_t reportFault(
    AppData_t *data,
    const char *record_id,
    const char *equipment_id,
    const char *reported_date,
    const char *description
);

/*
 * Finds a maintenance record using its unique record ID.
 */
MaintenanceRecord_t *findMaintenanceById(
    AppData_t *data,
    const char *record_id
);

/*
 * Updates maintenance status.
 * Allowed transitions:
 * OPEN -> IN_PROGRESS
 * IN_PROGRESS -> RESOLVED
 *
 * action_taken and completion_date are required when resolving.
 */
Status_t updateMaintenanceStatus(
    AppData_t *data,
    const char *record_id,
    MaintenanceStatus_t new_status,
    const char *action_taken,
    const char *completion_date
);

/*
 * Returns the number of maintenance records for an equipment item.
 * Returns -1 for invalid input or application state.
 */
int countMaintenanceByEquipment(
    const AppData_t *data,
    const char *equipment_id
);

#ifdef __cplusplus
}
#endif

#endif /* MAINTENANCE_H */
