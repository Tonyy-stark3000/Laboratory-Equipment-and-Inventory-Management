# Detailed Software Design

## Electronic Laboratory Equipment Maintenance and Component Inventory Management System

**Project Type:** Academic Honors Mini Project  
**Implementation Language:** C (C11)  
**Testing Framework:** Google Test  
**Build System:** GNU Make  
**Storage Mechanism:** File-based persistence

---

# 1. Software Architecture

## 1.1 Architecture Overview

The application follows a modular architecture in which each module is responsible for a specific area of functionality.

The system is designed as a single-user, command-line application. The main application handles user interaction and coordinates the functional modules. All modules operate on a shared application data structure, while the storage module manages persistent records and the reports module generates summaries from stored data.

The architecture consists of the following logical layers:

1. **Presentation Layer:** Provides the command-line menu and handles user input and output.
2. **Functional Layer:** Contains laboratory, equipment, maintenance, inventory and transaction modules.
3. **Data Management Layer:** Defines shared structures, enumerations, arrays, record counts and validation rules.
4. **Storage Layer:** Loads and saves application records using text files.
5. **Reporting Layer:** Generates equipment, maintenance, inventory and transaction reports.

These are logical responsibilities rather than separate executables or independently deployed services.

## 1.2 Module Interaction

| Module | Main Responsibility | Dependencies |
|---|---|---|
| main | Application initialisation, input handling and menu control | All functional modules |
| common | Shared structures, enumerations and constants | Standard C libraries |
| lab | Laboratory registration and identification | common |
| equipment | Equipment registration and identification | lab, common |
| maintenance | Fault reporting and maintenance tracking | equipment, common |
| inventory | Component registration and stock management | lab, common |
| transaction | Component issue and return operations | inventory, common |
| storage | Loading and saving application records | common |
| reports | Generating application reports | inventory, common |

The main application coordinates the modules through their public function interfaces.

The functional modules do not directly perform file operations. Persistent data management is handled separately by the storage module.

The reports module reads application records and writes report output to a specified `FILE *` stream. It does not modify the original records.

## 1.3 Application Data Ownership

A shared structure named `AppData_t` is used to hold all application records in memory.

It contains fixed-size arrays for:

- Laboratories
- Equipment
- Maintenance records
- Component stock records
- Inventory transactions

Each array has a corresponding record count indicating the number of valid entries.

Functional modules receive a pointer to `AppData_t` whenever they need to access or modify application records.

This design avoids unnecessary global variables and allows individual module functions to be tested independently.

## 1.4 General Data Flow

The application follows this general sequence:

1. Initialise the application data structure.
2. Load previously saved records from the data files.
3. Display the main menu.
4. Receive and validate the user's selection.
5. Collect operation-specific input.
6. Call the appropriate module function.
7. Display the result of the operation.
8. Return to the main menu.
9. Save data when explicitly requested or when the user exits using Save and Exit.

---

# 2. Module Design

## 2.1 Common Definitions Module

**Header file:** `include/common.h`  
**Source file:** Not required.

### Purpose

Provides shared structures, enumerations, constants and status definitions used throughout the application.

### Responsibilities

- Define application-wide record structures.
- Define equipment and maintenance states.
- Define transaction types.
- Define operation status codes.
- Define maximum record capacities.
- Define maximum string field sizes.
- Define the central `AppData_t` structure.

### Dependencies

Standard C libraries:

- `stdio.h`
- `stdlib.h`
- `string.h`
- `stdbool.h`

### Public definitions

The common module does not implement independent business operations. It provides definitions used by other modules.

---

## 2.2 Laboratory Module

**Source file:** `src/lab.c`  
**Header file:** `include/lab.h`

### Purpose

Manages registration and identification of multiple electronics laboratories.

### Responsibilities

- Register new laboratories.
- Validate laboratory identifiers.
- Prevent duplicate laboratory IDs.
- Find laboratories using their identifiers.
- Enforce the maximum laboratory capacity.

### Public functions

| Function | Purpose | Return Type |
|---|---|---|
| `isLabIdValid()` | Validates a laboratory ID | bool |
| `findLabById()` | Searches for a laboratory | `Lab_t *` |
| `addLab()` | Registers a new laboratory | `Status_t` |

### Function prototypes

```c
bool isLabIdValid(const char *lab_id);

Lab_t *findLabById(AppData_t *data, const char *lab_id);

Status_t addLab(AppData_t *data, const Lab_t *lab);
```

### Dependencies

- `common.h`

### Validation rules

- Laboratory ID must not be empty.
- Laboratory ID must contain only permitted characters: letters, digits, hyphens and underscores.
- Laboratory name and building information must be valid.
- Duplicate laboratory IDs are rejected.
- Maximum laboratory capacity must not be exceeded.

### Possible errors

- Invalid input.
- Invalid laboratory ID.
- Duplicate laboratory ID.
- Maximum laboratory capacity reached.

---

## 2.3 Equipment Module

**Source file:** `src/equipment.c`  
**Header file:** `include/equipment.h`

### Purpose

Maintains equipment records and associates each physical equipment item with a registered laboratory.

### Responsibilities

- Register equipment.
- Associate equipment with an existing laboratory.
- Enforce globally unique equipment IDs.
- Find equipment using its unique identifier.
- Count equipment belonging to a particular laboratory.

### Public functions

| Function | Purpose | Return Type |
|---|---|---|
| `addEquipment()` | Registers new equipment | `Status_t` |
| `findEquipmentById()` | Searches equipment by ID | `Equipment_t *` |
| `countEquipmentByLab()` | Counts equipment in a laboratory | int |

### Function prototypes

```c
Status_t addEquipment(
    AppData_t *data,
    const Equipment_t *equipment
);

Equipment_t *findEquipmentById(
    AppData_t *data,
    const char *equipment_id
);

int countEquipmentByLab(
    const AppData_t *data,
    const char *lab_id
);
```

### Dependencies

- `common.h`
- `lab.h`

### Equipment identification

Equipment IDs are globally unique across all laboratories.

Each physical equipment item is represented by an individual record.

For example, two digital multimeters in the same laboratory must have separate equipment IDs.

The current implementation assigns each equipment record to one laboratory. Equipment transfer history between laboratories is not implemented.

### Equipment status

Equipment can have one of four statuses:

| Status | Meaning |
|---|---|
| `EQUIPMENT_AVAILABLE` | Equipment is ready for use |
| `EQUIPMENT_FAULTY` | A fault has been reported |
| `EQUIPMENT_UNDER_MAINTENANCE` | Repair work is in progress |
| `EQUIPMENT_RETIRED` | Equipment is permanently withdrawn from use |

New equipment is registered with `EQUIPMENT_AVAILABLE` status.

Equipment status changes associated with faults and repairs are handled by the maintenance module.

### Possible errors

- Invalid equipment details.
- Duplicate equipment ID.
- Referenced laboratory does not exist.
- Invalid initial equipment status.
- Maximum equipment capacity reached.

---

## 2.4 Maintenance Module

**Source file:** `src/maintenance.c`  
**Header file:** `include/maintenance.h`

