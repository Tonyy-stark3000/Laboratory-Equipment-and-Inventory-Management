# USER MANUAL
## Electronic Laboratory Equipment Maintenance and Component Inventory Management System

**Application Type:** Command-Line Application (CLI)  
**Programming Language:** C  
**Data Storage:** Text Files  
**Intended Users:** Laboratory Assistants and Laboratory Staff

---

## 1. Introduction

The Electronic Laboratory Equipment Maintenance and Component Inventory Management System is a command-line application designed to simplify the management of electronics laboratories.

The application helps laboratory staff maintain equipment records, report equipment faults, track maintenance activities, manage electronic component stock, record component issue and return transactions, and generate useful reports.

The application supports multiple laboratories. Equipment and component records are associated with their respective laboratories.

### 1.1 Main Features

- Laboratory registration.
- Equipment registration and status tracking.
- Equipment fault reporting.
- Maintenance status updates.
- Component inventory management.
- Component stock updates.
- Component issue and return tracking.
- Low-stock reports.
- Equipment status reports.
- Maintenance history reports.
- Component transaction history reports.
- Automatic data persistence through text files.

### 1.2 Application Limitations

- The application uses a terminal-based interface.
- There is no login or role-based access control.
- Data is stored locally in text files.
- The application does not automatically purchase or reorder components.
- Equipment transfer history between laboratories is not maintained.
- There is no graphical dashboard.

---

## 2. Starting the Application

Open the project directory in the terminal and execute:

```bash
./build/lab_manager
```

The application first attempts to load previously saved records from the `data` directory.

If loading is successful, the application displays the number of registered laboratories, equipment records and components.

If any required data file is missing or inaccessible, the application displays an error.

### Important

The following five files must exist inside the `data` directory:

| File | Purpose |
|---|---|
| labs.txt | Stores laboratory records |
| equipment.txt | Stores equipment records |
| maintenance.txt | Stores maintenance records |
| components.txt | Stores component inventory |
| transactions.txt | Stores issue and return transactions |

These files may be empty, but they must exist.

---

## 3. Main Menu

After successfully loading the data, the application displays the following menu:

```text
============================================
 ELECTRONIC LAB MANAGEMENT SYSTEM
============================================
 1. Add Laboratory
 2. Add Equipment
 3. Report Equipment Fault
 4. Update Maintenance Status
 5. Add Component
 6. Update Component Stock
 7. Issue Component
 8. Return Component
 9. Generate Reports
10. Save Data
 0. Save and Exit
--------------------------------------------
```

Enter the corresponding menu number to perform an operation.

### Menu Overview

| Option | Operation |
|---|---|
| 1 | Register a new laboratory |
| 2 | Register equipment |
| 3 | Report an equipment fault |
| 4 | Update a maintenance record |
| 5 | Add a component to inventory |
| 6 | Increase or decrease component stock |
| 7 | Issue components |
| 8 | Record returned components |
| 9 | Generate reports |
| 10 | Save all application data |
| 0 | Save data and exit |

---

# 4. Detailed Operation Instructions

## Operation 1: Add Laboratory

**Purpose:** Register a new laboratory in the system.

Select option `1` from the main menu.

### Required Fields

| Field | Description | Maximum Length |
|---|---|---:|
| Lab ID | Unique identification code of the laboratory | 15 characters |
| Lab name | Full name of the laboratory | 49 characters |
| Building | Building in which the laboratory is located | 39 characters |

### Example Input

```text
Lab ID: LAB01
Lab name: Electronics Lab
Building: Building A
```

### Valid Input Rules

- All three fields are mandatory.
- Lab ID must be valid and unique.
- Lab name must not be empty.
- Building name must not be empty.
- Text fields must fit within their defined limits.
- The laboratory must not already exist.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Empty Lab ID | Mandatory field |
| Existing Lab ID | Duplicate record |
| Lab name longer than 49 characters | Exceeds field capacity |
| Building left empty | Mandatory field |
| More than the maximum number of laboratories | Capacity limit reached |

