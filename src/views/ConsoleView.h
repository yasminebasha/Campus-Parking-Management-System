#pragma once
#include <iosfwd>
#include <string>

#include "../controllers/UserController.h"
#include "../controllers/PermitController.h"
#include "../controllers/VehicleController.h"
#include "../controllers/VisitorController.h"
#include "../controllers/GateController.h"
#include "../controllers/ViolationController.h"
#include "../controllers/RecordsController.h"

// The "V" in MVC: only reads input and prints output. It asks the controllers
// to do the work and never touches models' storage or business rules directly.
class ConsoleView {
public:
    ConsoleView(UserController& users, VehicleController& vehicles,
                PermitController& permits, VisitorController& visitors,
                GateController& gate, ParkingController& parking,
                ViolationController& violations, RecordsController& records,
                std::istream& in, std::ostream& out);

    void run();  // main menu loop

private:
    void showMenu() const;
    void createAccount();
    void login();
    void registerVehicle();
    void listMyVehicles();
    void showProfile();
    void requestPermit();     // 7
    void myPermits();         // 8 (pay for approved permits)
    void registerVisitor();   // 9
    void reviewRequests();    // 10 (administrator)
    void gateEntry();
    void gateExit();
    void showAvailability();
    void recordViolation();
    void issueFine();
    void payFine();
    void searchRecords();
    void createSecurityAccount();

    std::string ask(const std::string& prompt);

    UserController& users_;
    VehicleController& vehicles_;
    PermitController& permits_;
    VisitorController& visitors_;
    GateController& gate_;
    ParkingController& parking_;
    ViolationController& violations_;
    RecordsController& records_;
    std::istream& in_;
    std::ostream& out_;
};
