# *Electronic Laboratory Equipment Maintenance and Component Inventory Management System*

### Engineering Domain - Education

## 2. Engineering Scenario
The real-world scenario
An electronics laboratory has two important categories of resources:
1. Equipment: Multimeters, oscilloscopes, function generators, regulated power supplies, CROs, etc.
2. Components: Resistors, capacitors, LEDs, ICs, transistors, diodes, etc.
The lab assistant needs to maintain equipment records, report faults, track repairs, monitor component quantities and record components issued or returned.

Our software will maintain all these records in one integrated system.

## 3. Project Scope
Out of scope for this version:
- Login and user authentication.
- Graphical user interface.
- Online/cloud database.
- Barcode or RFID scanning.
- Automatic purchase orders.
- Real-time hardware monitoring.

## 4. Requirements

### 4.1 Functional requirements

ID	Feature	What it does
FR-01	Equipment registration	Add and view laboratory equipment
FR-02	Equipment search	Find equipment using its unique ID
FR-03	Fault reporting	Register faults against equipment
FR-04	Maintenance tracking	Record repairs and maintenance history
FR-05	Equipment status	Track available, faulty and under-maintenance equipment
FR-06	Component registration	Add components and their stock quantities
FR-07	Inventory management	Update and search component stock
FR-08	Issue components	Issue components and decrease available stock
FR-09	Return components	Record returns and increase available stock
FR-10	Low-stock monitoring	Identify components below minimum stock level
FR-11	Reports	Generate equipment, maintenance and inventory summaries