**Maximum laboratory capacity:** 10 laboratories.

### Expected Result

```text
Success!
```

The new laboratory is added to the application's in-memory records.

---

## Operation 2: Add Equipment

**Purpose:** Register a new physical instrument or piece of equipment in a laboratory.

Select option `2`.

### Required Fields

| Field | Description | Maximum Length |
|---|---|---:|
| Equipment ID | Unique identification code of the equipment | 15 characters |
| Lab ID | ID of the laboratory to which the equipment belongs | 15 characters |
| Equipment name | Name of the instrument | 49 characters |
| Category | Type or classification of the instrument | 29 characters |

### Example Input

```text
Equipment ID: EQ001
Lab ID: LAB01
Equipment name: Digital Multimeter
Category: Measurement
```

### Valid Input Rules

- All fields are mandatory.
- Equipment ID must be globally unique.
- The entered Lab ID must already exist.
- Equipment name and category must not be empty.
- A new equipment record is automatically assigned the status `AVAILABLE`.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Duplicate Equipment ID | Equipment IDs are globally unique |
| Non-existing Lab ID | Laboratory must be registered first |
| Empty equipment name | Mandatory field |
| Empty category | Mandatory field |
| More than 200 equipment records | Capacity limit reached |

### Important Equipment Management Rules

1. Each physical equipment unit must have its own unique Equipment ID.
2. Two different multimeters of the same model should have separate IDs.
3. An equipment ID cannot be registered again, even if another laboratory is selected.
4. A newly registered equipment item always starts with `AVAILABLE` status.

### Equipment Status Values

| Status | Meaning |
|---|---|
| AVAILABLE | Equipment is operational and usable |
| FAULTY | A fault has been reported |
| UNDER_MAINTENANCE | Equipment is currently being repaired |
| RETIRED | Equipment has been withdrawn from service |

---

## Operation 3: Report Equipment Fault

**Purpose:** Report a fault in an existing equipment record and initiate its maintenance process.

Select option `3`.

### Required Fields

| Field | Description | Maximum Length |
|---|---|---:|
| Maintenance record ID | Unique ID for the fault/maintenance record | 15 characters |
| Equipment ID | ID of the faulty equipment | 15 characters |
| Reported date | Date on which the fault was reported | 10 characters |
| Fault description | Description of the problem | 99 characters |

### Date Format

The date must follow:

```text
YYYY-MM-DD
```

Example:

```text
2026-12-20
```

The date must be a valid calendar date.

### Example Input

```text
Maintenance record ID: MNT001
Equipment ID: EQ001
Reported date: 2026-12-20
Fault description: Too much noise
```

### Valid Input Rules

- Maintenance record ID must be unique.
- Equipment ID must already exist.
- Equipment must currently have `AVAILABLE` status.
- Reported date must be valid.
- Fault description must not be empty.
- Only one unresolved maintenance record is allowed per equipment item.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Duplicate maintenance record ID | Record already exists |
| Non-existing Equipment ID | Equipment must be registered |
| Equipment with FAULTY status | An unresolved fault already exists |
| Equipment UNDER_MAINTENANCE | Cannot report another unresolved fault |
| Empty fault description | Mandatory field |
| `20-12-2026` | Incorrect date format |
| `2026-02-30` | Invalid calendar date |
| Fault description longer than 99 characters | Exceeds field capacity |

### What Happens After Reporting a Fault?

The application automatically:

1. Creates a new maintenance record.
2. Assigns the maintenance status `OPEN`.
3. Changes the equipment status from `AVAILABLE` to `FAULTY`.

### Maintenance Lifecycle

```text
AVAILABLE
    |
    | Fault reported
    v
FAULTY
    |
    | Maintenance started
    v
UNDER_MAINTENANCE
    |
    | Repair completed
    v
AVAILABLE
```

**Important:** The description `Too much noise` is valid. If the operation fails, verify the Equipment ID, date and current equipment status as well.

---

## Operation 4: Update Maintenance Status

**Purpose:** Update the progress of an existing maintenance record.

