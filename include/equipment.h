
#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Adds new equipment to a registered laboratory.
 */
Status_t addEquipment(AppData_t *data, const Equipment_t *equipment);

/*
 * Finds equipment using its unique Equipment ID.
 */
Equipment_t *findEquipmentById(AppData_t *data, const char *equipment_id);

/*
 * Returns the number of equipment records belonging to a lab.
 * Returns -1 if the input or application state is invalid.
 */
int countEquipmentByLab(const AppData_t *data, const char *lab_id);

#ifdef __cplusplus
}
#endif

#endif /* EQUIPMENT_H */
