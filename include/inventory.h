
#ifndef INVENTORY_H
#define INVENTORY_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Adds a component to a registered laboratory.
 * Component ID must be unique within that laboratory.
 */
Status_t addComponent(
    AppData_t *data,
    const Component_t *component
);

/*
 * Finds a component using its Component ID and Lab ID.
 * Returns NULL if the component is not found.
 */
Component_t *findComponent(
    AppData_t *data,
    const char *component_id,
    const char *lab_id
);

/*
 * Checks whether component stock is at or below
 * its minimum stock threshold.
 */
bool checkLowStock(const Component_t *component);

/*
 * Updates component quantity.
 * Positive quantity_change increases stock.
 * Negative quantity_change decreases stock.
 */
Status_t updateComponentStock(
    AppData_t *data,
    const char *component_id,
    const char *lab_id,
    int quantity_change
);

/*
 * Counts components registered in a particular lab.
 * Returns -1 for invalid input or application state.
 */
int countComponentsByLab(
    const AppData_t *data,
    const char *lab_id
);

#ifdef __cplusplus
}
#endif

#endif /* INVENTORY_H */
