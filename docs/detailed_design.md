# Detailed Software Design
## Electronic Laboratory Equipment Maintenance and Component Inventory Management System

---

# 1. Software Architecture

## 1.1 Architecture Overview

The application will follow a modular, layered architecture.

The main application will handle user interaction and coordinate the functional modules. Each functional module will perform a specific set of operations. The storage module will manage persistent records, while the reports module will process stored data and display summaries.

The architecture consists of:

1. **Presentation Layer:** Command-line menu and user interaction.
2. **Functional Layer:** Laboratory, equipment, maintenance, inventory and transaction operations.
3. **Data Management Layer:** Shared structures, arrays and validation logic.
4. **Storage Layer:** Reading and writing records to text files.
5. **Reporting Layer:** Generating summaries and filtered reports.

## 1.2 Module Interaction

| Module | Main Responsibility | Dependencies |
|---|---|---|
| main | Application initialisation and menu control | All functional modules |
| lab | Laboratory registration and search | common |
| equipment | Equipment registration and search | lab, common |
| maintenance | Fault reporting and repair tracking | equipment, common |
| inventory | Component registration and stock monitoring | lab, common |
| transaction | Component issue and return | inventory, common |
| storage | Loading and saving records | common |
| reports | Generating application reports | common |

The storage module will not implement business rules. It will only load and save application records.

The reports module will read records and calculate summaries without modifying the original records.

## 1.3 Application Data Ownership

A shared application data structure named `AppData_t` will contain all in-memory records.

The structure will hold arrays and record counts for:

- Laboratories
- Equipment
- Maintenance records
- Component stock records
- Inventory transactions

Functional modules will receive a pointer to `AppData_t` whenever they need to access or modify application records.

This approach avoids unnecessary global variables and makes functions independently testable.

---

# 2. Module Design

## 2.1 Common Definitions Module

**Header file:** `include/common.h`

**Source file:** Not required.

### Purpose

Provides shared structures, enumerations, constants and status definitions used across the application.

### Responsibilities

- Define record structures.
- Define equipment and maintenance states.
- Define transaction types.
- Define application-wide status codes.
- Define maximum record capacities and field sizes.
- Define the shared application data container.

### Dependencies

None.

### Possible errors

The module defines status codes used by other modules; it does not perform independent operations.

---

## 2.2 Laboratory Module

**Source file:** `src/lab.c`

**Header file:** `include/lab.h`

### Purpose

Manages registration and identification of multiple electronics laboratories.

### Responsibilities

- Register laboratories.
- Prevent duplicate laboratory identifiers.
- Search laboratories using their identifiers.
- Display registered laboratory information.
- Validate laboratory identifiers.

### Public functions

| Function | Purpose | Return |
|---|---|---|
| `addLab()` | Registers a new laboratory | Status_t |
| `findLabById()` | Searches for a laboratory | Pointer to Lab_t |
| `isLabIdValid()` | Validates a laboratory identifier | bool |

### Dependencies

- common.h

### Possible errors

- Invalid laboratory ID.
- Duplicate laboratory ID.
- Invalid input pointer.
- Maximum laboratory capacity reached.

---

## 2.3 Equipment Module

**Source file:** `src/equipment.c`

**Header file:** `include/equipment.h`

### Purpose

Maintains equipment records and their association with individual laboratories.

### Responsibilities

- Register equipment.
- Associate equipment with a valid laboratory.
- Search equipment by unique identifier.
- List equipment belonging to a particular laboratory.
- Maintain equipment availability status.
- Prevent duplicate equipment identifiers.

### Public functions

| Function | Purpose | Return |
|---|---|---|
| `addEquipment()` | Registers new equipment | Status_t |
| `findEquipmentById()` | Searches equipment by ID | Pointer to Equipment_t |
| `countEquipmentByLab()` | Counts equipment in a laboratory | int |

### Dependencies

- common.h
- lab.h

### Possible errors

- Invalid equipment identifier.
- Duplicate equipment identifier.
- Referenced laboratory does not exist.
- Invalid equipment status.
- Maximum equipment capacity reached.

---

## 2.4 Maintenance Module

**Source file:** `src/maintenance.c`

**Header file:** `include/maintenance.h`

### Purpose

Maintains equipment fault reports and maintenance history.

### Responsibilities

- Record equipment faults.
- Associate maintenance records with valid equipment.
- Update maintenance progress.
- Record maintenance actions.
- Record completion dates.
- Synchronise equipment status with maintenance progress.
- Retrieve maintenance records associated with an equipment identifier.

### Public functions

| Function | Purpose | Return |
|---|---|---|
| `reportFault()` | Creates a maintenance record | Status_t |
| `updateMaintenanceStatus()` | Updates maintenance progress | Status_t |
| `findMaintenanceById()` | Searches a maintenance record | Pointer to MaintenanceRecord_t |
| `countMaintenanceByEquipment()` | Counts maintenance records for equipment | int |

### Dependencies

- common.h
- equipment.h

### Maintenance lifecycle

The maintenance process will follow these transitions:

1. A fault is reported and a maintenance record is created with status OPEN.
2. The associated equipment is marked FAULTY.
3. When work begins, the maintenance status changes to IN_PROGRESS and the equipment becomes UNDER_MAINTENANCE.
4. When the repair is completed, the maintenance status changes to RESOLVED and the equipment becomes AVAILABLE.

Only one unresolved maintenance record will be allowed per equipment item in the initial implementation.

Equipment marked as RETIRED cannot receive new fault reports.

### Possible errors

- Equipment does not exist.
- Equipment is retired.
- An unresolved maintenance record already exists.
- Invalid maintenance status transition.
- Invalid date.
- Duplicate maintenance record identifier.

---

## 2.5 Inventory Module

**Source file:** `src/inventory.c`

