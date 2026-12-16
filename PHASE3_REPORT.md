# Phase 3 — Design, Code Prototype Implementation and Testing

## 1. Project overview
The Campus Parking Management System is a console-based C++17 prototype for managing university parking. It supports user accounts, vehicle registration, digital permits, visitor authorization, parking-space allocation, gate entry/exit, violations, fines, and administrative record searches.

## 2. Architecture and design
The implementation follows a simple Model–View–Controller (MVC) structure:
- **Models** represent system entities and their data/rules (User, Student, Staff, Vehicle, ParkingPermit, VisitorAuthorization, ParkingLot, ParkingSpace, Violation, ParkingFine).
- **Controllers** implement use-case logic (account, vehicle, permit, visitor, parking, gate, violation, and record-search controllers). The `GateController` is exposed through the UML name `GateSystem`.
- **View** is the console menu (`ConsoleView`) and communicates with controllers.
- **Storage** uses repository interfaces and CSV implementations. Controllers depend on interfaces for user, vehicle, permit and visitor data rather than depending directly on CSV classes.

### OOP principles demonstrated
- **Encapsulation:** model attributes are private and accessed through public methods.
- **Inheritance:** Student and Staff inherit from User; ParkingAdministrator inherits from Staff; ParkingPermit and VisitorAuthorization inherit from Authorization.
- **Polymorphism:** User and Authorization expose virtual functions that are implemented by derived classes.
- **Abstraction:** User, Authorization and repository interfaces define common contracts.
- **Additional course concepts:** constructors, copy constructors, operator overloading, templates and virtual functions are demonstrated in the existing code and tests.

## 3. Implemented features
- Create student/staff accounts and log in/log out.
- Register vehicles and reject duplicate plate numbers.
- Request, approve/reject, pay for and issue parking permits; expire due permits.
- Register and cancel temporary visitor authorizations.
- Allocate an available parking space at gate entry and release it at exit.
- Save gate entry/exit attempts as `GateAccessRecord` records.
- Check entry authorization using an active permit or valid visitor authorization.
- Deny unauthorized entry and automatically record an unauthorized-parking violation.
- Issue fines as an administrator, record fine payment and payment date; Security users can record violations through the console; administrators can also record violations and are the only role allowed to issue fines.
- Search vehicle, permit, visitor, violation and fine records by plate or ID.
- Display parking capacity and current available-space count.

## 4. Data management
The prototype stores records in CSV files under the selected data directory:
- `users.csv`
- `vehicles.csv`
- `permits.csv`
- `visitors.csv`
- `parking.csv`
- `violations.csv`
- `fines.csv`
- `gate_access.csv`

Data is loaded when the application starts and saved when records change. Use a separate data directory for a clean demonstration, for example `demo_data`.

## 5. Testing
Automated tests are provided in `tests/` and can be run using CMake/CTest. The combined runner includes the original Person 1 and Person 2 tests plus Phase 3 tests. The final clean build passed **43/43 individual test cases** (3/3 CTest targets); see `TEST_RESULTS.md` for the exact environment and coverage.

The test suite currently covers:
- AT-01 and AT-02: vehicle registration and duplicate plate rejection.
- AT-03: permit request, approval and issuance.
- AT-05 and AT-06: visitor authorization and end-date validity.
- Parking-space assignment, duplicate occupancy prevention, exit and persistence.
- Gate denial for unauthorized vehicles and gate acceptance for an active permit or visitor pass.
- Gate access record creation and persistence; Security role creation and CSV reload.
- Automatic unauthorized-parking violation recording.
- Fine creation, duplicate-fine prevention and payment.
- Administrative record search by plate and ID.
- Existing OOP and persistence checks from the earlier team modules.

### Manual acceptance-test checklist
Run these scenarios through the console menu before submission:
1. Register a vehicle and confirm it is saved.
2. Try registering the same plate again, including different spaces/hyphens/case; confirm rejection.
3. Request a permit, log in as administrator, approve it, then pay as the owner.
4. Check the availability counter before and after a valid gate entry; confirm one space is occupied.
5. Register a visitor authorization as a staff member and test it within its approved dates.
6. Test an expired visitor authorization and confirm entry is denied.
7. Attempt entry without valid authorization; confirm the gate is denied and a violation is recorded.
8. Issue a fine for a violation, pay it, and confirm the paid status/date.
9. Enter with a valid permit or visitor authorization and confirm a space is allocated.
10. Test an expired/invalid permit and confirm entry is denied.
11. Log in as administrator and search by plate and by record ID.

Record the actual date, tester, input and observed result when the group performs these manual checks.

## 6. Build and run
Requirements: a C++17 compiler and CMake 3.14 or newer.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the application:

```bash
./build/parking
```

On Windows with a typical CMake generator, the executable may be under `build/Debug/parking.exe` or `build/Release/parking.exe`.

Default demonstration administrator:
- Email: `admin@uni.edu`
- Password: `admin123`

Change this demonstration password before presenting the prototype. The included password hash is explicitly a course-prototype implementation, not production-grade authentication.

## 7. Known prototype limitations
- This is a console prototype; QR/barcode scanning and physical gate hardware are simulated by entering a plate number.
- The payment process is simulated by menu actions; no real payment gateway is connected.
- Parking lot capacity is initialized to 20 spaces in the application.
- CSV persistence is suitable for a small prototype, not concurrent multi-user production use.
- The automated tests run in a local environment. The team must also build and run the project on its own machines and complete the manual checklist before submission. The five-second parking-counter target and the remaining manual acceptance scenarios must be observed and recorded on the team computer.
