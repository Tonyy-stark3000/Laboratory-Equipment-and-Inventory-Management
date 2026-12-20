
#ifndef STORAGE_H
#define STORAGE_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Saves all application data into separate text files.
 */
Status_t saveAllData(const AppData_t *data, const char *directory);

/*
 * Loads all application data from separate text files.
 */
Status_t loadAllData(AppData_t *data, const char *directory);

#ifdef __cplusplus
}
#endif

#endif