**Header file:** `include/inventory.h`

### Purpose

Maintains electronic component records and laboratory-wise stock information.

### Responsibilities

- Register electronic components.
- Associate component stock records with laboratories.
- Search components by component ID and laboratory.
- Update stock quantities.
- Validate minimum stock levels.
- Identify components that require replenishment.
- Provide component information to the transaction module.

### Public functions

| Function | Purpose | Return |
|---|---|---|
| `addComponent()` | Registers component stock | Status_t |
| `findComponent()` | Searches by component ID and laboratory | Pointer to Component_t |
| `checkLowStock()` | Determines whether stock is at or below minimum level | bool |
| `updateComponentStock()` | Updates component quantity | Status_t |
| `countComponentsByLab()` | Counts component records in a laboratory | int |

### Dependencies

- common.h
- lab.h

### Possible errors

- Invalid component identifier.
- Duplicate component record for the same laboratory.
- Referenced laboratory does not exist.
- Negative quantity.
- Invalid minimum stock level.
- Maximum component capacity reached.

### Important design decision

A component stock record represents a particular component in a particular laboratory.

For example:

| Lab ID | Component ID | Component | Quantity |
|---|---|---|---:|
| LAB-01 | CMP-001 | 1kΩ Resistor | 500 |
| LAB-02 | CMP-001 | 1kΩ Resistor | 200 |
| LAB-03 | CMP-001 | 1kΩ Resistor | 100 |

The same component identifier can therefore exist in different laboratories.

However, the combination of `lab_id` and `component_id` must be unique.

This allows each laboratory to maintain independent stock quantities.

---

## 2.6 Transaction Module

**Source file:** `src/transaction.c`

**Header file:** `include/transaction.h`

### Purpose

Records component issue and return activities and maintains accurate stock quantities.

### Responsibilities

- Issue components to students or laboratory personnel.
- Record issue transactions.
- Validate available quantities before issuing components.
- Record returned quantities.
- Update stock after successful transactions.
- Prevent invalid quantities.
- Maintain transaction history.

### Public functions

| Function | Purpose | Return |
|---|---|---|
| `issueComponent()` | Issues available component stock | Status_t |
| `returnComponent()` | Records a component return | Status_t |
| `findTransactionById()` | Searches a transaction | Pointer to Transaction_t |

### Dependencies

- common.h
- inventory.h

### Issue operation

1. Identify the laboratory and component.
2. Verify that the component exists.
3. Validate the requested quantity.
4. Check whether sufficient stock is available.
5. Reduce the available quantity.
6. Create a transaction record.
7. Return the appropriate status.

### Return operation

1. Identify the laboratory and component.
2. Verify that the component exists.
3. Validate the returned quantity.
4. Verify that the return does not exceed the outstanding issued quantity for that laboratory and component.
5. Increase the available quantity.
6. Create a return transaction record.
7. Return the appropriate status.

For the initial implementation, returns will be checked against the total outstanding issued quantity for a component in a laboratory. Individual issue-to-return matching will not be implemented.

### Possible errors

- Component does not exist.
- Invalid transaction quantity.
- Insufficient available stock.
- Return quantity exceeds outstanding issued quantity.
- Maximum transaction capacity reached.
- Invalid transaction date.

---

## 2.7 Storage Module

**Source file:** `src/storage.c`

**Header file:** `include/storage.h`

### Purpose

Handles persistent storage of application records using text files.

### Responsibilities

- Load application records during initialisation.
- Save records after successful modifications.
- Create required data files when they do not exist.
- Validate records while loading.
- Detect file-access and data-format errors.
- Prevent invalid file content from silently entering application memory.

### Public functions

| Function | Purpose | Return |
|---|---|---|
| `loadAllData()` | Loads all application records | Status_t |
| `saveAllData()` | Saves all application records | Status_t |
| `initialiseDataFiles()` | Creates missing data files | Status_t |

### Dependencies

- common.h

### Possible errors

- File-open failure.
- File read failure.
- File write failure.
- Invalid record format.
- Invalid field values.
- Record capacity exceeded.

---

## 2.8 Reports Module

**Source file:** `src/reports.c`

**Header file:** `include/reports.h`

### Purpose

Generates useful summaries and filtered information from application records.

### Responsibilities

- Generate equipment summaries.
- Display equipment belonging to a selected laboratory.
- Generate maintenance summaries.
- Display unresolved maintenance records.
- Generate inventory summaries.
- Identify low-stock components.
- Display transaction history.

### Public functions

| Function | Purpose | Return |
|---|---|---|
| `generateEquipmentReport()` | Displays equipment summary | void |
| `generateMaintenanceReport()` | Displays maintenance summary | void |
| `generateInventoryReport()` | Displays inventory and low-stock information | void |
| `generateTransactionReport()` | Displays transaction history | void |

### Dependencies

- common.h

### Possible outputs

- Total number of registered laboratories.
- Total equipment across laboratories.
- Number of available and faulty instruments.
- Number of unresolved maintenance records.
- Component stock by laboratory.
- Low-stock component list.
- Component issue and return history.

---

# 3. Data Design

## 3.1 Design Approach

The application will use C structures to represent laboratory resources and transactions.

All records will be stored in fixed-capacity arrays inside `AppData_t`.

The application will use the following maximum capacities:

| Record Type | Maximum Capacity |
|---|---:|
| Laboratories | 10 |
| Equipment | 200 |
| Maintenance Records | 500 |
| Component Stock Records | 500 |
| Transactions | 1000 |

These capacities are design limits for the initial implementation. The application must detect when a capacity is reached and return an appropriate error instead of writing outside an array.

## 3.2 Structure Definitions

### A. Lab_t

**Purpose:** Represents an individual electronics laboratory.

