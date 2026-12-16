# Campus Parking Management System (C++17) - Team 15

Phase 3 prototype. This folder contains the integrated work of **Persons 1–4**: user and vehicle registration, permits and visitors, parking allocation and gate control, violations, fines and administrative record search.

## Build, run, test

```bash
cmake -S . -B build
cmake --build build
./build/parking          # run the console app (data saved in ./data/*.csv)
./build/run_tests        # Person 1 + Person 2 tests
./build/run_phase3_tests # Person 3 + Person 4 integration tests
./build/test_everything  # all 41 automated tests
ctest --test-dir build --output-on-failure
```

Without CMake: `g++ -std=c++17 -Isrc src/main.cpp src/*/*.cpp -o parking`

## Structure (MVC)

```
src/
  models/        User, Student, Staff, UserFactory, Vehicle      <- Model
  controllers/   UserController, VehicleController               <- Controller
  views/         ConsoleView                                     <- View
  storage/       IUserRepository, IVehicleRepository (interfaces)
                 CsvUserRepository, CsvVehicleRepository, CsvFile,
                 DataStore (class template)
  common/        Result, StringUtil, Validation (function template)
  main.cpp       composition root (creates and connects everything)
tests/           original person tests, test_phase3.cpp, test_everything.cpp
data/            CSV files created on first run
data/            users.csv, vehicles.csv (created on first run)
```

| Layer | Rule |
|---|---|
| Model | Plain data + its own rules (`Vehicle::normalizePlate`). No printing, no files. |
| View | Only `cin`/`cout`. Calls controllers, prints the `Result`/message it gets back. |
| Controller | Business rules (login required, unique plate, validation). Never prints. |
| Storage | Saves/loads models. Controllers only know the `I...Repository` interfaces. |

## OOP and SOLID

- **Abstraction**: `User` is abstract (pure virtual `getRole`, `getInstitutionalId`, ...).
- **Inheritance**: `Student` and `Staff` derive from `User`.
- **Polymorphism**: `viewProfile()` and `canRegisterVehicle()` behave per subclass.
- **Encapsulation**: all attributes are private; the login state can only change via `login()/logout()`.
- **S**: each class has one job (`VehicleController` = vehicle rules, `CsvFile` = CSV text only).
- **O**: new user roles are added with one line in `UserFactory.cpp`; storage code is unchanged.
- **L**: any `User` subclass can be used wherever `User` is expected.
- **I**: small interfaces (`IUserRepository`, `IVehicleRepository`).
- **D**: controllers depend on the interfaces; `main.cpp` chooses the CSV classes. Swap in SQLite later without touching controllers.

## Where each course concept is used

| Concept | Where | What it does |
|---|---|---|
| **Default constructor** | `Vehicle()`, `Student()`, `Staff()`, protected `User()` | Creates an empty object. |
| **Parameterized constructor** | `Vehicle(...)`, `User(...)`, `Student(...)`, `Staff(...)` | Creates an object from values; subclasses pass the shared fields up to `User`. |
| **Copy constructor** | `Vehicle(const Vehicle&)`, `User(const User&)`, `Student(const Student&)`, `Staff(const Staff&)` | Copies an object. A copied user is never logged in. Also `operator=` (rule of three). |
| **Inheritance** | `Student : User`, `Staff : User` (`models/`) | Subclasses reuse login/logout/profile code from `User`. |
| **Abstract class** | `User` (pure virtuals), `IVehicleRepository`, `IUserRepository` | Cannot be instantiated; define a contract that subclasses must fulfil. |
| **Virtual functions** | `getRole()`, `getInstitutionalId()`, `getTypeTag()`, `extraFields()` (pure); `viewProfile()`, `canRegisterVehicle()` (overridable); virtual destructor | Each subclass supplies its own behaviour. |
| **Polymorphism** | `CsvUserRepository` stores `shared_ptr<User>` (Students and Staff together); `Staff::viewProfile()` overrides `User::viewProfile()`; controllers use `IVehicleRepository&` | The right version is chosen at run time. |
| **Operator overloading** | `Vehicle::operator==, !=, <` and `operator<<`; `User::operator==, !=` and `operator<<`; `DataStore::operator[]` | `==` encodes "same plate = same vehicle"; `<` lets `std::sort` order vehicles; `<<` prints objects. |
| **Function template** | `util::inRange<T>` in `common/Validation.h` | Range check for any comparable type; used for plate length and password length. |
| **Class template** | `DataStore<T>` in `storage/DataStore.h` | One generic collection (`add`, `findIf`, `filter`, `nextId`) used as `DataStore<Vehicle>` and `DataStore<shared_ptr<User>>`. |

Each of these is also checked by an automated test in `tests/test_person1.cpp`.

## Business rules implemented (FR1 / UC-01 / AT-01 / AT-02)

1. User must be logged in and allowed to register vehicles.
2. Plate is normalized (upper-case, spaces/hyphens removed) and must be 2-10 letters/digits.
3. `abc 123`, `ABC-123` and ` Abc123 ` are the **same** plate; a second registration is rejected.
4. Checked twice: in `VehicleController` (friendly message) and in `CsvVehicleRepository::add` (hard guarantee).
5. On success the vehicle is saved to `data/vehicles.csv` and a confirmation is returned.