### Purpose

Manages equipment fault reports and maintains the history of maintenance activities.

### Responsibilities

- Report equipment faults.
- Associate maintenance records with existing equipment.
- Update maintenance progress.
- Record maintenance actions.
- Record completion dates.
- Synchronise equipment status with maintenance status.
- Retrieve maintenance records by record ID.
- Count maintenance records associated with equipment.

### Public functions

| Function | Purpose | Return Type |
|---|---|---|
| `reportFault()` | Creates a fault report | `Status_t` |
| `findMaintenanceById()` | Searches a maintenance record | `MaintenanceRecord_t *` |
| `updateMaintenanceStatus()` | Updates maintenance progress | `Status_t` |
| `countMaintenanceByEquipment()` | Counts records for equipment | int |

### Function prototypes

```c
Status_t reportFault(
    AppData_t *data,
    const char *record_id,
    const char *equipment_id,
    const char *reported_date,
    const char *description
);

MaintenanceRecord_t *findMaintenanceById(
    AppData_t *data,
    const char *record_id
);

Status_t updateMaintenanceStatus(
    AppData_t *data,
    const char *record_id,
    MaintenanceStatus_t new_status,
    const char *action_taken,
    const char *completion_date
);

int countMaintenanceByEquipment(
    const AppData_t *data,
    const char *equipment_id
);
```

### Maintenance lifecycle

The maintenance process follows a predefined state transition sequence:

`OPEN → IN_PROGRESS → RESOLVED`

The lifecycle works as follows:

**1. Fault reporting**

- A maintenance record is created.
- Its initial status is `MAINTENANCE_OPEN`.
- The associated equipment status changes to `EQUIPMENT_FAULTY`.

**2. Maintenance begins**

- The maintenance status changes to `MAINTENANCE_IN_PROGRESS`.
- The equipment status changes to `EQUIPMENT_UNDER_MAINTENANCE`.

**3. Maintenance is completed**

- The maintenance status changes to `MAINTENANCE_RESOLVED`.
- The maintenance action and completion date are recorded.
- The equipment status changes back to `EQUIPMENT_AVAILABLE`.

### State synchronisation

| Maintenance Status | Equipment Status |
|---|---|
| `MAINTENANCE_OPEN` | `EQUIPMENT_FAULTY` |
| `MAINTENANCE_IN_PROGRESS` | `EQUIPMENT_UNDER_MAINTENANCE` |
| `MAINTENANCE_RESOLVED` | `EQUIPMENT_AVAILABLE` |

Only the following transitions are permitted:

- OPEN → IN_PROGRESS
- IN_PROGRESS → RESOLVED

Other transitions are rejected.

### Important design decisions

- Only one unresolved maintenance record is allowed per equipment item.
- Equipment must exist before a fault can be reported.
- Retired equipment cannot receive new fault reports.
- A valid maintenance action and completion date are required when resolving a record.
- Completion date must not be earlier than the reported date.
- Dates are validated as actual calendar dates in `YYYY-MM-DD` format, including leap-year handling.

### Possible errors

- Equipment does not exist.
- Equipment is retired or unavailable.
- An unresolved maintenance record already exists.
- Duplicate maintenance record ID.
- Invalid date.
- Invalid state transition.
- Missing maintenance action.
- Maximum maintenance capacity reached.

---

## 2.5 Inventory Module

**Source file:** `src/inventory.c`  
**Header file:** `include/inventory.h`

### Purpose

Maintains electronic component stock records independently for each laboratory.

### Responsibilities

- Register electronic components.
- Associate stock records with laboratories.
- Find components using component ID and laboratory ID.
- Update stock quantities.
- Validate minimum stock levels.
- Identify low-stock components.
- Count component records belonging to a laboratory.

### Public functions

| Function | Purpose | Return Type |
|---|---|---|
| `addComponent()` | Registers component stock | `Status_t` |
| `findComponent()` | Finds a component using its ID and lab ID | `Component_t *` |
| `checkLowStock()` | Checks minimum stock condition | bool |
| `updateComponentStock()` | Changes available stock | `Status_t` |
| `countComponentsByLab()` | Counts component records in a laboratory | int |

### Function prototypes

```c
Status_t addComponent(
    AppData_t *data,
    const Component_t *component
);

Component_t *findComponent(
    AppData_t *data,
    const char *component_id,
    const char *lab_id
);

bool checkLowStock(const Component_t *component);

Status_t updateComponentStock(
    AppData_t *data,
    const char *component_id,
    const char *lab_id,
    int quantity_change
);

int countComponentsByLab(
    const AppData_t *data,
    const char *lab_id
);
```

### Component identification

A component stock record is uniquely identified using the combination of:

- Component ID
- Laboratory ID

This allows the same component to have separate stock records in multiple laboratories.

For example:

| Lab ID | Component ID | Component | Quantity |
|---|---|---|---:|
| LAB-01 | CMP-001 | 1kΩ Resistor | 500 |
| LAB-02 | CMP-001 | 1kΩ Resistor | 200 |
| LAB-03 | CMP-001 | 1kΩ Resistor | 100 |

These records represent independent stock quantities.

The combination of `component_id` and `lab_id` must be unique.

### Stock management

The `updateComponentStock()` function accepts a signed quantity change.

- Positive value: Increases available stock.
- Negative value: Decreases available stock.
- Zero: Rejected by the application interface.

The operation prevents the stock quantity from becoming negative and checks for integer overflow.

### Low-stock detection

A component is considered low on stock when:

```text
quantity <= minimum_stock
```

For example:

| Quantity | Minimum Stock | Result |
|---:|---:|---|
| 150 | 100 | Normal |
| 100 | 100 | Low Stock |
| 45 | 100 | Low Stock |
| 0 | 100 | Low Stock |

### Possible errors

- Invalid component details.
- Duplicate component ID within the same laboratory.
- Referenced laboratory does not exist.
- Negative stock quantity.
- Negative minimum stock.
- Insufficient stock during reduction.
- Integer overflow.
- Maximum component capacity reached.

---

## 2.6 Transaction Module

**Source file:** `src/transaction.c`  
**Header file:** `include/transaction.h`

### Purpose

Records component issue and return activities while maintaining accurate stock quantities.

### Responsibilities

- Issue components to students or laboratory personnel.
- Record issue transactions.
- Validate available stock before issuing.
- Record component returns.
- Validate outstanding issued quantities.
- Update inventory after successful transactions.
- Maintain transaction history.
- Calculate outstanding issued quantities.
- Count transactions for a particular component and laboratory.

### Public functions

| Function | Purpose | Return Type |
|---|---|---|
| `issueComponent()` | Records component issue | `Status_t` |
| `returnComponent()` | Records component return | `Status_t` |
| `findTransactionById()` | Searches a transaction | `Transaction_t *` |
| `getOutstandingQuantity()` | Calculates outstanding issued quantity | int |
| `countTransactionsByComponent()` | Counts transactions for a component and lab | int |

