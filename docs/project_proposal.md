# Electronic Laboratory Equipment Maintenance and Component Inventory Management System

## 1. Project Information

### 1.1 Project Title

**Electronic Laboratory Equipment Maintenance and Component Inventory Management System**

### 1.2 Engineering Domain

Laboratory Management, Equipment Maintenance and Inventory Management.

### 1.3 Student Information

| Field | Details |
|---|---|
| Student Name | Sujay Sanjay Patil |
| Roll Number | 38 |
| Division / Batch | SY ENTC Div B |
| Repository Name | Laboratory-Equipment-and-Inventory-Management |
| GitHub Repository Link | https://github.com/Tonyy-stark3000/Laboratory-Equipment-and-Inventory-Management |

### 1.4 Individual Project Declaration

I confirm that this project is my individual work. I understand the design, source code, unit tests, Makefile and documentation included in this repository, and I am prepared to explain or modify any part during evaluation.

---

## 2. Engineering Scenario

### 2.1 Scenario Description

Educational institutions and engineering colleges operate multiple electronics laboratories to conduct practical sessions, experiments and project activities.

These laboratories contain various electronic instruments, such as digital multimeters, oscilloscopes, function generators and regulated power supplies. They also maintain electronic components such as resistors, capacitors, LEDs, transistors, diodes and integrated circuits.

Managing these resources across multiple laboratories can become difficult when equipment details, maintenance activities and component stock records are maintained manually or in separate registers.

Lab assistants and technicians need to know:

- Which equipment is available, faulty or under maintenance.
- Which instruments have reported faults and what maintenance actions have been performed.
- Which components are available in each laboratory.
- How many components have been issued or returned.
- Which components have reached their minimum stock level.
- Where a particular instrument or component is located.

A centralised software application can help maintain these records, reduce manual tracking effort and provide accurate information about laboratory resources.

### 2.2 Problem Statement

In educational institutions operating multiple electronics laboratories, laboratory assistants and technicians face difficulties in maintaining equipment records, tracking faults and maintenance activities, and monitoring electronic component inventory across different laboratories. Manual registers and disconnected records can lead to outdated stock information, difficulty locating equipment, missed maintenance activities and inconsistencies in issue and return records. The proposed software will provide a centralised, file-based management system for equipment maintenance and component inventory, enabling users to maintain accurate records, track resource availability, monitor stock levels and generate useful laboratory reports.

### 2.3 Proposed Solution

The proposed system is a command-line application developed using the C programming language.

It will provide a unified platform for managing electronic laboratory equipment and component inventory across multiple laboratories.

The application will support the following operations:

1. Laboratory registration and management.
2. Equipment registration, searching and status tracking.
3. Fault reporting and maintenance record management.
4. Electronic component registration and stock monitoring.
5. Component issue and return transactions.
6. Low-stock identification and inventory monitoring.
7. Generation of equipment, maintenance and inventory reports.

The system will store records in text files so that information remains available between application executions.

The application will use C structures, enumerations, arrays, functions and file handling to implement its operations. Important functions will be tested using Google Test.

### 2.4 Target Users

| User Type | Responsibility | Application Usage |
|---|---|---|
| Laboratory Assistant | Day-to-day laboratory operations | Registers equipment, manages components and records issue/return transactions |
| Laboratory Technician | Equipment inspection and maintenance | Reports faults, updates maintenance records and tracks equipment status |
| Laboratory In-charge | Overall resource monitoring | Reviews laboratory records, checks low-stock components and generates reports |
| Department / Lab Administrator | Resource coordination across laboratories | Views equipment and inventory information across registered laboratories |

Note: These are intended user personas, not implemented login roles
---

## 3. Project Scope

### 3.1 In-Scope Features

1. Register and manage multiple electronics laboratories.
2. Register electronic equipment with unique identifiers and laboratory association.
3. Search and view equipment records.
4. Track equipment status such as available, faulty, under maintenance and retired.
5. Report equipment faults and maintain repair history.
6. Register electronic components with their specifications and laboratory-wise stock quantities.
7. Search components and monitor available stock.
8. Issue components and record returns.
9. Prevent component issue when the requested quantity exceeds available stock.
10. Identify components whose quantities have reached or fallen below their minimum stock levels.
11. Generate equipment, maintenance and inventory reports.
12. Store and retrieve records using text files.