Select option `4`.

The application displays:

```text
1. Mark as In Progress
2. Mark as Resolved
```

### Required Fields

| Field | Description |
|---|---|
| Maintenance record ID | ID of the existing maintenance record |
| Choose status | 1 for In Progress, 2 for Resolved |
| Action taken / work performed | Description of maintenance work |
| Completion date | Required only when resolving the record |

### A. Mark as In Progress

Example:

```text
Maintenance record ID: MNT001
Choose status: 1
Action taken / work performed: Equipment inspection started
```

The maintenance status changes:

```text
OPEN → IN_PROGRESS
```

The equipment status changes:

```text
FAULTY → UNDER_MAINTENANCE
```

### B. Mark as Resolved

Example:

```text
Maintenance record ID: MNT001
Choose status: 2
Action taken / work performed: Internal connection repaired
Completion date: 2026-12-20
```

The maintenance status changes:

```text
IN_PROGRESS → RESOLVED
```

The equipment status changes:

```text
UNDER_MAINTENANCE → AVAILABLE
```

### Valid Input Rules

- Maintenance record ID must exist.
- Only the following status transitions are allowed:
  - OPEN to IN_PROGRESS
  - IN_PROGRESS to RESOLVED
- Action taken must not be empty.
- Completion date is mandatory when resolving a record.
- Completion date must be valid and must not be earlier than the reported date.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Non-existing maintenance ID | Record not found |
| Status choice other than 1 or 2 | Invalid menu choice |
| Resolving an OPEN record directly | Invalid status transition |
| Starting an already resolved record | Invalid status transition |
| Empty action description | Mandatory field |
| Missing completion date while resolving | Mandatory field |
| Completion date before reported date | Invalid date sequence |

**Important:** A resolved maintenance record cannot be reopened through the current application interface.

---

## Operation 5: Add Component

**Purpose:** Register a new electronic component in a particular laboratory's inventory.

Select option `5`.

### Required Fields

| Field | Description | Maximum Length |
|---|---|---:|
| Component ID | Identification code of the component | 15 characters |
| Lab ID | Laboratory storing the component | 15 characters |
| Component name | Name of the component | 49 characters |
| Category | Component classification | 29 characters |
| Specification | Technical specification | 29 characters |
| Initial quantity | Available stock | Integer |
| Minimum stock level | Minimum acceptable quantity | Integer |

### Example Input

```text
Component ID: RES001
Lab ID: LAB01
Component name: Resistor
Category: Passive
Specification: 1K Ohm
Initial quantity: 100
Minimum stock level: 20
```

### Valid Input Rules

- All fields are mandatory.
- Lab ID must already exist.
- Component ID and Lab ID together must be unique.
- Initial quantity must be zero or greater.
- Minimum stock level must be zero or greater.
- Both quantity fields must be valid integers.

### Important Component Identification Rule

A component is uniquely identified using:

```text
(Component ID, Lab ID)
```

This means the same Component ID can be used in different laboratories.

Example:

| Component ID | Lab ID | Valid? |
|---|---|---|
| RES001 | LAB01 | Yes |
| RES001 | LAB02 | Yes |
| RES001 | LAB01 | No - duplicate |

This allows each laboratory to maintain its own independent stock.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Non-existing Lab ID | Laboratory must be registered first |
| Duplicate Component ID in the same lab | Duplicate record |
| Negative initial quantity | Invalid quantity |
| Negative minimum stock | Invalid threshold |
| Non-numeric quantity | Invalid integer |
| More than 500 component records | Capacity limit reached |

---

## Operation 6: Update Component Stock

**Purpose:** Manually increase or decrease the available component quantity.

Select option `6`.

### Required Fields

| Field | Description |
|---|---|
| Component ID | ID of the component |
| Lab ID | Laboratory containing the component |
| Quantity change | Positive or negative integer |

### Quantity Change Rules

- Positive number: Adds stock.
- Negative number: Removes stock.
- Zero: Not allowed.

### Example A: Increase Stock

Suppose the current quantity is 100.