## How teammates connect to this (integration contract)

- **Find a vehicle by plate** (permits, gate, violations, search):
  `IVehicleRepository::findByPlate("abc 123")` returns `std::optional<Vehicle>`; raw text is fine.
  `plateExists`, `findById`, `findByOwner` and `all()` are also available.
- **Who is logged in**: `UserController::currentUser()` returns `std::shared_ptr<User>` (or nullptr).
- **New roles** (e.g. `ParkingAdministrator`, `Security`): derive from `Staff` or `User`, implement the
  pure virtuals, register the type tag in `UserFactory.cpp`.
- **Your own storage**: reuse `csv::readFile` / `csv::writeFile` from `storage/CsvFile.h`.
- **Wiring**: create your repository and controller in `main.cpp`, add the `.cpp` files to
  `parking_core` in `CMakeLists.txt`, and add menu entries in the view.
- Controllers return `Result` objects (`success`, `message`); follow the same style.

## Differences from the Phase 2 class diagram (mention in the report)

- `UniversityStaff` is called `Staff` in code; `Vehicle` gained `color`, `ownerId`, `registrationDocument`,
  `registeredOn` (the sequence diagram and UC-01 use color and an uploaded document).
- `User.userID`/`password` are stored as `userId` and a **hash** (never plain text).
- Added `VehicleController`, `UserController`, repositories and a view to realise MVC.

## Known limitations

- Password hashing is a simple salted FNV-1a hash suitable for a course prototype, not production use.
- Plates accept only ASCII letters/digits (no Arabic letters).
- The "uploaded registration document" is stored as a file name only; no file is copied.
- Identity verification by the University Identity System is out of scope (as in Phase 1); `UserController` stands in for it.

## Person 2: Permits and Visitors

- **Models** (`src/models`): `Authorization` (abstract base: id, plate, `isValid(today)`, `operator<<`),
  `ParkingPermit` and `VisitorAuthorization` (both inherit from it), `ParkingAdministrator` (inherits `Staff`).
- **Storage** (`src/storage`): `IPermitRepository` / `IVisitorRepository` and their CSV versions
  (`data/permits.csv`, `data/visitors.csv`).
- **Controllers**: `PermitController` (request, approve, reject, pay and issue, expire) and `VisitorController`.
- **Integration for Person 3 and 4** (use the same controller objects created in `main.cpp`):
  `permitController.hasValidPermit(plate)` and `visitorController.isAuthorized(plate)`.
  The gate allows entry when either one is true.
- Edits made to Person 1's files: `User.h` (`canApprovePermits`, `canRegisterVisitors`), `Staff.h`,
  `UserFactory.cpp` (ADMIN tag), `UserController` (`registerAdministrator`), view menu items 7-10, `main.cpp`, `CMakeLists.txt`.
- Demo administrator created on first run: `admin@uni.edu` / `admin123` (change before the final demo).
- Payment is simulated by a `bool`. Dates are `YYYY-MM-DD` text.


## Person 3 — Parking and gate operations

- `ParkingSpace` and `ParkingLot` model spaces and capacity.
- `ParkingController` allocates/releases spaces and persists occupancy in `parking.csv`.
- `GateController` (the UML `GateSystem`) checks active permits or visitor passes.
- `GateAccessRecord` stores gate entry/exit results in `gate_access.csv`.
- `Security` is a separate UniversityStaff role that can record violations.
- Unauthorized attempts are denied and recorded as violations when the violation controller is connected.

## Person 4 — Violations, fines and records

- `Violation` stores the plate, violation type, date/time and details.
- `ParkingFine` stores the amount, related violation, paid status and payment date.
- `ViolationController` records violations, issues fines and records payments.
- `RecordsController` searches vehicles, permits, visitor passes, violations and fines by plate or ID.

## Phase 3 documentation

See `PHASE3_REPORT.md`, `MANUAL_TEST_PLAN.md`, and `GITHUB_SETUP.md` for the implementation summary, manual acceptance checklist and repository setup instructions.

## Important prototype notes

- Gate hardware, QR/barcode scanning and payment are simulated in the console.
- The default lot capacity is 20 spaces.
- Demo administrator: `admin@uni.edu` / `admin123`. Change this password before the demonstration.
- Password hashing and CSV persistence are for a university prototype, not production deployment.


## Submission extras

The `previous_phases/` folder contains the team's Phase 1 and Phase 2 PDFs. The `uml/` folder contains an editable PlantUML class-diagram source, plus a note explaining its relationship to the original Phase 2 diagram. See `PHASE3_REPORT.md`, `TEST_RESULTS.md`, `MANUAL_TEST_PLAN.md`, `PROJECT_DEMO_GUIDE.md` and `SUBMISSION_CHECKLIST.md` for submission preparation.


## Quick test scripts

On Windows, double-click `TEST_PROJECT.bat` (with CMake and a C++ compiler installed). On Linux/macOS, run `./TEST_PROJECT.sh`. These scripts configure, build and run all automated tests.