### 3.2 Out-of-Scope Features

1. User authentication and role-based access control.
2. Graphical user interface or web-based interface.
3. Cloud database and network-based synchronisation.
4. RFID, barcode or QR-code scanning.
5. Automatic purchasing and supplier management.
6. Real-time monitoring of physical laboratory equipment.
7. Automated maintenance scheduling using external hardware or sensors.

### 3.3 Assumptions

1. The application is operated by authorised laboratory personnel through a command-line interface.
2. Each laboratory has a unique laboratory identifier.
3. Equipment identifiers are unique across the complete application.
4. Component stock is maintained separately for each laboratory.
5. Every component issue or return is recorded as a transaction.
6. The application uses predefined maximum record capacities.
7. Dates are entered in the YYYY-MM-DD format.
8. The application is used by one operator at a time; simultaneous multi-user access is not supported.

### 3.4 Constraints

1. The application must be implemented primarily in the C programming language.
2. Persistent storage will use text files instead of an external database.
3. The application will use a command-line interface.
4. The implementation must follow modular programming principles.
5. The project must be completed within the available mini-project duration.
6. Automated unit testing must use Google Test.
7. The application must support the required Makefile targets.

---

## 4. Requirements

### 4.1 Functional Requirements

| ID | Functional Requirement | Priority | Verification Method |
|---|---|---|---|
| FR-01 | The system shall register a new laboratory with a unique laboratory ID. | High | Test / Demonstration |
| FR-02 | The system shall validate and register laboratories with unique identifiers and support internal laboratory lookup. | Medium | Test / Demonstration |
| FR-03 | The system shall register equipment and associate it with a valid laboratory. | High | Test / Demonstration |
| FR-04 | The system shall support internal equipment lookup using globally unique equipment IDs. | High | Test |
| FR-05 | The system shall synchronise equipment status with maintenance progress through the defined maintenance lifecycle. | High | Test / Demonstration |
| FR-06 | The system shall record equipment faults against valid equipment records. | High | Test |
| FR-07 | The system shall maintain maintenance records and update their status. | High | Test / Demonstration |
| FR-08 | The system shall register electronic components for individual laboratories. | High | Test |
| FR-09 | The system shall maintain component quantities and minimum stock levels for each laboratory. | High | Test |
| FR-10 | The system shall issue components only when sufficient stock is available. | High | Test |
| FR-11 | The system shall record component returns and update available quantities. | High | Test |
| FR-12 | The system shall identify components at or below their minimum stock levels. | Medium | Test |
| FR-13 | The system shall generate equipment and maintenance summaries. | Medium | Demonstration |
| FR-14 | The system shall synchronise equipment status with maintenance progress through the defined maintenance lifecycle. | Medium | Demonstration |
| FR-15 | The system shall store and retrieve application records using files. | High | Test / Demonstration |

### 4.2 Non-Functional Requirements

| ID | Non-Functional Requirement | Verification Method |
|---|---|---|
| NFR-01 | The application shall be implemented using modular C source files. | Code review |
| NFR-02 | The source code shall compile without compiler warnings. | Build output |
| NFR-03 | The application shall validate user inputs and handle invalid inputs without crashing. | Negative testing |
| NFR-04 | The application shall use meaningful structures, enumerations and constants. | Code review |
| NFR-05 | Important functions shall be tested using Google Test. | Unit-test output |
| NFR-06 | The project shall support automated building and testing through a Makefile. | Build demonstration |
| NFR-07 | Application records shall persist between executions. | Application testing |
| NFR-08 | The source code and documentation shall be maintained in a GitHub repository. | Repository review |
| NFR-09 | Functions and modules shall have clear responsibilities and meaningful return values. | Code review |

### 4.3 Requirement Traceability

