# File guide - what each file is for

Files marked (P1) are the main files listed in the Person 1 assignment.

## Model (data and its own rules)
| File | Purpose |
|---|---|
| `src/models/User.h/.cpp` (P1) | Abstract base class for every account: ID, name, email, phone, hashed password. Has `login()`, `logout()`, `viewProfile()`. |
| `src/models/Student.h/.cpp` (P1) | A student. Inherits from `User`, adds `studentId`. |
| `src/models/Staff.h/.cpp` (P1) | A staff member. Inherits from `User`, adds `employeeId` and `department`. |
| `src/models/Vehicle.h/.cpp` (P1) | A registered vehicle (plate, make, model, color, owner). Holds the plate rules: normalizing and validating the plate text. |
| `src/models/UserFactory.h/.cpp` | Rebuilds a `Student` or `Staff` object from a saved CSV row. A new role is added here with one line. |

## Controller (business rules)
| File | Purpose |
|---|---|
| `src/controllers/VehicleController.h/.cpp` (P1) | Vehicle registration logic (FR1): checks login, validates input, blocks duplicate plates, then saves. |
| `src/controllers/UserController.h/.cpp` | Creates accounts, logs in, logs out. Provides the "user is logged in" condition that registration needs. |

## View (screen only)
| File | Purpose |
|---|---|
| `src/views/ConsoleView.h/.cpp` | Text menu. Reads input and prints results. No business rules. |

## Storage (saving data)
| File | Purpose |
|---|---|
| `src/storage/IVehicleRepository.h` | Interface for vehicle storage (`add`, `findByPlate`, ...). Teammates use it to look up vehicles. |
| `src/storage/IUserRepository.h` | Same kind of interface, for users. |
| `src/storage/CsvVehicleRepository.h/.cpp` | Saves/loads vehicles in `data/vehicles.csv`. Also refuses duplicate plates as a backstop. |
| `src/storage/CsvUserRepository.h/.cpp` | Saves/loads users in `data/users.csv`. |
| `src/storage/DataStore.h` | **Class template** `DataStore<T>`: a generic in-memory collection (`add`, `findIf`, `filter`, `nextId`). Header only. Used by both CSV repositories; teammates can reuse it. |
| `src/storage/CsvFile.h/.cpp` | Helper that reads/writes CSV text safely (commas, quotes). Reusable by teammates. |

## Common helpers
| File | Purpose |
|---|---|
| `src/common/Result.h` | Small success/fail + message object returned by controllers to the view. |
| `src/common/Validation.h` | **Function template** `inRange<T>(value, low, high)`; works for numbers and strings. Header only. |
| `src/common/StringUtil.h/.cpp` | `trim()` and `today()`. |

## Entry point, tests, build
| File | Purpose |
|---|---|
| `src/main.cpp` | Creates storage, controllers and view and connects them. Teammates add their parts here. |
| `tests/TestFramework.h` | Tiny built-in test framework (nothing to install). |
| `tests/test_person1.cpp` | The 23 automated tests: AT-01/AT-02, plus one group per course concept (constructors, inheritance, polymorphism, operators, templates). |
| `CMakeLists.txt` | Build instructions. Teammates add their `.cpp` files to the list. |
| `README.md` | Structure, SOLID mapping, build steps, integration guide. |
| `FILES_GUIDE.md` | This file. |
| `.gitignore` | Keeps the build folder and data CSVs out of GitHub. |
| `data/.gitkeep` | Keeps the empty `data/` folder in Git. CSV files are created on first run. |

## Person 2 files
| File | Purpose |
|---|---|
| `src/models/Authorization.h` | Abstract base class for permits and visitor passes. |
| `src/models/ParkingPermit.h/.cpp` | A permit: pending, approved, issued, rejected, expired. |
| `src/models/VisitorAuthorization.h/.cpp` | A visitor pass with start and end dates. |
| `src/models/ParkingAdministrator.h/.cpp` | Staff member who can approve permits. |
| `src/storage/IPermitRepository.h`, `CsvPermitRepository.*` | Permit storage (`permits.csv`). |
| `src/storage/IVisitorRepository.h`, `CsvVisitorRepository.*` | Visitor storage (`visitors.csv`). |
| `src/controllers/PermitController.*` | Permit workflow and `hasValidPermit`. |
| `src/controllers/VisitorController.*` | Visitor registration and `isAuthorized`. |
| `tests/test_person2.cpp` | 14 automated tests (AT-03, AT-05, AT-06 and more). |


## Person 3 — Parking and gate
| File | Purpose |
|---|---|
| `src/models/ParkingSpace.h` | One parking space and its occupied/available state. |
| `src/models/ParkingLot.h/.cpp` | Lot capacity, available count, assignment and release. |
| `src/controllers/ParkingController.h/.cpp` | Persists occupancy and prevents double parking. |
| `src/controllers/GateController.h/.cpp` | Checks active permits/visitor passes, then opens/denies entry and handles exit. |

## Person 4 — Violations, fines and records
| File | Purpose |
|---|---|
| `src/models/Violation.h` | Violation details (ID, plate, type, date/time and notes). |
| `src/models/ParkingFine.h` | Fine amount, linked violation, paid state and payment date. |
| `src/controllers/ViolationController.h/.cpp` | Records violations, issues fines and marks fines paid. |
| `src/controllers/RecordsController.h/.cpp` | Searches vehicle, permit, visitor, violation and fine records by plate or ID. |
| `tests/test_phase3.cpp` | Tests parking, gate, violation, fine and record-search integration. |
| `tests/test_everything.cpp` | Single runner for all team tests. |

| `src/models/Security.h/.cpp` | University security role; may record violations but cannot approve permits or issue fines. |
| `src/models/GateAccessRecord.h` | One vehicle entry/exit attempt and its result. |