```c
typedef struct
{
    char lab_id[16];
    char lab_name[50];
    char building[40];
} Lab_t;
```

| Member | C Type | Size | Description |
|---|---|---:|---|
| lab_id | char[] | 16 | Unique laboratory identifier |
| lab_name | char[] | 50 | Laboratory name |
| building | char[] | 40 | Building or block name |

Example:

`LAB-01 | Basic Electronics Lab | Block A`

### B. Equipment_t

**Purpose:** Represents a physical instrument registered in a laboratory.

```c
typedef struct
{
    char equipment_id[16];
    char lab_id[16];
    char name[50];
    char category[30];
    EquipmentStatus_t status;
} Equipment_t;
```

| Member | C Type | Size | Description |
|---|---|---:|---|
| equipment_id | char[] | 16 | Unique equipment identifier |
| lab_id | char[] | 16 | Associated laboratory |
| name | char[] | 50 | Equipment name |
| category | char[] | 30 | Equipment category |
| status | EquipmentStatus_t | Enum | Current equipment status |

Example:

`EQ-001 | LAB-01 | Digital Multimeter | Measuring Instrument | AVAILABLE`

### C. MaintenanceRecord_t

**Purpose:** Represents a fault report and its maintenance lifecycle.

```c
typedef struct
{
    char record_id[16];
    char equipment_id[16];
    char reported_date[11];
    char description[100];
    char action_taken[100];
    char completion_date[11];
    MaintenanceStatus_t status;
} MaintenanceRecord_t;
```

| Member | C Type | Size | Description |
|---|---|---:|---|
| record_id | char[] | 16 | Unique maintenance record identifier |
| equipment_id | char[] | 16 | Associated equipment |
| reported_date | char[] | 11 | Date when fault was reported |
| description | char[] | 100 | Fault description |
| action_taken | char[] | 100 | Maintenance action |
| completion_date | char[] | 11 | Completion date; empty until resolved |
| status | MaintenanceStatus_t | Enum | Maintenance progress |

### D. Component_t

**Purpose:** Represents the stock of a particular electronic component in a laboratory.

```c
typedef struct
{
    char component_id[16];
    char lab_id[16];
    char name[50];
    char category[30];
    char specification[30];
    int quantity;
    int minimum_stock;
} Component_t;
```

| Member | C Type | Size | Description |
|---|---|---:|---|
| component_id | char[] | 16 | Component identifier |
| lab_id | char[] | 16 | Laboratory maintaining the stock |
| name | char[] | 50 | Component name |
| category | char[] | 30 | Component category |
| specification | char[] | 30 | Electrical specification |
| quantity | int | 0 or greater | Available quantity |
| minimum_stock | int | 0 or greater | Minimum stock threshold |

### E. Transaction_t

**Purpose:** Records component issue and return operations.

```c
typedef struct
{
    char transaction_id[16];
    char component_id[16];
    char lab_id[16];
    char issued_to[50];
    int quantity;
    TransactionType_t type;
    char date[11];
} Transaction_t;
```

| Member | C Type | Size | Description |
|---|---|---:|---|
| transaction_id | char[] | 16 | Unique transaction identifier |
| component_id | char[] | 16 | Associated component |
| lab_id | char[] | 16 | Laboratory where transaction occurs |
| issued_to | char[] | 50 | Student or recipient |
| quantity | int | Greater than zero | Transaction quantity |
| type | TransactionType_t | Enum | Issue or return |
| date | char[] | 11 | Transaction date |

For return transactions, `issued_to` will identify the person returning the components.

### F. AppData_t

**Purpose:** Holds all application records in memory.

```c
typedef struct
{
    Lab_t labs[MAX_LABS];
    Equipment_t equipment[MAX_EQUIPMENT];
    MaintenanceRecord_t maintenance[MAX_MAINTENANCE];
    Component_t components[MAX_COMPONENTS];
    Transaction_t transactions[MAX_TRANSACTIONS];

    int lab_count;
    int equipment_count;
    int maintenance_count;
    int component_count;
    int transaction_count;
} AppData_t;
```

The application will initialise the record counts to zero and use them to determine the number of valid entries in each array.

---

## 3.3 Enumeration Definitions

### EquipmentStatus_t

```c
typedef enum
{
    EQUIPMENT_AVAILABLE,
    EQUIPMENT_FAULTY,
    EQUIPMENT_UNDER_MAINTENANCE,
    EQUIPMENT_RETIRED
} EquipmentStatus_t;
```

| Constant | Meaning |
|---|---|
| EQUIPMENT_AVAILABLE | Equipment is ready for use |
| EQUIPMENT_FAULTY | A fault has been reported |
| EQUIPMENT_UNDER_MAINTENANCE | Repair work is in progress |
| EQUIPMENT_RETIRED | Equipment is permanently withdrawn from use |

### MaintenanceStatus_t

```c
typedef enum
{
    MAINTENANCE_OPEN,
    MAINTENANCE_IN_PROGRESS,
    MAINTENANCE_RESOLVED
} MaintenanceStatus_t;
```

| Constant | Meaning |
|---|---|
| MAINTENANCE_OPEN | Fault has been reported |
| MAINTENANCE_IN_PROGRESS | Maintenance work has started |
| MAINTENANCE_RESOLVED | Maintenance work has been completed |

### TransactionType_t

```c
typedef enum
{
    TRANSACTION_ISSUE,
    TRANSACTION_RETURN
} TransactionType_t;
```

### Status_t

```c
typedef enum
{
    STATUS_SUCCESS = 0,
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
```