| Requirement ID | Planned Module | Verification |
|---|---|---|
| FR-01, FR-02 | Laboratory | Unit tests / Demonstration |
| FR-03, FR-04, FR-05 | Equipment | Unit tests |
| FR-06, FR-07 | Maintenance | Unit tests |
| FR-08, FR-09, FR-12 | Inventory | Unit tests |
| FR-10, FR-11 | Transaction | Unit tests |
| FR-13, FR-14 | Reports | Demonstration |
| FR-15 | Storage | File-handling tests |

---

## 5. High-Level Architecture

### 5.1 Architecture Description

The system will follow a modular architecture consisting of the following layers:

1. **User Interface Layer:** Displays the command-line menu, accepts user input and presents results.
2. **Application Modules:** Manage laboratory registration, equipment, maintenance, inventory and transactions.
3. **Validation and Error Handling:** Validates identifiers, quantities, dates and other input values and returns appropriate status codes.
4. **Data Management Layer:** Maintains application records using structures and arrays.
5. **File Storage Layer:** Loads and saves records using text files.
6. **Report Generation Layer:** Produces summaries, inventory reports and maintenance information.

The main application will coordinate these modules without containing the complete business logic.

### 5.2 Architecture Diagram

The high-level architecture diagram is maintained separately at:

`docs/architecture.png`

It will represent the interaction between the user, main application, functional modules, data storage and reports.

### 5.3 High-Level Workflow

1. The application starts.
2. Existing laboratory, equipment, maintenance, component and transaction records are loaded.
3. The main menu is displayed.
4. The user selects an operation.
5. The application validates the supplied input.
6. The appropriate functional module performs the requested operation.
7. The application displays the operation result or an error message.
8. Updated records are saved to their respective files.
9. The application continues until the user selects Exit.
10. Resources are released and the application terminates.

---

## 6. Initial Module Design

| Module | Source File | Header File | Responsibility |
|---|---|---|---|
| Main Application | main.c | Not applicable | Initialisation, menu and high-level workflow |
| Laboratory | lab.c | lab.h | Laboratory registration, search and listing |
| Equipment | equipment.c | equipment.h | Equipment registration, search and status management |
| Maintenance | maintenance.c | maintenance.h | Fault reporting and maintenance history |
| Inventory | inventory.c | inventory.h | Component registration, stock monitoring and low-stock identification |
| Transaction | transaction.c | transaction.h | Component issue and return operations |
| Storage | storage.c | storage.h | Loading and saving application records |
| Reports | reports.c | reports.h | Equipment, maintenance and inventory reports |
| Common Definitions | Not applicable | common.h | Shared structures, enumerations, constants and status codes |

---

## 7. Planned C Programming Concepts

| C Concept | Application |
|---|---|
| Structures | Represent laboratories, equipment, maintenance records, components and transactions |
| Enumerations | Represent equipment status, maintenance status, transaction types and function results |
| Arrays | Store records in memory with predefined capacities |
| Functions | Implement independent operations for each module |
| Pointers | Pass structures and arrays to functions and modify records |
| Strings | Manage identifiers, names, descriptions, specifications and dates |
| Constants | Define record capacities and maximum field sizes |
| Conditional Statements | Validate inputs and determine application behaviour |
| Loops | Search records, display lists and process transactions |
| File Handling | Store and retrieve persistent application records |
| Error / Status Codes | Report success, validation failures, missing records and file errors |
| Sorting and Filtering | Organise records and generate useful reports |

Dynamic memory allocation may be considered only if justified during implementation. The initial design will use fixed-capacity arrays to keep memory management predictable.

---

## 8. Expected Outcome

The expected outcome is a working command-line application that provides a unified way to manage electronic laboratory equipment, maintenance activities and component inventory across multiple laboratories.

The system will reduce dependence on disconnected manual records, improve visibility of equipment status and component availability, maintain transaction history and generate useful resource reports.

The final project will include modular C source code, automated unit tests using Google Test, a Makefile, sample data, technical documentation and a GitHub repository.

---

## 9. Future Enhancements

1. Graphical or web-based user interface.
2. Role-based access and authentication.
3. Database integration.
4. Barcode or QR-code-based equipment and component identification.
5. Automated maintenance reminders.
6. Supplier and purchase-order management.
7. Multi-user access and network-based synchronisation.

---

**End of Project Proposal**