### Function prototypes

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
```

### Issue operation

The issue operation follows these steps:

1. Identify the laboratory and component.
2. Verify that the component exists in the selected laboratory.
3. Validate the transaction ID and ensure it is unique.
4. Validate recipient information, quantity and date.
5. Check whether sufficient stock is available.
6. Check transaction capacity.
7. Reduce the available stock.
8. Create an ISSUE transaction record.
9. Return the appropriate status.

The issued quantity must be greater than zero and must not exceed the available stock.

### Return operation

The return operation follows these steps:

1. Identify the laboratory and component.
2. Verify that the component exists.
3. Validate the transaction ID and ensure it is unique.
4. Validate return quantity, recipient information and date.
5. Calculate the outstanding issued quantity.
6. Verify that the returned quantity does not exceed the outstanding quantity.
7. Check transaction capacity.
8. Increase the available stock.
9. Create a RETURN transaction record.
10. Return the appropriate status.

### Outstanding quantity calculation

The outstanding quantity is calculated using:

```text
Outstanding Quantity =
    Total Issued Quantity - Total Returned Quantity
```

The calculation considers transactions belonging to the same component and laboratory.

For example:

| Transaction | Type | Quantity |
|---|---|---:|
| TXN-001 | ISSUE | 50 |
| TXN-002 | ISSUE | 30 |
| TXN-003 | RETURN | 20 |

Outstanding quantity:

```text
50 + 30 - 20 = 60
```

Therefore, a maximum of 60 additional units can be returned.

### Important design decision

The current implementation validates returns against the total outstanding quantity for a component in a laboratory.

It does not match individual return transactions to individual issue transactions or enforce person-wise issue-to-return matching.

### Transaction consistency

Stock changes and transaction records must remain consistent.

If transaction insertion cannot be completed, the corresponding stock modification is rolled back so that an unsuccessful transaction does not leave an incorrect stock quantity.

### Possible errors

- Component does not exist.
- Invalid transaction ID.
- Duplicate transaction ID.
- Invalid quantity.
- Insufficient stock.
- Return quantity exceeds outstanding quantity.
- Invalid date.
- Maximum transaction capacity reached.

---

## 2.7 Storage Module

**Source file:** `src/storage.c`  
**Header file:** `include/storage.h`

### Purpose

Provides persistent storage for application records using separate pipe-delimited text files.

### Responsibilities

- Load application records during startup.
- Save application records when requested.
- Parse stored records.
- Validate field lengths and record formats.
- Validate numeric and enumerated values.
- Detect file access and data-format errors.
- Prevent invalid loaded data from replacing the existing application state.

### Public functions

| Function | Purpose | Return Type |
|---|---|---|
| `loadAllData()` | Loads all application records | `Status_t` |
| `saveAllData()` | Saves all application records | `Status_t` |

### Function prototypes

```c
Status_t loadAllData(
    AppData_t *data,
    const char *directory
);