| Constant | Meaning |
|---|---|
| STATUS_SUCCESS | Operation completed successfully |
| STATUS_INVALID_INPUT | Input value is invalid |
| STATUS_DUPLICATE | Record already exists |
| STATUS_NOT_FOUND | Requested record does not exist |
| STATUS_INSUFFICIENT_STOCK | Available quantity is insufficient |
| STATUS_CAPACITY_FULL | Maximum record capacity reached |
| STATUS_FILE_ERROR | File operation failed |
| STATUS_INVALID_STATE | Requested state transition is not allowed |
| STATUS_INVALID_DATE | Date format or date value is invalid |
| STATUS_UNAVAILABLE | Requested operation cannot currently be performed |

---

## 3.4 Constants

The following named constants will be defined in `common.h`.

| Constant | Value | Purpose |
|---|---:|---|
| MAX_LABS | 10 | Maximum laboratories |
| MAX_EQUIPMENT | 200 | Maximum equipment records |
| MAX_MAINTENANCE | 500 | Maximum maintenance records |
| MAX_COMPONENTS | 500 | Maximum component stock records |
| MAX_TRANSACTIONS | 1000 | Maximum transaction records |
| ID_LENGTH | 16 | Maximum identifier field size |
| NAME_LENGTH | 50 | Maximum name field size |
| DATE_LENGTH | 11 | Date field size including null terminator |
| DESCRIPTION_LENGTH | 100 | Description field size |

All array and string sizes will be accessed through named constants rather than unexplained numeric values.

---

## 3.5 Data Dictionary

| Data Item | C Type | Valid Range / Size | Validation Rule |
|---|---|---|---|
| lab_id | char[] | 1–15 characters | Must be unique |
| lab_name | char[] | 1–49 characters | Must not be empty |
| equipment_id | char[] | 1–15 characters | Must be globally unique |
| equipment status | enum | Defined enum values | Must be a valid equipment state |
| record_id | char[] | 1–15 characters | Must be unique |
| component_id | char[] | 1–15 characters | Unique within its laboratory |
| quantity | int | 0 to INT_MAX | Must not be negative |
| minimum_stock | int | 0 to INT_MAX | Must not be negative |
| transaction quantity | int | Greater than zero | Must not exceed permitted quantity |
| date | char[] | YYYY-MM-DD | Must represent a valid calendar date |
| description | char[] | 1–99 characters | Must not be empty |
| action_taken | char[] | Up to 99 characters | Required when maintenance is resolved |

---

# 4. Function Design

## 4.1 Laboratory Functions

### Function: addLab()

**Module:** Laboratory

**Prototype:**

```c
Status_t addLab(AppData_t *data, const Lab_t *lab);
```

**Purpose:** Registers a new laboratory.

**Parameters:**

| Parameter | Type | Direction | Description |
|---|---|---|---|
| data | AppData_t* | Input-Output | Application data |
| lab | const Lab_t* | Input | Laboratory details |

**Return type:** Status_t

**Preconditions:**
- Both pointers must be valid.
- Laboratory ID and name must not be empty.

**Postconditions:**
- A valid new laboratory is inserted.
- The laboratory count increases by one.

**Errors handled:**
- Invalid input.
- Duplicate laboratory ID.
- Capacity full.

### Function: findLabById()

**Module:** Laboratory

**Prototype:**

```c
Lab_t *findLabById(AppData_t *data, const char *lab_id);
```

**Purpose:** Searches for a laboratory using its unique ID.

**Return behaviour:**
- Returns a pointer to the matching record.
- Returns NULL when no matching record exists.

---

## 4.2 Equipment Functions

### Function: addEquipment()

**Module:** Equipment

**Prototype:**

```c
Status_t addEquipment(AppData_t *data, const Equipment_t *equipment);
```

**Purpose:** Adds equipment to a registered laboratory.

**Preconditions:**
- Application data and equipment pointers must be valid.
- Equipment ID must be unique.
- Associated laboratory must exist.
- Initial status must be valid.

**Postconditions:**
- Equipment is inserted into the equipment array.
- Equipment count increases by one.

**Errors handled:**
- Invalid input.
- Duplicate equipment ID.
- Laboratory not found.
- Capacity full.

### Function: findEquipmentById()

**Module:** Equipment

**Prototype:**

```c
Equipment_t *findEquipmentById(AppData_t *data, const char *equipment_id);
```

**Purpose:** Searches equipment by unique identifier.

**Return behaviour:**
- Returns the matching equipment pointer.
- Returns NULL if equipment does not exist.

### Function: countEquipmentByLab()

**Module:** Equipment

**Prototype:**

```c
int countEquipmentByLab(const AppData_t *data, const char *lab_id);
```

**Purpose:** Counts registered equipment belonging to a laboratory.

**Return behaviour:**
- Returns the number of matching equipment records.
- Returns an error indicator for invalid input.

---

## 4.3 Maintenance Functions

### Function: reportFault()

**Module:** Maintenance

**Prototype:**

```c
Status_t reportFault(
    AppData_t *data,
    const MaintenanceRecord_t *record
);
```

**Purpose:** Creates a new fault report for existing equipment.

**Preconditions:**
- The equipment must exist.
- The equipment must not be retired.
- No unresolved maintenance record may already exist for that equipment.
- The fault description and reported date must be valid.
- The maintenance record ID must be unique.

**Postconditions:**
- A maintenance record is created with OPEN status.
- Equipment status changes to FAULTY.
- Maintenance record count increases by one.

**Errors handled:**
- Equipment not found.
- Duplicate maintenance ID.
- Invalid date.
- Existing unresolved maintenance.
- Invalid input.
- Capacity full.

### Function: updateMaintenanceStatus()

**Module:** Maintenance

**Prototype:**

```c
Status_t updateMaintenanceStatus(
    AppData_t *data,
    const char *record_id,
    MaintenanceStatus_t new_status,
    const char *action_taken,
    const char *date
);
```

**Purpose:** Updates the progress of a maintenance record.

