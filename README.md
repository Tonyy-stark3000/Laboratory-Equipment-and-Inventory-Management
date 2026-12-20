# Electronic Laboratory Equipment Maintenance and Component Inventory Management System

A menu-driven C application for managing laboratory equipment, tracking maintenance activities, and maintaining electronic component inventory across multiple laboratories.

## Overview

The **Electronic Laboratory Equipment Maintenance and Component Inventory Management System** is a command-line application developed in C as an academic mini project.

The system provides a centralised way to manage laboratory information, monitor equipment conditions, record maintenance activities, and track electronic component stock. It also maintains records of component issue and return transactions and generates useful inventory and equipment reports.

Data is stored in text files, allowing information to persist between application sessions without requiring an external database.

## Features

### 1. Laboratory Management
- Add new laboratories.
- Maintain laboratory IDs, names, and building information.
- Validate laboratory IDs and prevent duplicate entries.

### 2. Equipment Management
- Register equipment under existing laboratories.
- Assign unique IDs to equipment.
- Track equipment status:
  - Available
  - Faulty
  - Under Maintenance
  - Retired

### 3. Equipment Maintenance Management
- Report equipment faults.
- Record fault descriptions and reported dates.
- Track maintenance progress.
- Record actions taken and completion dates.
- Enforce a defined maintenance lifecycle:
  - `OPEN → IN_PROGRESS → RESOLVED`
- Automatically synchronise equipment status with maintenance progress.

### 4. Component Inventory Management
- Maintain electronic component records for individual laboratories.
- Track component names, categories, specifications, and quantities.
- Configure minimum stock levels.
- Identify components that have reached or fallen below their minimum stock levels.
- Update component stock quantities with validation.

### 5. Component Issue and Return Tracking
- Record component issue transactions.
- Record component returns.
- Automatically update inventory quantities.
- Prevent issuing more components than available stock.
- Prevent returning more components than the outstanding issued quantity.
- Maintain transaction history.

### 6. Report Generation

The application supports the following reports:

- **Low Stock Report:** Displays components whose quantities have reached or fallen below their minimum stock levels.
- **Equipment Status Report:** Displays equipment records and their current statuses.
- **Maintenance History Report:** Displays maintenance records associated with a selected equipment ID.
- **Transaction History Report:** Displays issue and return transactions for a selected component in a particular laboratory.

### 7. File-Based Data Persistence
- Store application data in separate text files.
- Load previously saved records when the application starts.
- Save updated records when the user selects Save Data or Save and Exit.
- Maintain separate files for laboratories, equipment, maintenance, components, and transactions.

## Technologies Used

| Technology | Purpose |
|---|---|
| C (C11) | Application development |
| C++ (C++17) | Google Test integration |
| GCC | C compiler |
| G++ | C++ compiler and test linking |
| GNU Make | Build automation |
| Google Test | Unit testing |
| File Handling | Persistent data storage |
| Git and GitHub | Version control |

## Project Structure

```text
Mini_Project/
│
├── data/
│   ├── labs.txt
│   ├── equipment.txt
│   ├── maintenance.txt
│   ├── components.txt
│   └── transactions.txt
│
├── docs/
│   ├── architecture.png
│   ├── project_proposal.md
│   ├── detailed_design.md
│   └── user_manual.md
│
├── include/
│   ├── common.h
│   ├── lab.h
│   ├── equipment.h
│   ├── maintenance.h
│   ├── inventory.h
│   ├── transaction.h
│   ├── reports.h
│   └── storage.h
│
├── src/
│   ├── main.c
│   ├── lab.c
│   ├── equipment.c
│   ├── maintenance.c
│   ├── inventory.c
│   ├── transaction.c
│   ├── reports.c
│   └── storage.c
│
├── tests/
│   ├── test_lab.cpp
│   ├── test_equipment.cpp
│   ├── test_maintenance.cpp
│   ├── test_inventory.cpp
│   ├── test_transaction.cpp
│   ├── test_reports.cpp
│   └── test_storage.cpp
│
├── build/
├── Makefile
├── README.md
└── LICENSE
```

## Prerequisites

Before building the project, ensure that the following tools are installed:

- GCC compiler
- G++ compiler
- GNU Make
- Google Test development libraries
- Linux or WSL environment

On Ubuntu or WSL Ubuntu, these can be installed using:

```bash
sudo apt update
sudo apt install build-essential libgtest-dev
```

## Build and Execution

Clone the repository:

```bash
git clone https://github.com/Tonyy-stark3000/Laboratory-Equipment-and-Inventory-Management
cd Laboratory-Equipment-and-Inventory-Management
```

### Build the application

```bash
make
```

Alternatively:

```bash
make all
```

### Run the application

```bash
make run
```

The application will start an interactive menu through which the user can perform laboratory management operations.

### Run unit tests

```bash
make test
```

This builds and executes the Google Test suite containing tests for the application's individual modules.

### Clean generated build files

```bash
make clean
```

This removes generated files inside the `build/` directory without deleting application data or source files.

## Data Storage

The application uses five separate pipe-delimited text files:

| File | Stored Information |
|---|---|
| `labs.txt` | Laboratory records |
| `equipment.txt` | Equipment records |
| `maintenance.txt` | Maintenance records |
| `components.txt` | Component inventory records |
| `transactions.txt` | Component issue and return transactions |

The files are located inside the `data/` directory.

**Important:** The `data/` directory and its required files must exist before launching the application. Keep backups of these files if the stored records are important.

Changes made during a session are persisted when the user selects **Save Data** or **Save and Exit**.

## Testing

The project uses Google Test to verify the behaviour of individual modules.

Separate test files are maintained for:

- Laboratory management
- Equipment management
- Maintenance management
- Inventory management
- Component transactions
- Report generation
- File storage and retrieval

The tests cover functionality such as:

- Valid and invalid inputs
- Duplicate record prevention
- Missing record handling
- Capacity limitations
- Invalid state transitions
- Stock quantity validation
- Transaction validation
- Date validation
- File read and write operations

Run the complete test suite using:

```bash
make test
```

## Design Considerations and Constraints

- Equipment IDs are globally unique across laboratories.
- Component records are uniquely identified by the combination of component ID and laboratory ID.
- The same component ID can therefore exist in multiple laboratories, with independent stock quantities.
- Only one unresolved maintenance record is allowed per equipment item.
- Maintenance status transitions follow a predefined lifecycle.
- Component returns are validated against the total outstanding issued quantity for the respective component and laboratory.
- Input fields have predefined maximum lengths.
- Text fields cannot contain the pipe (`|`) delimiter because it is used in the storage format.
- The application uses fixed-size arrays with predefined maximum capacities.

## Limitations

The current version is a terminal-based, single-user application.

It does not include:

- Graphical user interface
- User authentication or role-based access
- Database server integration
- Barcode or RFID-based equipment identification
- Automatic component purchasing
- Real-time equipment monitoring
- Multi-user concurrent access

## Documentation

Additional project documentation is available in the `docs/` directory:

- **Project Proposal:** Project objectives, scope, and proposed functionality.
- **Detailed Design:** System architecture, module design, and implementation details.
- **User Manual:** Step-by-step instructions for using all application operations, including input requirements and validation rules.
- **Architecture Diagram:** Visual representation of the system structure.

## Conclusion

The Electronic Laboratory Equipment Maintenance and Component Inventory Management System demonstrates the use of modular programming in C, structured data management, file handling, input validation, state management, and automated unit testing.

The project aims to provide a simple and organised approach to managing laboratory equipment maintenance and electronic component inventory through a command-line interface.

---

**Developed as an Academic Honors Mini Project.**