Status_t saveAllData(
    const AppData_t *data,
    const char *directory
);
```

### Dependencies

- `common.h`

### Data files

The storage module manages five files:

| File | Stored Records |
|---|---|
| `labs.txt` | Laboratory records |
| `equipment.txt` | Equipment records |
| `maintenance.txt` | Maintenance records |
| `components.txt` | Component stock records |
| `transactions.txt` | Issue and return transactions |

### Loading strategy

The loading process follows this sequence:

1. Create a temporary `AppData_t` structure.
2. Initialise its record counts.
3. Load laboratory records.
4. Load equipment records.
5. Load maintenance records.
6. Load component records.
7. Load transaction records.
8. Validate record formats, field sizes, numeric values and enumerations.
9. Check record capacities.
10. If all files load successfully, copy the temporary application data into the target structure.

If loading fails, the target application data is not replaced with partially loaded records.

The loading operation expects the data directory and all five required files to exist. Empty files are accepted as empty record collections, but missing files result in a file error.

### Saving strategy

The saving process writes the current application records to their respective files.

Each collection is written using text-file rewriting.

The files are saved sequentially. Therefore, the current implementation does not provide an atomic transaction across all five files. If a later file operation fails, earlier files may already have been rewritten.

### Important storage decisions

- The application uses a relative data directory, normally `data/`.
- The storage module does not automatically create the data directory or missing files.
- The pipe character (`|`) is used as the field separator.
- Empty fields are preserved where permitted, such as maintenance action and completion date before resolution.
- Stored enum values are represented using their integer values.
- Invalid field contents and malformed records are rejected.

### Possible errors

- File-open failure.
- File read failure.
- File write failure.
- Invalid record format.
- Invalid field length.
- Invalid numeric value.
- Invalid enumeration value.
- Record capacity exceeded.

---

## 2.8 Reports Module

**Source file:** `src/reports.c`  
**Header file:** `include/reports.h`

### Purpose

Generates summaries and filtered reports using the records currently stored in application memory.

### Responsibilities

- Identify components requiring replenishment.
- Display equipment records and their status distribution.
- Display maintenance history for selected equipment.
- Display transaction history for selected components.
- Write report output to a specified file stream.

### Public functions

| Function | Purpose | Return Type |
|---|---|---|
| `generateLowStockReport()` | Generates a low-stock report | `Status_t` |
| `generateEquipmentStatusReport()` | Generates equipment status information | `Status_t` |
| `generateMaintenanceHistoryReport()` | Generates maintenance history for equipment | `Status_t` |
| `generateTransactionHistoryReport()` | Generates transaction history for a component and laboratory | `Status_t` |

### Function prototypes

```c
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
```

### Report descriptions

**1. Low Stock Report**

- Checks component quantities against minimum stock levels.
- Displays components whose quantities are at or below their thresholds.
- Uses the inventory module's low-stock checking logic.

**2. Equipment Status Report**

- Displays registered equipment information.
- Shows equipment availability status.
- Provides a summary of equipment status counts.

**3. Maintenance History Report**

- Accepts an equipment ID.
- Displays maintenance records associated with that equipment.
- Helps track previously reported faults and completed maintenance activities.

**4. Transaction History Report**

- Accepts a component ID and laboratory ID.
- Displays issue and return transactions associated with that component in that laboratory.

### Output handling

The reports module accepts a `FILE *` parameter.

This allows output to be directed to:

- `stdout` for normal terminal display.
- Other file streams, including temporary files used by automated tests.

The report functions do not change the underlying application records.

---

# 3. Data Design

## 3.1 Design Approach

The application uses C structures to represent laboratory resources, equipment, maintenance records, inventory and transactions.

All records are stored in fixed-capacity arrays inside `AppData_t`.

This approach provides straightforward memory management and predictable storage requirements for the current project scope.

### Maximum capacities

| Record Type | Maximum Capacity |
|---|---:|
| Laboratories | 10 |
| Equipment | 200 |
| Maintenance Records | 500 |
| Component Stock Records | 500 |
| Transactions | 1000 |

The application checks these limits before inserting records.

When a maximum capacity is reached, the operation returns an appropriate status instead of inserting beyond the array boundary.

## 3.2 Structure Definitions

### A. Lab_t

**Purpose:** Represents an individual laboratory.

```c
typedef struct {
    char lab_id[ID_LEN];
    char lab_name[NAME_LEN];
    char building[BUILDING_LEN];
} Lab_t;
```

| Member | C Type | Description |
|---|---|---|
| lab_id | char[] | Unique laboratory identifier |
| lab_name | char[] | Laboratory name |
| building | char[] | Building or block name |

### B. Equipment_t

**Purpose:** Represents an individual physical equipment item.

```c
typedef struct {
    char equipment_id[ID_LEN];
    char lab_id[ID_LEN];
    char name[NAME_LEN];
    char category[CATEGORY_LEN];
    EquipmentStatus_t status;
} Equipment_t;
```

| Member | C Type | Description |
|---|---|---|
| equipment_id | char[] | Globally unique equipment identifier |
| lab_id | char[] | Associated laboratory |
| name | char[] | Equipment name |
| category | char[] | Equipment category |
| status | EquipmentStatus_t | Current equipment status |

### C. MaintenanceRecord_t

**Purpose:** Represents an equipment fault and its maintenance history.

```c
typedef struct {
    char record_id[ID_LEN];
    char equipment_id[ID_LEN];
    char reported_date[DATE_LEN];
    char description[DESC_LEN];
    char action_taken[DESC_LEN];
    char completion_date[DATE_LEN];
    MaintenanceStatus_t status;
} MaintenanceRecord_t;
```

| Member | C Type | Description |
|---|---|---|
| record_id | char[] | Unique maintenance record ID |
| equipment_id | char[] | Associated equipment |
| reported_date | char[] | Date of fault reporting |
| description | char[] | Description of the fault |
| action_taken | char[] | Maintenance action performed |
| completion_date | char[] | Completion date, empty until resolved |
| status | MaintenanceStatus_t | Maintenance progress |

### D. Component_t

**Purpose:** Represents stock of a particular component in a particular laboratory.

```c
typedef struct {
    char component_id[ID_LEN];
    char lab_id[ID_LEN];
    char name[NAME_LEN];
    char category[CATEGORY_LEN];
    char specification[SPEC_LEN];
    int quantity;
    int minimum_stock;
} Component_t;
```

| Member | C Type | Description |
|---|---|---|
| component_id | char[] | Component identifier |
| lab_id | char[] | Laboratory maintaining the stock |
| name | char[] | Component name |
| category | char[] | Component category |
| specification | char[] | Electrical specification |
| quantity | int | Available stock quantity |
| minimum_stock | int | Minimum stock threshold |

### E. Transaction_t

**Purpose:** Represents a component issue or return operation.

```c
typedef struct {
    char transaction_id[ID_LEN];
    char component_id[ID_LEN];
    char lab_id[ID_LEN];
    char issued_to[NAME_LEN];
    int quantity;
    TransactionType_t type;
    char date[DATE_LEN];
} Transaction_t;
```

| Member | C Type | Description |
|---|---|---|
| transaction_id | char[] | Unique transaction identifier |
| component_id | char[] | Associated component |
| lab_id | char[] | Laboratory where transaction occurs |
| issued_to | char[] | Recipient or returning person |
| quantity | int | Transaction quantity |
| type | TransactionType_t | Issue or return |
| date | char[] | Transaction date |

### F. AppData_t

**Purpose:** Holds all application records in memory.

```c
typedef struct {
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
```

The structure acts as the central data container for the application.

Each module receives a pointer to this structure instead of maintaining separate global copies of application records.

## 3.3 Enumeration Definitions

### EquipmentStatus_t

```c
typedef enum {
    EQUIPMENT_AVAILABLE,
    EQUIPMENT_FAULTY,
    EQUIPMENT_UNDER_MAINTENANCE,
    EQUIPMENT_RETIRED
} EquipmentStatus_t;
```

| Constant | Meaning | Integer Value |
|---|---|---:|
| EQUIPMENT_AVAILABLE | Ready for use | 0 |
| EQUIPMENT_FAULTY | Fault reported | 1 |
| EQUIPMENT_UNDER_MAINTENANCE | Repair in progress | 2 |
| EQUIPMENT_RETIRED | Permanently withdrawn | 3 |

### MaintenanceStatus_t

```c
typedef enum {
    MAINTENANCE_OPEN,
    MAINTENANCE_IN_PROGRESS,
    MAINTENANCE_RESOLVED
} MaintenanceStatus_t;
```

| Constant | Meaning | Integer Value |
|---|---|---:|
| MAINTENANCE_OPEN | Fault reported | 0 |
| MAINTENANCE_IN_PROGRESS | Work started | 1 |
| MAINTENANCE_RESOLVED | Work completed | 2 |

### TransactionType_t

```c
typedef enum {
    TRANSACTION_ISSUE,
    TRANSACTION_RETURN
} TransactionType_t;
```

| Constant | Meaning | Integer Value |
|---|---|---:|
| TRANSACTION_ISSUE | Components issued | 0 |
| TRANSACTION_RETURN | Components returned | 1 |

### Status_t

```c
typedef enum {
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
```

| Constant | Meaning |
|---|---|
| STATUS_SUCCESS | Operation completed successfully |
| STATUS_INVALID_INPUT | Input value is invalid |
| STATUS_DUPLICATE | Record already exists |
| STATUS_NOT_FOUND | Requested record does not exist |
| STATUS_INSUFFICIENT_STOCK | Available or outstanding quantity is insufficient |
| STATUS_CAPACITY_FULL | Maximum record capacity reached |
| STATUS_FILE_ERROR | File operation failed |
| STATUS_INVALID_STATE | Requested state transition is not allowed |
| STATUS_INVALID_DATE | Date is invalid |
| STATUS_UNAVAILABLE | Requested resource or operation is unavailable |

## 3.4 Application Constants

The following constants are defined in `common.h`.

### Record capacities

| Constant | Value |
|---|---:|
| MAX_LABS | 10 |
| MAX_EQUIPMENT | 200 |
| MAX_MAINTENANCE | 500 |
| MAX_COMPONENTS | 500 |
| MAX_TRANSACTIONS | 1000 |

### Field sizes

| Constant | Value | Maximum Stored Characters |
|---|---:|---:|
| ID_LEN | 16 | 15 |
| NAME_LEN | 50 | 49 |
| BUILDING_LEN | 40 | 39 |
| CATEGORY_LEN | 30 | 29 |
| SPEC_LEN | 30 | 29 |
| DESC_LEN | 100 | 99 |
| DATE_LEN | 11 | 10 |

The field sizes include space for the terminating null character.

## 3.5 Data Relationships

The main relationships between application records are:

1. A laboratory can have multiple equipment records.
2. A laboratory can have multiple component stock records.
3. An equipment item can have multiple maintenance records over time.
4. A component in a laboratory can have multiple issue and return transactions.
5. A maintenance record belongs to one equipment item.
6. Each component stock record belongs to one laboratory.

### Logical relationships

```text
LABORATORY
    |
    |----< EQUIPMENT
    |          |
    |          |----< MAINTENANCE RECORDS
    |
    |----< COMPONENT STOCK
               |
               |----< TRANSACTIONS
```

The notation `----<` represents a one-to-many relationship.

### Unique identification rules

| Record | Uniqueness Rule |
|---|---|
| Laboratory | `lab_id` |
| Equipment | `equipment_id` globally |
| Maintenance | `record_id` |
| Component | `(component_id, lab_id)` |
| Transaction | `transaction_id` |

---

# 4. Function Design

This section describes the responsibilities and behaviour of the public module functions.

The exact function interfaces are declared in the corresponding header files.

## 4.1 Laboratory Functions

### addLab()

**Prototype:**

```c
Status_t addLab(AppData_t *data, const Lab_t *lab);
```

**Purpose:** Registers a new laboratory.

**Preconditions:**
- Application data pointer must be valid.
- Laboratory pointer must be valid.
- Required fields must be non-empty.
- Laboratory ID must be valid and unique.

**Postconditions:**
- A valid laboratory is inserted.
- Laboratory count increases by one.

**Possible errors:**
- STATUS_INVALID_INPUT
- STATUS_DUPLICATE
- STATUS_CAPACITY_FULL

### findLabById()

**Prototype:**

```c
Lab_t *findLabById(AppData_t *data, const char *lab_id);
```

**Purpose:** Finds a laboratory using its ID.

**Return behaviour:**
- Returns a pointer to the matching record.
- Returns `NULL` when no matching record exists or the input is invalid.

### isLabIdValid()

**Prototype:**

```c
bool isLabIdValid(const char *lab_id);
```

**Purpose:** Checks whether a laboratory ID contains only permitted characters and satisfies the identifier validation rules.

---

## 4.2 Equipment Functions

### addEquipment()

**Prototype:**

```c
Status_t addEquipment(AppData_t *data, const Equipment_t *equipment);
```

**Purpose:** Registers equipment under an existing laboratory.

**Preconditions:**
- Application data and equipment pointers must be valid.
- Equipment ID must be unique.
- Associated laboratory must exist.
- Required equipment fields must be valid.
- Initial status must be AVAILABLE.

**Postconditions:**
- Equipment is inserted into the equipment array.
- Equipment count increases by one.

**Possible errors:**
- Invalid input.
- Duplicate equipment ID.
- Laboratory not found.
- Capacity full.

### findEquipmentById()

**Prototype:**

```c
Equipment_t *findEquipmentById(
    AppData_t *data,
    const char *equipment_id
);
```

**Purpose:** Searches for equipment using its globally unique identifier.

**Return behaviour:**
- Returns the matching equipment pointer.
- Returns `NULL` if equipment does not exist or input is invalid.

### countEquipmentByLab()

**Prototype:**

```c
int countEquipmentByLab(
    const AppData_t *data,
    const char *lab_id
);
```

**Purpose:** Counts equipment records belonging to a selected laboratory.

**Return behaviour:**
- Returns the matching record count.
- Returns `-1` for invalid input or application state.

---

## 4.3 Maintenance Functions

### reportFault()

**Prototype:**

```c
Status_t reportFault(
    AppData_t *data,
    const char *record_id,
    const char *equipment_id,
    const char *reported_date,
    const char *description
);
```

**Purpose:** Creates a new maintenance record for existing equipment.

**Preconditions:**
- Equipment must exist.
- Equipment must be AVAILABLE.
- No unresolved maintenance record may already exist for that equipment.
- Maintenance record ID must be unique.
- Description must be valid.
- Reported date must be a valid calendar date.
- Maintenance capacity must be available.

**Postconditions:**
- A maintenance record is created with OPEN status.
- Equipment status changes to FAULTY.
- Maintenance count increases by one.

**Possible errors:**
- Equipment not found.
- Duplicate maintenance ID.
- Invalid date.
- Invalid equipment state.
- Existing unresolved maintenance.
- Invalid input.
- Capacity full.

### updateMaintenanceStatus()

**Prototype:**

```c
Status_t updateMaintenanceStatus(
    AppData_t *data,
    const char *record_id,
    MaintenanceStatus_t new_status,
    const char *action_taken,
    const char *completion_date
);
```

**Purpose:** Updates the progress of a maintenance record.

**Allowed transitions:**
- OPEN → IN_PROGRESS
- IN_PROGRESS → RESOLVED

**Postconditions:**
- Maintenance status is updated.
- Associated equipment status is synchronised.
- Maintenance action is recorded.
- Completion date is recorded when resolved.

**Additional validation:**
- Record ID must exist.
- Transition must be permitted.
- Action must be non-empty.
- When resolving, completion date must be valid and not earlier than the reported date.

### findMaintenanceById()

**Prototype:**

```c
MaintenanceRecord_t *findMaintenanceById(
    AppData_t *data,
    const char *record_id
);
```

**Purpose:** Searches maintenance records using their unique record IDs.

### countMaintenanceByEquipment()

**Prototype:**

```c
int countMaintenanceByEquipment(
    const AppData_t *data,
    const char *equipment_id
);
```

**Purpose:** Counts all maintenance records associated with an equipment item.

**Return behaviour:** Returns `-1` for invalid input or application state.

---

## 4.4 Inventory Functions

### addComponent()

**Prototype:**

```c
Status_t addComponent(
    AppData_t *data,
    const Component_t *component
);
```

**Purpose:** Registers component stock for a particular laboratory.

**Preconditions:**
- Component details must be valid.
- Referenced laboratory must exist.
- Component ID and laboratory ID must be valid.
- Quantity and minimum stock must be non-negative.
- Component ID and laboratory ID combination must be unique.

**Postconditions:**
- Component stock record is inserted.
- Component count increases by one.

### findComponent()

**Prototype:**

```c
Component_t *findComponent(
    AppData_t *data,
    const char *component_id,
    const char *lab_id
);
```

**Purpose:** Finds component stock using both component ID and laboratory ID.

This ensures that identical component IDs in different laboratories are treated as independent stock records.

### checkLowStock()

**Prototype:**

```c
bool checkLowStock(const Component_t *component);
```

**Purpose:** Determines whether component stock has reached or fallen below the minimum stock threshold.

**Decision rule:**

```text
If quantity <= minimum_stock:
    Return TRUE
Else:
    Return FALSE
```

### updateComponentStock()

**Prototype:**

```c
Status_t updateComponentStock(
    AppData_t *data,
    const char *component_id,
    const char *lab_id,
    int quantity_change
);
```

**Purpose:** Updates the available component stock.

**Behaviour:**
- Positive quantity change increases stock.
- Negative quantity change decreases stock.
- Resulting stock cannot be negative.
- Integer overflow is prevented.

### countComponentsByLab()

**Prototype:**

```c
int countComponentsByLab(
    const AppData_t *data,
    const char *lab_id
);
```

**Purpose:** Counts component stock records belonging to a laboratory.

**Return behaviour:** Returns `-1` for invalid input or application state.

---

## 4.5 Transaction Functions

### issueComponent()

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
- Available stock decreases.
- ISSUE transaction is recorded.
- Transaction count increases.

### returnComponent()

**Prototype:**

```c
Status_t returnComponent(
    AppData_t *data,
    const char *transaction_id,
    const char *component_id,
    const char *lab_id,
    const char *issued_to,
    int quantity,
    const char *date
);
```

**Purpose:** Records component returns and increases available stock.

**Preconditions:**
- Component must exist in the selected laboratory.
- Transaction ID must be unique.
- Quantity must be greater than zero.
- Return quantity must not exceed outstanding issued quantity.
- Date and recipient information must be valid.
- Transaction capacity must be available.

**Postconditions:**
- Available stock increases.
- RETURN transaction is recorded.
- Transaction count increases.

### findTransactionById()

**Prototype:**

```c
Transaction_t *findTransactionById(
    AppData_t *data,
    const char *transaction_id
);
```

**Purpose:** Searches transaction records using their unique IDs.

### getOutstandingQuantity()

**Prototype:**

```c
int getOutstandingQuantity(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id
);
```

**Purpose:** Calculates the total outstanding issued quantity for a component in a particular laboratory.

### countTransactionsByComponent()

**Prototype:**

```c
int countTransactionsByComponent(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id
);
```

**Purpose:** Counts transactions associated with a component and laboratory.

---

## 4.6 Storage Functions

### loadAllData()

**Prototype:**

```c
Status_t loadAllData(
    AppData_t *data,
    const char *directory
);
```

**Purpose:** Loads all application records from the five storage files.

**Preconditions:**
- Application data pointer must be valid.
- Data directory must exist.
- All five required files must exist and be accessible.

**Postconditions:**
- If loading succeeds, all records are copied into the application data structure.
- Record counts are updated.
- If loading fails, the target application data is not replaced by partially loaded data.

### saveAllData()

**Prototype:**

```c
Status_t saveAllData(
    const AppData_t *data,
    const char *directory
);
```

**Purpose:** Saves all application records into their corresponding files.

**Postconditions:**
- Application records are written to the five storage files.
- A suitable status is returned based on the result of the operation.

---

## 4.7 Report Functions

### generateLowStockReport()

```c
Status_t generateLowStockReport(
    const AppData_t *data,
    FILE *output
);
```

Displays component records whose stock has reached or fallen below the minimum level.

### generateEquipmentStatusReport()

```c
Status_t generateEquipmentStatusReport(
    const AppData_t *data,
    FILE *output
);
```

Displays equipment records and their status information, along with status summaries.

### generateMaintenanceHistoryReport()

```c
Status_t generateMaintenanceHistoryReport(
    const AppData_t *data,
    const char *equipment_id,
    FILE *output
);
```

Displays maintenance history associated with the selected equipment ID.

### generateTransactionHistoryReport()

```c
Status_t generateTransactionHistoryReport(
    const AppData_t *data,
    const char *component_id,
    const char *lab_id,
    FILE *output
);
```

Displays issue and return transactions for the specified component and laboratory.

---

# 5. Input Validation Design

All inputs received through the command-line interface and all records loaded from files must satisfy the relevant validation rules.

## 5.1 Common Validation Rules

| Input | Validation Rule |
|---|---|
| Laboratory ID | Non-empty, valid characters and within field size |
| Equipment ID | Non-empty and globally unique |
| Maintenance ID | Non-empty and unique |
| Component ID | Unique within the selected laboratory |
| Transaction ID | Non-empty and unique |
| Names | Non-empty and within field size |
| Quantity | Non-negative for stock; positive for transactions |
| Minimum stock | Non-negative integer |
| Date | Valid calendar date in YYYY-MM-DD format |
| Maintenance status | Must follow permitted lifecycle transitions |
| Equipment status | Must be a valid enumeration value |
| Description | Non-empty and within field size |
| Referenced laboratory | Must exist |
| Referenced equipment | Must exist |
| Referenced component | Must exist in the selected laboratory |

## 5.2 String Validation

String input is collected using `fgets()`.

The application checks:
- Whether input was successfully received.
- Whether the input exceeds the destination buffer.
- Whether required fields are empty.
- Whether the field satisfies its maximum length.
- Whether the text contains characters prohibited by the storage format.

The pipe character (`|`), carriage return and newline are not permitted inside stored text fields.

## 5.3 Numeric Validation

Numeric input is parsed using `strtol()`.

The application checks:
- Empty input.
- Invalid numeric characters.
- Conversion errors.
- Integer range limits.
- Positive or non-negative quantity requirements.

This prevents invalid numeric input from being used in calculations or stock updates.

## 5.4 Date Validation

Dates use the following format:

```text
YYYY-MM-DD
```

Validation includes:
- Correct length and separator positions.
- Valid month range.
- Valid day range for the selected month.
- Leap-year validation.
- Maintenance completion date not preceding the reported date.

Examples:

| Date | Result |
|---|---|
| 2026-12-20 | Valid |
| 2024-02-29 | Valid |
| 2025-02-29 | Invalid |
| 2026-13-10 | Invalid |
| 2026-04-31 | Invalid |

## 5.5 Reference Validation

Dependent records must reference existing parent records.

Examples:
- Equipment must reference an existing laboratory.
- Maintenance records must reference existing equipment.
- Component stock must reference an existing laboratory.
- Transactions must reference an existing component stock record.

## 5.6 Validation Strategy

The application follows these general steps:

1. Check pointers before accessing their contents.
2. Validate required fields.
3. Validate string lengths.
4. Validate numeric input.
5. Validate calendar dates.
6. Check referenced records.
7. Check duplicate identifiers.
8. Validate state transitions.
9. Check array capacity.
10. Modify records only after the relevant validation checks succeed.

---

# 6. File-Handling Design

## 6.1 File Summary

The application uses pipe-separated text files for persistent storage.

| File | Purpose |
|---|---|
| `data/labs.txt` | Laboratory records |
| `data/equipment.txt` | Equipment records |
| `data/maintenance.txt` | Maintenance records |
| `data/components.txt` | Component stock records |
| `data/transactions.txt` | Transaction history |

## 6.2 Record Formats

The pipe character `|` is used as the field separator.

### labs.txt

```text
lab_id|lab_name|building
```

Example:

```text
LAB-01|Basic Electronics Lab|Block A
LAB-02|Digital Electronics Lab|Block B
```

### equipment.txt

```text
equipment_id|lab_id|name|category|status
```

The equipment status is stored as its integer enumeration value.

Example:

```text
EQ-001|LAB-01|Digital Multimeter|Measuring Instrument|0
EQ-002|LAB-01|Oscilloscope|Measuring Instrument|0
```

### maintenance.txt

```text
record_id|equipment_id|reported_date|description|action_taken|completion_date|status
```

Example:

```text
MNT-001|EQ-001|2026-12-18|Display malfunction|||0
```

Empty action and completion fields are permitted while maintenance is unresolved.

Maintenance status is stored as its integer enumeration value.

### components.txt

```text
component_id|lab_id|name|category|specification|quantity|minimum_stock
```

Example:

```text
CMP-001|LAB-01|Resistor|Passive|1kOhm|500|100
CMP-001|LAB-02|Resistor|Passive|1kOhm|200|50
CMP-002|LAB-01|Capacitor|Passive|100uF|80|20
```

### transactions.txt

```text
transaction_id|component_id|lab_id|issued_to|quantity|type|date
```

Transaction type is stored as its integer enumeration value.

Example:

```text
TXN-001|CMP-001|LAB-01|Student-A|20|0|2026-12-18
TXN-002|CMP-001|LAB-01|Student-A|10|1|2026-12-19
```

The examples above illustrate the storage format. They are not required production records.

## 6.3 File Operations

| Operation | C Library Function | Purpose |
|---|---|---|
| Open | `fopen()` | Opens a file |
| Read | `fgets()` | Reads records |
| Write | `fprintf()` | Writes records |
| Close | `fclose()` | Closes the file |
| Parse | String functions | Separates and validates fields |
| Numeric conversion | `strtol()` | Converts stored numeric values |

Return values are checked to detect file-access and data-format errors.

## 6.4 File Loading Strategy

The loading order is:

1. Laboratories
2. Equipment
3. Maintenance records
4. Components
5. Transactions

The loading procedure:

1. Creates a temporary application data structure.
2. Opens the corresponding file.
3. Reads one record at a time.
4. Separates fields using the pipe delimiter.
5. Validates field counts and lengths.
6. Converts numeric values.
7. Validates enumerations and numeric ranges.
8. Checks record capacity.
9. Adds the record to the temporary structure.
10. Repeats for the remaining files.

Once all five files load successfully, the temporary structure replaces the target application data.

An empty file represents an empty collection.

A missing or malformed file causes the load operation to fail.

## 6.5 File Saving Strategy

The application saves data only when the user explicitly selects:

- Save Data
- Save and Exit

The storage module rewrites the corresponding files using the current in-memory records.

Each collection is saved sequentially.

The implementation does not use a multi-file atomic commit mechanism. Therefore, a failure during saving may leave some files updated while later files remain unchanged.

## 6.6 File Error Conditions

| Error | Detection | Behaviour |
|---|---|---|
| Missing file | `fopen()` fails | Return file error |
| Empty file | No records read | Treat as empty collection |
| Invalid record format | Parsing failure | Reject load |
| Invalid field | Field validation failure | Reject load |
| Invalid enumeration | Value outside defined range | Reject load |
| Capacity exceeded | Maximum record count reached | Return capacity error |
| File write failure | Write or close failure | Return file error |

---

# 7. Error-Handling Strategy

## 7.1 Status Representation

Functional modules use the `Status_t` enumeration to communicate the result of an operation.

The main application converts these status values into readable messages for the user.

## 7.2 Error Catalogue

| Error Condition | Status |
|---|---|
| Invalid input | STATUS_INVALID_INPUT |
| Duplicate record | STATUS_DUPLICATE |
| Record not found | STATUS_NOT_FOUND |
| Insufficient stock | STATUS_INSUFFICIENT_STOCK |
| Capacity exceeded | STATUS_CAPACITY_FULL |
| File operation failure | STATUS_FILE_ERROR |
| Invalid state transition | STATUS_INVALID_STATE |
| Invalid date | STATUS_INVALID_DATE |
| Operation unavailable | STATUS_UNAVAILABLE |

## 7.3 Recovery Strategy

- Invalid input does not normally terminate the application.
- Duplicate records are rejected.
- Missing records return an appropriate error.
- Array capacity is checked before insertion.
- Invalid maintenance transitions are rejected.
- Invalid stock transactions do not leave stock quantities modified.
- File errors are reported to the user.
- Failure to load essential application data prevents normal application operation.

---

# 8. Coding Standards

## 8.1 Naming Conventions

| Item | Convention | Example |
|---|---|---|
| Source files | Lowercase | `equipment.c` |
| Header files | Lowercase | `equipment.h` |
| Functions | camelCase | `addEquipment()` |
| Local variables | snake_case | `equipment_count` |
| Structures | PascalCase with `_t` | `Equipment_t` |
| Enumerations | PascalCase with `_t` | `EquipmentStatus_t` |
| Enum constants | Uppercase | `EQUIPMENT_AVAILABLE` |
| Macros | Uppercase | `MAX_EQUIPMENT` |

## 8.2 Compiler Configuration

The C application is compiled using C11.

The project uses the following warning flags:

```text
-Wall -Wextra -Wpedantic
```

Debug information is enabled during compilation using `-g`.

The C++ test suite uses C++17.

## 8.3 Header File Rules

- Every header file must use include guards.
- Public function prototypes are declared in header files.
- Function implementations remain in source files.
- Headers used by C++ test files provide C linkage where required through `extern "C"` guards.

## 8.4 Function Design Rules

1. Each function should have one clear responsibility.
2. Pointer arguments should be validated.
3. Inputs should be validated before processing.
4. Functions should return meaningful status values.
5. Unnecessary global state should be avoided.
6. Module functions should remain independently testable.

---

# 9. Application Workflow

## 9.1 Startup Workflow

```text
             START
               |
               v
      Initialise AppData_t
               |
               v
        Load Existing Data
               |
               v
       Loading Successful?
          /          \
        No            Yes
        |              |
        v              v
   Display Error   Display Main Menu
        |              |
        v              v
       Exit       Receive User Choice
                       |
                       v
                Validate Menu Choice
                       |
                       v
                Execute Selected Option
                       |
                       v
                 Display Result
                       |
                       v
                  More Work?
                   /     \
                 Yes      No
                  |        |
                  v        v
              Main Menu  Save and Exit
                            |
                            v
                           END
```

If the user selects Save Data, the application saves the records and returns to the main menu.

## 9.2 Main Menu Operations

The current application provides the following operations:

| Option | Operation |
|---:|---|
| 1 | Add Laboratory |
| 2 | Add Equipment |
| 3 | Report Equipment Fault |
| 4 | Update Maintenance Status |
| 5 | Add Component |
| 6 | Update Component Stock |
| 7 | Issue Component |
| 8 | Return Component |
| 9 | Generate Reports |
| 10 | Save Data |
| 0 | Save and Exit |

The Generate Reports option provides a submenu for the four supported reports.

Internal functions such as `findLabById()` and `findEquipmentById()` support module operations but are not separate menu options.

## 9.3 Equipment Fault Workflow

```text
        Select Report Fault
                |
                v
        Enter Maintenance ID
                |
                v
        Enter Equipment ID
                |
                v
        Validate Equipment
                |
                v
       Check Existing Faults
                |
                v
         Enter Fault Details
                |
                v
        Validate Report Date
                |
                v
       Create OPEN Maintenance
                |
                v
       Set Equipment as FAULTY
                |
                v
         Display Result
```

## 9.4 Maintenance Resolution Workflow

```text
       Select Maintenance Record
                  |
                  v
           Validate Record
                  |
                  v
          Select New Status
                  |
                  v
          Validate Transition
                  |
                  v
           Enter Action Taken
                  |
                  v
        Resolution Requested?
             /          \
           No            Yes
           |              |
           |       Enter Completion Date
           |              |
           |       Validate Completion Date
           |              |
           +-------+------+
                   |
                   v
          Update Maintenance Status
                   |
                   v
        Synchronise Equipment Status
                   |
                   v
             Display Result
```

## 9.5 Component Issue Workflow

```text
          Select Issue Component
                    |
                    v
             Enter Component ID
                    |
                    v
               Enter Lab ID
                    |
                    v
            Find Component Stock
                    |
                    v
            Validate Transaction
                    |
                    v
            Check Available Stock
                    |
                    v
             Sufficient Stock?
                /       \
              No         Yes
              |           |
              v           v
          Reject      Reduce Stock
                          |
                          v
                  Create Transaction
                          |
                          v
                    Display Result
```

## 9.6 Component Return Workflow

```text
          Select Return Component
                    |
                    v
             Find Component Stock
                    |
                    v
          Calculate Outstanding Quantity
                    |
                    v
            Validate Return Quantity
                    |
                    v
           Quantity Within Limit?
                 /       \
               No         Yes
               |           |
               v           v
            Reject      Increase Stock
                            |
                            v
                   Create Return Record
                            |
                            v
                      Display Result
```

---

# 10. Unit Testing Design

## 10.1 Testing Framework

The project uses Google Test to test the C modules.

The functional implementation is written in C, while the test files are written in C++.

The public C functions are exposed to C++ test files through C linkage declarations in the relevant headers.

Each test file focuses on a particular module.

## 10.2 Test File Organisation

| Test File | Module Tested |
|---|---|
| `test_lab.cpp` | Laboratory |
| `test_equipment.cpp` | Equipment |
| `test_maintenance.cpp` | Maintenance |
| `test_inventory.cpp` | Inventory |
| `test_transaction.cpp` | Transaction |
| `test_reports.cpp` | Reports |
| `test_storage.cpp` | Storage |

## 10.3 Testing Categories

The test suite covers different types of conditions.

### Positive testing

- Successful laboratory registration.
- Successful equipment registration.
- Successful maintenance reporting.
- Successful component registration.
- Successful issue and return operations.
- Successful report generation.
- Successful file saving and loading.

### Negative testing

- Invalid input.
- Duplicate identifiers.
- Missing records.
- Invalid maintenance transitions.
- Insufficient stock.
- Return quantity exceeding outstanding quantity.
- Invalid dates.
- File-access failures.

### Boundary testing

- Maximum field lengths.
- Maximum record capacities.
- Zero stock.
- Quantity equal to minimum stock.
- Quantity equal to available stock.
- Date boundaries and leap years.

## 10.4 Test Execution

All test files are compiled and linked into a combined Google Test executable.

The test suite is executed using:

```bash
make test
```

Tests use independent application data instances and temporary storage locations where required, so that test execution does not depend on the normal application data files.

The tests are designed to verify module behaviour independently of the interactive command-line interface.

---

# 11. Build System Design

## 11.1 GNU Make

The project uses a Makefile to automate compilation, testing and execution.

The Makefile separates the C application build from the C++ test build.

C source files are compiled into object files and linked into the application executable.

The C++ test files are compiled and linked with the core application object files and Google Test libraries.

## 11.2 Build Targets

| Target | Purpose |
|---|---|
| `all` | Builds the complete application |
| `run` | Builds if necessary and launches the interactive application |
| `test` | Builds and executes all Google Tests |
| `clean` | Removes generated build files |

## 11.3 Build Configuration

| Item | Value |
|---|---|
| C Compiler | GCC |
| C++ Compiler | G++ |
| C Standard | C11 |
| C++ Standard | C++17 |
| Warning Flags | `-Wall -Wextra -Wpedantic` |
| Include Directory | `include/` |
| Testing Framework | Google Test |
| Application Executable | `build/lab_manager` |
| Test Executable | `build/test_runner` |
| Object Files | `build/` |

## 11.4 Usage

Build the application:

```bash
make
```

Build explicitly:

```bash
make all
```

Run the application:

```bash
make run
```

Run all tests:

```bash
make test
```

Clean generated files:

```bash
make clean
```

## 11.5 Dependency Tracking

The C compiler generates `.d` dependency files using `-MMD -MP`.

These files record header dependencies for the compiled object files.

When a header file changes, GNU Make can identify which source files need recompilation.

The dependency files are generated inside `build/` and are removed by the clean target.

---

# 12. Repository Structure

The final repository is organised as follows:

```text
Laboratory-Equipment-and-Inventory-Management/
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
|   |-- test_transaction.cpp
|   |-- test_reports.cpp
|   `-- test_storage.cpp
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
|   |-- user_manual.md
|   `-- architecture.png
|
|-- build/
|
|-- .gitignore
|-- LICENSE
|-- Makefile
`-- README.md
```

The `build/` directory contains generated object files, dependency files and executables. These generated files are excluded from Git tracking.

---

# 13. Version Control and Repository Management

## 13.1 Version Control

Git is used for version control and GitHub is used for hosting the project repository.

The repository maintains separate source, header, test, data and documentation directories.

## 13.2 Commit Organisation

Development work is organised into commits representing completed changes.

Typical commit categories include:

| Prefix | Purpose |
|---|---|
| `feat:` | New functionality |
| `test:` | Test additions or changes |
| `docs:` | Documentation updates |
| `build:` | Build configuration |
| `fix:` | Bug fixes |
| `chore:` | Maintenance and repository organisation |

## 13.3 Generated Files

The `.gitignore` file excludes generated build artefacts such as:

- Object files.
- Dependency files.
- Executables.
- Temporary logs.
- Editor-specific files.

Application data files are maintained separately from generated build files.

---

# 14. Design Limitations and Future Enhancements

## 14.1 Current Limitations

The current implementation intentionally focuses on a simple, modular, single-user laboratory management application.

Known limitations include:

1. Fixed maximum record capacities.
2. Single-user operation.
3. No database integration.
4. No network-based synchronisation.
5. No authentication or role-based access.
6. No graphical user interface.
7. No barcode or RFID identification.
8. No automatic supplier or purchase management.
9. No real-time equipment monitoring.
10. No equipment transfer history.
11. No individual issue-to-return transaction matching.
12. Sequential file saving without atomic multi-file updates.

## 14.2 Future Enhancements

Possible future improvements include:

- Database integration for larger datasets.
- Graphical user interface.
- User authentication and role-based permissions.
- Equipment transfer history between laboratories.
- Supplier and purchase order management.
- Barcode or RFID-based equipment identification.
- Detailed issue-to-return tracking for individual recipients.
- Automated low-stock notifications.
- More advanced reporting and analytics.
- Atomic or transactional data persistence.

These are potential future enhancements and are not part of the current implementation.

---

# 15. Conclusion

The Electronic Laboratory Equipment Maintenance and Component Inventory Management System demonstrates the application of modular programming in C to a practical laboratory management problem.

The system combines laboratory registration, equipment tracking, maintenance lifecycle management, component inventory control, issue and return transaction recording, report generation and file-based data persistence.

The implementation uses structured data types, enumerations, fixed-capacity arrays, input validation, error handling and modular function interfaces.

Google Test is used to verify individual module behaviour, while GNU Make provides automated compilation, testing and execution.

The resulting application provides a simple and organised approach to managing laboratory equipment and electronic component inventory through a command-line interface.

---

**Developed as an Academic Honors Mini Project.**