**Allowed transitions:**

- OPEN → IN_PROGRESS
- IN_PROGRESS → RESOLVED

Other transitions will be rejected.

**Postconditions:**

- Maintenance status is updated.
- Equipment status is synchronised with maintenance status.
- Completion date is recorded when maintenance is resolved.
- Maintenance action is recorded.

**Equipment status synchronisation:**

| Maintenance Status | Equipment Status |
|---|---|
| OPEN | FAULTY |
| IN_PROGRESS | UNDER_MAINTENANCE |
| RESOLVED | AVAILABLE |

The initial version permits only one unresolved maintenance record per equipment item, so resolving a record can safely restore the equipment to AVAILABLE.

**Errors handled:**
- Maintenance record not found.
- Invalid state transition.
- Invalid date.
- Missing maintenance action during resolution.
- Invalid input.

### Function: findMaintenanceById()

**Module:** Maintenance

**Prototype:**

```c
MaintenanceRecord_t *findMaintenanceById(
    AppData_t *data,
    const char *record_id
);
```

**Purpose:** Finds a maintenance record using its unique identifier.

### Function: countMaintenanceByEquipment()

**Module:** Maintenance

**Prototype:**

```c
int countMaintenanceByEquipment(
    const AppData_t *data,
    const char *equipment_id
);
```

**Purpose:** Counts maintenance records associated with an equipment item.

---

## 4.4 Inventory Functions

### Function: addComponent()

**Module:** Inventory

**Prototype:**

```c
Status_t addComponent(AppData_t *data, const Component_t *component);
```

**Purpose:** Registers component stock for a particular laboratory.

**Preconditions:**
- Component ID and laboratory ID must be valid.
- Laboratory must exist.
- Quantity and minimum stock must be non-negative.
- The combination of component ID and laboratory ID must not already exist.

**Postconditions:**
- Component stock record is added.
- Component count increases by one.

**Errors handled:**
- Duplicate component stock record.
- Invalid laboratory.
- Negative quantity.
- Capacity full.

### Function: findComponent()

**Module:** Inventory

**Prototype:**

```c
Component_t *findComponent(
    AppData_t *data,
    const char *component_id,
    const char *lab_id
);
```

**Purpose:** Finds a component stock record using both component ID and laboratory ID.

**Reason:** The same component can be stored independently in multiple laboratories.

### Function: checkLowStock()

**Module:** Inventory

**Prototype:**

```c
bool checkLowStock(const Component_t *component);
```

**Purpose:** Determines whether the available component quantity has reached or fallen below the minimum stock threshold.

**Decision rule:**

```text
If quantity <= minimum_stock:
    Low stock = TRUE
Else:
    Low stock = FALSE
```

### Function: updateComponentStock()

**Module:** Inventory

**Prototype:**

```c
Status_t updateComponentStock(
    AppData_t *data,
    const char *component_id,
    const char *lab_id,
    int new_quantity
);
```

**Purpose:** Updates the available stock quantity after validating the input.

---

## 4.5 Transaction Functions

### Function: issueComponent()

**Module:** Transaction

**Prototype:**

```c
Status_t issueComponent(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *issued_to,
    int quantity,
    const char *date
);
```

**Purpose:** Issues components from a selected laboratory and records the transaction.

**Preconditions:**
- Component must exist in the selected laboratory.
- Transaction ID must be unique.
- Quantity must be greater than zero.
- Available stock must be sufficient.
- Recipient and date must be valid.
- Transaction capacity must be available.

**Postconditions:**
- Available stock decreases by the issued quantity.
- An ISSUE transaction is recorded.
- Transaction count increases by one.

**Errors handled:**
- Component not found.
- Insufficient stock.
- Invalid quantity.
- Duplicate transaction ID.
- Capacity full.
- Invalid date.

### Function: returnComponent()

**Module:** Transaction

**Prototype:**

```c
Status_t returnComponent(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *returned_by,
    int quantity,
    const char *date
);
```

**Purpose:** Records a component return and updates available stock.

**Preconditions:**
- Component must exist in the selected laboratory.
- Transaction ID must be unique.
- Return quantity must be greater than zero.
- Return quantity must not exceed outstanding issued quantity.
- Date and recipient information must be valid.

**Postconditions:**
- Available stock increases by the returned quantity.
- A RETURN transaction is recorded.
- Transaction count increases by one.

**Outstanding quantity calculation:**

```text
Outstanding Quantity =
    Total Issued Quantity - Total Returned Quantity
```

The calculation considers transactions for the same component and laboratory.

### Function: findTransactionById()

**Module:** Transaction

**Prototype:**

```c
Transaction_t *findTransactionById(
    AppData_t *data,
    const char *transaction_id
);
```

**Purpose:** Searches transaction history using a unique transaction ID.

---

## 4.6 Storage Functions

### Function: initialiseDataFiles()

**Module:** Storage

**Prototype:**

```c
Status_t initialiseDataFiles(const char *data_directory);
```

**Purpose:** Creates missing application data files without overwriting existing records.

### Function: loadAllData()

**Module:** Storage

**Prototype:**

```c
Status_t loadAllData(
    AppData_t *data,
    const char *data_directory
);
```

**Purpose:** Loads all stored records into application memory.

**Preconditions:**
- Application data pointer must be valid.
- Data directory must be accessible.

**Postconditions:**
- Valid records are loaded into the corresponding arrays.
- Record counts are updated.

**Errors handled:**
- File access failure.
- Invalid file format.
- Invalid record data.
- Capacity exceeded.

### Function: saveAllData()

**Module:** Storage

**Prototype:**

```c
Status_t saveAllData(
    const AppData_t *data,
    const char *data_directory
);
```

**Purpose:** Saves all application records to their respective text files.

