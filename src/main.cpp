// Composition root: the only place that knows which concrete classes are used.
// Teammates add their repositories/controllers here (see README).
#include <iostream>

#include "controllers/UserController.h"
#include "controllers/PermitController.h"
#include "controllers/VehicleController.h"
#include "controllers/VisitorController.h"
#include "controllers/ParkingController.h"
#include "controllers/GateController.h"
#include "controllers/ViolationController.h"
#include "controllers/RecordsController.h"
#include "storage/CsvUserRepository.h"
#include "storage/CsvPermitRepository.h"
#include "storage/CsvVehicleRepository.h"
#include "storage/CsvVisitorRepository.h"
#include "views/ConsoleView.h"

int main(int argc, char* argv[]) {
    const std::string dataDir = (argc > 1) ? argv[1] : "data";

    CsvUserRepository userRepo(dataDir + "/users.csv");
    CsvVehicleRepository vehicleRepo(dataDir + "/vehicles.csv");

    CsvPermitRepository permitRepo(dataDir + "/permits.csv");
    CsvVisitorRepository visitorRepo(dataDir + "/visitors.csv");

    UserController userController(userRepo);
    VehicleController vehicleController(vehicleRepo);
    PermitController permitController(permitRepo, vehicleRepo);
    VisitorController visitorController(visitorRepo);
    ParkingController parkingController(dataDir + "/parking.csv", 20);
    ViolationController violationController(dataDir + "/violations.csv", dataDir + "/fines.csv");
    GateController gateController(vehicleRepo, permitController, visitorController,
                                  parkingController, &violationController,
                                  dataDir + "/gate_access.csv");
    RecordsController recordsController(vehicleRepo, permitRepo, visitorRepo, violationController);

    // Demo administrator, created on the first run. CHANGE THE PASSWORD before the final demo.
    if (!userRepo.findByEmail("admin@uni.edu")) {
        userController.registerAdministrator("Parking Admin", "admin@uni.edu", "0100000000",
                                             "admin123", "E0001", "Parking Office");
        userController.logout();
    }
    permitController.expireDuePermits();

    ConsoleView view(userController, vehicleController, permitController, visitorController,
                     gateController, parkingController, violationController, recordsController,
                     std::cin, std::cout);
    view.run();
    return 0;
}
