
#ifndef LAB_H
#define LAB_H

#include "common.h"

/*
 * Checks whether a Lab ID is valid.
 * Allowed characters: letters, digits, hyphens and underscores.
 */
bool isLabIdValid(const char *lab_id);

/*
 * Searches for a lab using its ID.
 * Returns a pointer to the lab if found, otherwise NULL.
 */
Lab_t *findLabById(AppData_t *data, const char *lab_id);

/*
 * Adds a new lab to the application.
 * Returns an appropriate Status_t value.
 */
Status_t addLab(AppData_t *data, const Lab_t *lab);

#ifdef __cplusplus
extern "C" {
#endif

bool isLabIdValid(const char *lab_id);

Lab_t *findLabById(AppData_t *data, const char *lab_id);

Status_t addLab(AppData_t *data, const Lab_t *lab);

#ifdef __cplusplus
}
#endif

#endif /* LAB_H */