**Postconditions:**
- Current application records are persisted.

**Errors handled:**
- File-open failure.
- Write failure.
- Invalid application data pointer.

---

## 4.7 Report Functions

### Function: generateEquipmentReport()

```c
void generateEquipmentReport(const AppData_t *data);
```

Displays equipment counts and status summaries, optionally filtered by laboratory.

### Function: generateMaintenanceReport()

```c
void generateMaintenanceReport(const AppData_t *data);
```

Displays maintenance history and unresolved maintenance records.

### Function: generateInventoryReport()

```c
void generateInventoryReport(const AppData_t *data);
```

Displays laboratory-wise stock and low-stock component records.

### Function: generateTransactionReport()

```c
void generateTransactionReport(const AppData_t *data);
```

Displays issue and return transaction history.

---

# 5. Input-Validation Plan

All inputs received from the user or loaded from files must be validated before being used.

| Input | Source | Validation Rule | Invalid Example | Expected Behaviour |
|---|---|---|---|---|
| Laboratory ID | User / File | Non-empty, within field limit, unique | Empty ID | Reject input |
| Equipment ID | User / File | Non-empty and globally unique | Duplicate ID | Reject insertion |
| Component ID | User / File | Non-empty and unique within lab | Duplicate lab-component pair | Reject insertion |
| Quantity | User / File | Non-negative for stock; positive for transactions | -5 | Reject input |
| Minimum stock | User / File | Non-negative integer | -10 | Reject input |
| Date | User / File | Valid YYYY-MM-DD calendar date | 2026-02-30 | Reject input |
| Status | User / File | Must match defined enum values | Unknown status | Reject input |
| Description | User | Non-empty and within maximum length | Empty description | Reject input |
| Menu choice | User | Must be within supported range | Unsupported choice | Display error and redisplay menu |
| Referenced laboratory | User / File | Must exist in laboratory records | LAB-99 | Reject operation |
| Referenced equipment | User / File | Must exist in equipment records | EQ-99 | Reject operation |
| Referenced component | User / File | Must exist in selected laboratory | CMP-99 | Reject operation |

## 5.1 Common Validation Strategy

1. Check pointers before accessing their contents.
2. Check that strings are not empty.
3. Ensure strings fit within their defined field sizes.
4. Validate numeric inputs before performing calculations.
5. Reject negative stock quantities.
6. Validate date components and calendar correctness.
7. Verify referenced IDs before creating dependent records.
8. Check duplicate identifiers before insertion.
9. Validate enumerated values before changing states.
10. Validate file records before adding them to application arrays.

The application will use safe input handling with `fgets()` rather than unsafe input functions.

Numeric values will be parsed and checked before being used.

---

# 6. File-Handling Design

## 6.1 File Summary

The application will use pipe-separated text files.

| File | Purpose | Format |
|---|---|---|
| data/labs.txt | Laboratory records | Text |
| data/equipment.txt | Equipment records | Text |
| data/maintenance.txt | Maintenance records | Text |
| data/components.txt | Component stock records | Text |
| data/transactions.txt | Transaction history | Text |

## 6.2 Record Formats

The pipe character `|` will be used as the field separator.

The separator will not be permitted inside user-entered fields in the initial implementation.

### labs.txt

```text
LAB-01|Basic Electronics Lab|Block A
LAB-02|Digital Electronics Lab|Block B
```

### equipment.txt

```text
EQ-001|LAB-01|Digital Multimeter|Measuring Instrument|AVAILABLE
EQ-002|LAB-01|Oscilloscope|Measuring Instrument|AVAILABLE
EQ-003|LAB-02|Function Generator|Signal Generator|FAULTY
```

### maintenance.txt

```text
MNT-001|EQ-003|2026-12-18|Output signal is unstable|Inspection pending||OPEN
```

### components.txt

```text
CMP-001|LAB-01|Resistor|Passive|1kOhm|500|100
CMP-001|LAB-02|Resistor|Passive|1kOhm|200|50
CMP-002|LAB-01|Capacitor|Passive|100uF|80|20
```

### transactions.txt

```text
TXN-001|CMP-001|LAB-01|Student-A|20|ISSUE|2026-12-18
TXN-002|CMP-001|LAB-01|Student-A|10|RETURN|2026-12-19
```

The above records are illustrative sample data. Actual dates and records will be populated according to the project demonstration dataset.

## 6.3 File Operations

| Operation | Module | C Library Function | Failure Handling |
|---|---|---|---|
| Open / Create | Storage | fopen() | Return file error |
| Read | Storage | fgets() | Detect read failure |
| Write | Storage | fprintf() | Detect write failure |
| Close | Storage | fclose() | Report close failure |
| Parse | Storage | String functions | Reject malformed records |

All file operations will check return values.

## 6.4 File Loading Strategy

1. Initialise application record counts to zero.
2. Open the required data file.
3. Read one line at a time.
4. Parse the line into the appropriate structure.
5. Validate the record.
6. Check record capacity.
7. Insert valid records into memory.
8. Close the file.
9. Repeat for the remaining data files.

Records that reference other records will be validated after their parent records have been loaded.

The loading order will be:

1. Laboratories.
2. Equipment.
3. Maintenance records.
4. Components.
5. Transactions.

## 6.5 File Saving Strategy

The application will save the updated record arrays to their respective files after successful modifications.

The initial implementation will use text-file rewriting for updated collections.

If a save operation fails, the application will display an error rather than silently reporting success.

The implementation will avoid hard-coded absolute paths and will use the relative `data/` directory.

## 6.6 File Error Conditions