```text
Component ID: RES001
Lab ID: LAB01
Quantity change: 50
```

New quantity:

```text
100 + 50 = 150
```

### Example B: Decrease Stock

Suppose the current quantity is 100.

```text
Component ID: RES001
Lab ID: LAB01
Quantity change: -20
```

New quantity:

```text
100 - 20 = 80
```

### Valid Input Rules

- Component must exist in the specified laboratory.
- Quantity change must be a valid non-zero integer.
- New quantity must not become negative.
- New quantity must not exceed the maximum integer value supported by the system.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Non-existing Component ID | Component not found |
| Wrong Lab ID | Component not found in that lab |
| Quantity change = 0 | Zero changes are not allowed |
| Quantity change = -200 when stock is 100 | Insufficient stock |
| Text instead of an integer | Invalid input |

**Important:** This operation directly adjusts stock. For normal component distribution and return, use Operations 7 and 8 so that transaction history is maintained.

---

## Operation 7: Issue Component

**Purpose:** Record the issue of electronic components to a student, faculty member or other recipient.

Select option `7`.

### Required Fields

| Field | Description | Maximum Length |
|---|---|---:|
| Transaction ID | Unique transaction identification code | 15 characters |
| Component ID | Component being issued | 15 characters |
| Lab ID | Laboratory from which stock is issued | 15 characters |
| Issued to / Returned by | Name of the recipient | 49 characters |
| Quantity | Number of components issued | Positive integer |
| Date | Transaction date | 10 characters |

### Example Input

```text
Transaction ID: TXN001
Component ID: RES001
Lab ID: LAB01
Issued to / Returned by: Student A
Quantity: 10
Date: 2026-12-20
```

### Valid Input Rules

- Transaction ID must be unique.
- Component must exist in the specified laboratory.
- Recipient name must not be empty.
- Quantity must be greater than zero.
- Date must be a valid YYYY-MM-DD date.
- Available stock must be sufficient.

### Example

Current stock = 100

Issued quantity = 10

Remaining stock:

```text
100 - 10 = 90
```

The transaction is stored in the transaction history.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Duplicate transaction ID | Duplicate record |
| Non-existing component | Component not found |
| Wrong Lab ID | Component not found in that lab |
| Quantity = 0 | Quantity must be positive |
| Quantity = -5 | Negative issue quantity |
| Quantity = 150 when stock is 100 | Insufficient stock |
| Invalid date | Date validation failed |

---

## Operation 8: Return Component

**Purpose:** Record components returned by a person after they were previously issued.

Select option `8`.

### Required Fields

The fields are the same as Operation 7:

- Transaction ID
- Component ID
- Lab ID
- Issued to / Returned by
- Quantity
- Date

### Example Input

```text
Transaction ID: TXN002
Component ID: RES001
Lab ID: LAB01
Issued to / Returned by: Student A
Quantity: 5
Date: 2026-12-20
```

### Valid Input Rules

- Transaction ID must be unique.
- Component must exist in the specified laboratory.
- Recipient name must not be empty.
- Quantity must be greater than zero.
- Date must be valid.
- Return quantity must not exceed the total outstanding issued quantity for that component in that laboratory.

### Example

Suppose:

| Transaction | Quantity |
|---|---:|
| Issued | 20 |
| Returned | 5 |
| Outstanding | 15 |

A further return of 10 is valid.

A return of 20 is invalid because only 15 components remain outstanding.

### Important Return Rule

The application checks outstanding quantity using the total issue and return history for the selected component and laboratory.

It does not require the return to be matched to one particular issue transaction.

### Invalid Input Examples

| Input | Reason |
|---|---|
| Duplicate transaction ID | Duplicate record |
| Component not found | Invalid component |
| Quantity = 0 | Quantity must be positive |
| Return quantity greater than outstanding quantity | Invalid return |
| Invalid date | Date validation failed |

---

## Operation 9: Generate Reports

**Purpose:** Generate reports to help laboratory staff monitor equipment and component inventory.

Select option `9`.

