
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* Maximum capacities of the application */

#define MAX_LABS         10
#define MAX_EQUIPMENT    200
#define MAX_MAINTENANCE  500
#define MAX_COMPONENTS   500
#define MAX_TRANSACTIONS 1000

/* Maximum lengths of string fields */

#define ID_LEN       16
#define NAME_LEN     50
#define BUILDING_LEN 40
#define CATEGORY_LEN 30
#define SPEC_LEN     30
#define DESC_LEN     100
#define DATE_LEN     11

/* Equipment availability status */

typedef enum
{
    EQUIPMENT_AVAILABLE,
    EQUIPMENT_FAULTY,
    EQUIPMENT_UNDER_MAINTENANCE,
    EQUIPMENT_RETIRED
} EquipmentStatus_t;

/* Maintenance record status */

typedef enum
{
    MAINTENANCE_OPEN,
    MAINTENANCE_IN_PROGRESS,
    MAINTENANCE_RESOLVED
} MaintenanceStatus_t;

/* Component transaction type */

typedef enum
{
    TRANSACTION_ISSUE,
    TRANSACTION_RETURN
} TransactionType_t;

/* Standard function return codes */

typedef enum
{
    STATUS_SUCCESS,
    STATUS_INVALID_INPUT,
    STATUS_DUPLICATE,
    STATUS_NOT_FOUND,
    STATUS_INSUFFICIENT_STOCK,
    STATUS_CAPACITY_FULL,
    STATUS_FILE_ERROR,
    STATUS_INVALID_STATE,
    STATUS_INVALID_DATE,
    STATUS_UNAVAILABLE
} Status_t;

/* Laboratory details */

typedef struct
{
    char lab_id[ID_LEN];
    char lab_name[NAME_LEN];
    char building[BUILDING_LEN];

} Lab_t;

/* Equipment details */

typedef struct
{
    char equipment_id[ID_LEN];
    char lab_id[ID_LEN];
    char name[NAME_LEN];
    char category[CATEGORY_LEN];
    EquipmentStatus_t status;

} Equipment_t;

/* Equipment maintenance record */

typedef struct
{
    char record_id[ID_LEN];
    char equipment_id[ID_LEN];
    char reported_date[DATE_LEN];
    char description[DESC_LEN];
    char action_taken[DESC_LEN];
    char completion_date[DATE_LEN];
    MaintenanceStatus_t status;

} MaintenanceRecord_t;

/* Electronic component inventory details */

typedef struct
{
    char component_id[ID_LEN];
    char lab_id[ID_LEN];
    char name[NAME_LEN];
    char category[CATEGORY_LEN];
    char specification[SPEC_LEN];
    int quantity;
    int minimum_stock;

} Component_t;

/* Component issue and return transaction */

typedef struct
{
    char transaction_id[ID_LEN];
    char component_id[ID_LEN];
    char lab_id[ID_LEN];
    char issued_to[NAME_LEN];
    int quantity;
    TransactionType_t type;
    char date[DATE_LEN];

} Transaction_t;

/* Central application data storage */

typedef struct
{
    Lab_t labs[MAX_LABS];
    int lab_count;

    Equipment_t equipment[MAX_EQUIPMENT];
    int equipment_count;

    MaintenanceRecord_t maintenance[MAX_MAINTENANCE];
    int maintenance_count;

    Component_t components[MAX_COMPONENTS];
    int component_count;

    Transaction_t transactions[MAX_TRANSACTIONS];
    int transaction_count;

} AppData_t;

#endif /* COMMON_H */