| Error | Detection | Expected Behaviour |
|---|---|---|
| File does not exist | fopen() returns NULL | Create the missing file during initialisation |
| File cannot be opened | fopen() returns NULL | Display error |
| File is empty | No records read | Treat as an empty collection |
| Invalid record | Parsing or validation fails | Report invalid data |
| Record capacity exceeded | Count reaches maximum | Stop loading and report error |
| Write failure | fprintf() or fclose() failure | Report persistence failure |

---

# 7. Error-Handling Strategy

## 7.1 Status Representation

All functional modules will use `Status_t` to communicate success or failure.

The main application will translate returned status codes into readable messages.

## 7.2 Error Catalogue

| Error ID | Condition | Returned Status | User-Facing Behaviour |
|---|---|---|---|
| ERR-01 | Invalid input | STATUS_INVALID_INPUT | Display validation message |
| ERR-02 | Duplicate record | STATUS_DUPLICATE | Inform user that record exists |
| ERR-03 | Record not found | STATUS_NOT_FOUND | Display not-found message |
| ERR-04 | Insufficient stock | STATUS_INSUFFICIENT_STOCK | Display available quantity |
| ERR-05 | Capacity exceeded | STATUS_CAPACITY_FULL | Inform user that capacity is reached |
| ERR-06 | File operation failure | STATUS_FILE_ERROR | Display storage error |
| ERR-07 | Invalid state transition | STATUS_INVALID_STATE | Reject operation |
| ERR-08 | Invalid date | STATUS_INVALID_DATE | Request a valid date |
| ERR-09 | Operation unavailable | STATUS_UNAVAILABLE | Explain why operation cannot proceed |

## 7.3 Recovery Strategy

- Invalid user input will not terminate the application.
- Duplicate records will be rejected without modifying existing records.
- Failed transactions will not be committed to the record arrays.
- Missing records will return a not-found status.
- File errors will be reported to the user.
- Array bounds will be checked before inserting records.
- The application will exit safely if essential data cannot be loaded or saved.

For stock transactions, all validation checks must pass before stock quantities and transaction records are modified.

---

# 8. Coding Standards Plan

## 8.1 Naming Conventions

| Item | Convention | Example |
|---|---|---|
| Source files | lowercase | equipment.c |
| Header files | lowercase | equipment.h |
| Functions | camelCase | addEquipment() |
| Local variables | snake_case | equipment_count |
| Structures | PascalCase with _t | Equipment_t |
| Enumerations | PascalCase with _t | EquipmentStatus_t |
| Enum constants | UPPERCASE | EQUIPMENT_AVAILABLE |
| Macros / Constants | UPPERCASE | MAX_EQUIPMENT |
| Pointer variables | Meaningful names | Equipment_t *equipment |

## 8.2 Formatting Rules

- Indentation: Four spaces.
- Brace style: Consistent Allman-style braces.
- One statement per line.
- Spaces around operators.
- Meaningful variable and function names.
- Header guards in all header files.
- Maximum line length: Preferably 100 characters.
- Compiler warnings: `-Wall -Wextra -Wpedantic`.

## 8.3 Function Rules

1. Each function must have one clear responsibility.
2. Pointer arguments must be checked where applicable.
3. Functions must validate their inputs.
4. Functions must return meaningful status values.
5. Functions must avoid unnecessary side effects.
6. Functions should be independently testable.
7. Important function behaviour must be documented.

## 8.4 Header File Rules

- Every header must have an include guard.
- Headers must include only required dependencies.
- Public function prototypes must be declared in headers.
- Function implementations must remain in source files.
- Headers used by C++ test files must support C linkage.

The required C linkage pattern will be:

```c
#ifdef __cplusplus
extern "C" {
#endif

/* Public declarations */

#ifdef __cplusplus
}
#endif
```

---

# 9. Application Flow

## 9.1 Main Application Workflow

```text
START
  |
  v
Initialise AppData_t
  |
  v
Initialise / Verify Data Files
  |
  v
Load Existing Records
  |
  v
Display Main Menu
  |
  v
Receive User Choice
  |
  v
Validate Choice
  |
  +---- Invalid ----> Display Error
  |                       |
  |                       v
  |                  Display Menu
  |
  +---- Valid -----> Call Selected Module
                          |
                          v
                    Perform Operation
                          |
                          v
                    Check Result
                          |
                          v
                 Save Updated Records
                          |
                          v
                    Display Result
                          |
                          v
                   Return to Menu
                          |
                   Exit Selected?
                    /       \
                  No         Yes
                  |           |
                  v           v
              Main Menu     Cleanup
                              |
                              v
                             END
```

## 9.2 Component Issue Workflow

```text
START
  |
  v
Select Laboratory
  |
  v
Enter Component ID
  |
  v
Find Component
  |
  +---- Not Found ----> Display Error
  |
  v
Enter Requested Quantity
  |
  v
Validate Quantity
  |
  +---- Invalid -----> Display Error
  |
  v
Check Available Stock
  |
  +---- Insufficient -> Reject Issue
  |
  v
Create Transaction Record
  |
  v
Reduce Available Stock
  |
  v
Save Updated Records
  |
  v
Display Success
  |
  v
END
```

---

# 10. Unit-Test Plan

## 10.1 Functions Selected for Testing

| Function | Module | Reason |
|---|---|---|
| addLab() | Laboratory | Validate unique laboratory registration |
| addEquipment() | Equipment | Validate equipment registration and lab association |
| reportFault() | Maintenance | Validate fault creation and equipment status |
| updateMaintenanceStatus() | Maintenance | Validate maintenance lifecycle |
| addComponent() | Inventory | Validate laboratory-wise stock registration |
| checkLowStock() | Inventory | Validate stock threshold logic |
| issueComponent() | Transaction | Validate stock reduction and issue restrictions |
| returnComponent() | Transaction | Validate stock restoration and return restrictions |

## 10.2 Planned Test Cases