The application displays:

```text
========== REPORTS ==========
1. Low Stock Report
2. Equipment Status Report
3. Maintenance History
4. Component Transaction History
0. Back to Main Menu
```

### Report 1: Low Stock Report

Displays components whose available quantity is less than or equal to their minimum stock level.

Condition:

```text
Current Quantity <= Minimum Stock Level
```

Example:

| Component | Quantity | Minimum Stock | Result |
|---|---:|---:|---|
| Resistor | 10 | 20 | Low Stock |
| Capacitor | 50 | 20 | Normal |
| Diode | 20 | 20 | Low Stock |

This report helps identify components that may need replenishment.

No additional information is required.

### Report 2: Equipment Status Report

Displays registered equipment and their current status.

Possible statuses:

- AVAILABLE
- FAULTY
- UNDER_MAINTENANCE
- RETIRED

The report also displays status-wise counts.

No additional information is required.

### Report 3: Maintenance History

Displays the maintenance records associated with a particular equipment item.

Required field:

```text
Equipment ID: EQ001
```

The report can display:

- Maintenance record ID
- Reported date
- Fault description
- Action taken
- Completion date
- Maintenance status

If the equipment does not exist, the application reports an error.

### Report 4: Component Transaction History

Displays issue and return transactions for a particular component in a particular laboratory.

Required fields:

```text
Component ID: RES001
Lab ID: LAB01
```

The report displays the relevant transaction history.

This helps laboratory staff track component distribution and returns.

### Invalid Report Inputs

- Invalid report menu choice.
- Empty Equipment ID.
- Non-existing Equipment ID.
- Empty Component ID.
- Non-existing component/laboratory combination.

---

## Operation 10: Save Data

**Purpose:** Save all application records to their respective text files.

Select option `10`.

The application saves:

- Laboratory records to labs.txt
- Equipment records to equipment.txt
- Maintenance records to maintenance.txt
- Component records to components.txt
- Transaction records to transactions.txt

Expected output:

```text
Success!
```

### Important

Saving updates all five files, not just the records modified during the last operation.

If the application is closed without saving, unsaved changes may be lost.

---

## Operation 0: Save and Exit

**Purpose:** Save all application records and terminate the program.

Select option `0`.

The application attempts to save all five data files.

If saving succeeds:

```text
All data saved successfully.
Thank you for using the application!
```

If saving fails, the application remains open so that the user can retry.

**Recommendation:** Always use option 0 to close the application safely.

---

# 5. General Input Validation Rules

The application follows common validation rules across its operations.

### 5.1 Mandatory Fields

Fields such as IDs, names, categories, dates and descriptions must not be left empty unless explicitly allowed by an operation.

### 5.2 Maximum Field Lengths

| Field Type | Maximum Characters |
|---|---:|
| IDs | 15 |
| Names | 49 |
| Building | 39 |
| Category | 29 |
| Specification | 29 |
| Description / Action Taken | 99 |
| Date | 10 |

The program also reserves one extra character in each C string for the terminating null character.

### 5.3 Special Characters

The storage system uses the pipe symbol (`|`) as a field separator.

Therefore, do not enter `|` inside text fields.

Newline characters must also not be included within a record.

### 5.4 Numeric Values

Quantity fields must contain valid integers.

- Component quantities cannot be negative.
- Minimum stock cannot be negative.
- Issue and return quantities must be positive.
- Stock adjustments must be non-zero.

### 5.5 Date Format

Always use:

```text
YYYY-MM-DD
```

Valid example:

```text
2026-12-20
```

Invalid examples:

```text
20-12-2026
2026/12/20
2026-02-30
```

---

# 6. Data Storage and Persistence

The application uses five separate text files to maintain permanent records.

All records are stored in a pipe-separated format.

For example, a laboratory record may look like:

```text
LAB01|Electronics Lab|Building A
```

An equipment record may look like:

```text
EQ001|LAB01|Digital Multimeter|Measurement|0
```

The final integer represents the equipment status.

### Storage Rules