| Test ID | Function | Category | Input / Condition | Expected Result |
|---|---|---|---|---|
| UT-01 | addLab() | Positive | Register valid new lab | STATUS_SUCCESS |
| UT-02 | addLab() | Negative | Register duplicate lab ID | STATUS_DUPLICATE |
| UT-03 | addEquipment() | Positive | Add equipment to existing lab | STATUS_SUCCESS |
| UT-04 | addEquipment() | Negative | Add equipment to nonexistent lab | STATUS_NOT_FOUND |
| UT-05 | reportFault() | Positive | Report fault for available equipment | STATUS_SUCCESS; equipment becomes FAULTY |
| UT-06 | reportFault() | Negative | Report another unresolved fault for same equipment | Rejected |
| UT-07 | updateMaintenanceStatus() | Positive | Change OPEN to IN_PROGRESS | STATUS_SUCCESS |
| UT-08 | updateMaintenanceStatus() | Negative | Change OPEN directly to RESOLVED | STATUS_INVALID_STATE |
| UT-09 | addComponent() | Positive | Register valid component stock | STATUS_SUCCESS |
| UT-10 | checkLowStock() | Boundary | Quantity equals minimum stock | TRUE |
| UT-11 | issueComponent() | Positive | Issue less than available stock | STATUS_SUCCESS; stock decreases |
| UT-12 | issueComponent() | Negative | Issue more than available stock | STATUS_INSUFFICIENT_STOCK |
| UT-13 | returnComponent() | Positive | Return quantity within outstanding amount | STATUS_SUCCESS; stock increases |
| UT-14 | returnComponent() | Negative | Return more than outstanding amount | Rejected |

The final test implementation will use Google Test and will include positive, negative and boundary cases.

## 10.3 Test Data and Setup

Tests will use independent `AppData_t` instances.

Each test will initialise its own records and clean up any temporary files it creates.

Tests will not depend on execution order or on the production sample data.

The primary test command will be:

```bash
make test
```

---

# 11. Makefile Design

## 11.1 Required Targets

| Target | Purpose |
|---|---|
| all | Compile and link the C application |
| run | Build and execute the application |
| test | Build and execute Google Test cases |
| clean | Remove generated build files and executables |

## 11.2 Build Configuration

| Item | Planned Value |
|---|---|
| C Compiler | gcc |
| C++ Compiler | g++ |
| C Standard | C11 |
| C Compiler Flags | -Wall -Wextra -Wpedantic |
| C++ Compiler Flags | -Wall -Wextra -Wpedantic |
| Include Directory | include/ |
| Unit Testing Framework | Google Test |
| Application Executable | build/lab_manager |
| Test Executable | build/test_runner |
| Object Files | build/ |

The Makefile will compile C source files separately, link the application, build the C++ test executable and provide the required targets.

---

# 12. Repository Structure

The planned final repository structure is:

```text
Mini_Project/
|
|-- include/
|   |-- common.h
|   |-- lab.h
|   |-- equipment.h
|   |-- maintenance.h
|   |-- inventory.h
|   |-- transaction.h
|   |-- storage.h
|   `-- reports.h
|
|-- src/
|   |-- main.c
|   |-- lab.c
|   |-- equipment.c
|   |-- maintenance.c
|   |-- inventory.c
|   |-- transaction.c
|   |-- storage.c
|   `-- reports.c
|
|-- tests/
|   |-- test_lab.cpp
|   |-- test_equipment.cpp
|   |-- test_maintenance.cpp
|   |-- test_inventory.cpp
|   `-- test_transaction.cpp
|
|-- data/
|   |-- labs.txt
|   |-- equipment.txt
|   |-- maintenance.txt
|   |-- components.txt
|   `-- transactions.txt
|
|-- docs/
|   |-- project_proposal.md
|   |-- detailed_design.md
|   `-- architecture.png
|
|-- build/
|
|-- .gitignore
|-- LICENSE
|-- Makefile
`-- README.md
```

The build directory will contain generated object files and executables and will be excluded from Git tracking.

---

# 13. Git and GitHub Plan

## 13.1 Repository Information

| Field | Value |
|---|---|
| Repository Name | Laboratory-Equipment-and-Inventory-Management |
| Repository Visibility | [Public / As instructed] |
| Main Branch | main |
| GitHub Link | https://github.com/Tonyy-stark3000/Laboratory-Equipment-and-Inventory-Management |

## 13.2 Planned Commit Milestones

| Milestone | Example Commit Message |
|---|---|
| Initial project structure | `chore: initialise project structure` |
| Proposal and design | `docs: add project proposal and detailed design` |
| Common data definitions | `feat: define shared application data structures` |
| Laboratory and equipment modules | `feat: implement laboratory and equipment management` |
| Maintenance module | `feat: implement equipment fault and maintenance tracking` |
| Inventory module | `feat: implement laboratory component inventory` |
| Transaction module | `feat: add component issue and return operations` |
| File handling | `feat: implement persistent file storage` |
| Reports | `feat: add laboratory and inventory reports` |
| Unit testing | `test: add Google Test coverage` |
| Build automation | `build: configure Makefile targets` |
| Documentation | `docs: complete project documentation` |

Commits will represent actual completed work.

## 13.3 Planned .gitignore Entries

```gitignore
build/
*.o
*.out
*.exe
*.log
core
```

---

# 14. Design Limitations and Future Considerations

The initial design intentionally uses a simple file-based architecture.

Known limitations include:

1. Fixed maximum record capacities.
2. Single-user operation.
3. No database or network synchronisation.
4. No authentication or access permissions.
5. No automatic purchase or supplier management.
6. No individual issue-to-return matching beyond outstanding quantities for a component in a laboratory.

Future versions may introduce database storage, a graphical interface, user authentication and more detailed transaction tracking.

---

**End of Detailed Software Design**