1. The `data` directory must exist.
2. All five required files must exist.
3. Files may be empty.
4. Do not manually change the file format.
5. Do not insert extra separators or delete required fields.
6. Use the application to modify records wherever possible.

### Loading Behaviour

When the application starts, it loads all five files.

If any file is missing or contains malformed data, loading fails.

The application does not continue with partially loaded data.

---

# 7. Recommended Workflow for Laboratory Staff

For a new laboratory, follow this sequence:

1. Register the laboratory.
2. Register the equipment belonging to that laboratory.
3. Register electronic components and their initial stock.
4. Report faults whenever equipment becomes faulty.
5. Update maintenance records as repair work progresses.
6. Update stock whenever additional components are received or removed outside normal issue/return transactions.
7. Record component issues.
8. Record component returns.
9. Generate reports to monitor equipment and inventory.
10. Save data before exiting.

### Example Equipment Maintenance Workflow

```text
Register Equipment
       |
       v
Equipment Available
       |
       v
Fault Reported
       |
       v
Maintenance Open
       |
       v
Maintenance In Progress
       |
       v
Maintenance Resolved
       |
       v
Equipment Available
```

### Example Inventory Workflow

```text
Register Component
       |
       v
Initial Stock Added
       |
       v
Component Issued
       |
       v
Available Stock Decreases
       |
       v
Component Returned
       |
       v
Available Stock Increases
       |
       v
Transaction History Updated
```

---

# 8. Troubleshooting and Common Errors

| Error | Possible Cause | Recommended Action |
|---|---|---|
| Invalid input | Empty field, invalid number or incorrect field value | Verify the entered values |
| Duplicate record | ID already exists | Use a new unique ID |
| Record not found | Incorrect or unregistered ID | Verify the ID |
| Insufficient stock | Requested issue quantity exceeds available stock | Check inventory quantity |
| Invalid state | Maintenance transition is not permitted | Follow the maintenance lifecycle |
| Invalid date | Incorrect date format or impossible calendar date | Use YYYY-MM-DD |
| Capacity full | Maximum record limit reached | Check existing records |
| File error | Missing file or inaccessible directory | Verify the data directory and files |
| Invalid status transition | Requested maintenance status is not allowed | Follow OPEN → IN_PROGRESS → RESOLVED |

### Common Issue: Fault Description Is Rejected

A description such as:

```text
Too much noise
```

is valid as long as it is non-empty and within the allowed length.

If the application rejects the fault report, verify:

- The maintenance record ID is unique.
- The Equipment ID exists.
- The equipment currently has AVAILABLE status.
- The reported date follows YYYY-MM-DD.
- There is no unresolved maintenance record for that equipment.

### Common Issue: Equipment Is Not Appearing in equipment.txt

Registering equipment only changes the application's in-memory records initially.

To write the records to disk:

1. Select option 10 (Save Data), or
2. Select option 0 (Save and Exit).

Also verify that the equipment registration operation displayed `Success!` and that the entered Lab ID already exists.

---

# 9. Record Capacity

The application uses fixed-size arrays for in-memory storage.

| Record Type | Maximum Capacity |
|---|---:|
| Laboratories | 10 |
| Equipment | 200 |
| Maintenance Records | 500 |
| Components | 500 |
| Transactions | 1000 |

When a capacity limit is reached, the application rejects additional records.

---

# 10. Important Recommendations

- Always register a laboratory before adding its equipment or components.
- Use meaningful and unique IDs.
- Maintain accurate equipment fault descriptions.
- Enter correct maintenance dates.
- Record every component issue and return.
- Use stock adjustment only for manual stock corrections.
- Generate low-stock reports regularly.
- Save data before exiting.
- Avoid manually editing the text files.

---

## Conclusion

The Electronic Laboratory Equipment Maintenance and Component Inventory Management System provides a simple and structured way to manage electronics laboratory resources.

By combining equipment maintenance tracking, component inventory management, transaction recording and report generation, the application helps improve record accuracy, resource monitoring and laboratory administration.

**End of User Manual**