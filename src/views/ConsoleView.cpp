#include "ConsoleView.h"

#include <algorithm>
#include <iostream>

ConsoleView::ConsoleView(UserController& users, VehicleController& vehicles,
                         PermitController& permits, VisitorController& visitors,
                         GateController& gate, ParkingController& parking,
                         ViolationController& violations, RecordsController& records,
                         std::istream& in, std::ostream& out)
    : users_(users), vehicles_(vehicles), permits_(permits), visitors_(visitors),
      gate_(gate), parking_(parking), violations_(violations), records_(records),
      in_(in), out_(out) {}

std::string ConsoleView::ask(const std::string& prompt) {
    out_ << prompt << ": ";
    std::string line;
    std::getline(in_, line);
    return line;
}

void ConsoleView::showMenu() const {
    out_ << "\n=== Campus Parking Management System ===\n";
    auto user = users_.currentUser();
    if (user) out_ << "Logged in as " << *user << "\n";  // operator<< for User
    else out_ << "Not logged in\n";
    out_ << "1) Create account\n"
         << "2) Log in\n"
         << "3) Register a vehicle\n"
         << "4) My vehicles\n"
         << "5) My profile\n"
         << "6) Log out\n"
         << "7) Request a parking permit\n"
         << "8) My permits (pay for approved ones)\n"
         << "9) Register a visitor (staff)\n"
         << "10) Review permit requests (administrator)\n"
         << "11) Gate entry check\n"
         << "12) Vehicle exit\n"
         << "13) Parking availability\n"
         << "14) Record violation (security/administrator)\n"
         << "15) Issue fine (administrator)\n"
         << "16) Pay fine\n"
         << "17) Search records (administrator)\n"
         << "18) Create Security account (administrator)\n"
         << "0) Exit\n";
}

void ConsoleView::run() {
    while (in_) {
        showMenu();
        const std::string choice = ask("Choose");
        if (!in_) break;
        if (choice == "1") createAccount();
        else if (choice == "2") login();
        else if (choice == "3") registerVehicle();
        else if (choice == "4") listMyVehicles();
        else if (choice == "5") showProfile();
        else if (choice == "6") { users_.logout(); out_ << "Logged out.\n"; }
        else if (choice == "7") requestPermit();
        else if (choice == "8") myPermits();
        else if (choice == "9") registerVisitor();
        else if (choice == "10") reviewRequests();
        else if (choice == "11") gateEntry();
        else if (choice == "12") gateExit();
        else if (choice == "13") showAvailability();
        else if (choice == "14") recordViolation();
        else if (choice == "15") issueFine();
        else if (choice == "16") payFine();
        else if (choice == "17") searchRecords();
        else if (choice == "18") createSecurityAccount();
        else if (choice == "0") { out_ << "Goodbye.\n"; return; }
        else out_ << "Unknown option.\n";
    }
}

void ConsoleView::createAccount() {
    const std::string type = ask("Account type (1 = Student, 2 = Staff)");
    if (type != "1" && type != "2") { out_ << "Unknown account type.\n"; return; }
    const std::string name = ask("Full name");
    const std::string email = ask("Email");
    const std::string phone = ask("Phone number");
    const std::string password = ask("Password (min 6 characters)");

    Result r = Result::fail("");
    if (type == "1") {
        r = users_.registerStudent(name, email, phone, password, ask("Student ID"));
    } else {
        const std::string empId = ask("Employee ID");
        r = users_.registerStaff(name, email, phone, password, empId, ask("Department"));
    }
    out_ << (r ? "OK: " : "Error: ") << r.message << "\n";
}

void ConsoleView::login() {
    const std::string email = ask("Email");
    const std::string password = ask("Password");
    const Result r = users_.login(email, password);
    out_ << (r ? "OK: " : "Error: ") << r.message << "\n";
}

void ConsoleView::registerVehicle() {
    auto user = users_.currentUser();
    if (!user) { out_ << "Error: please log in first.\n"; return; }

    VehicleRegistrationRequest req;
    req.plateNumber = ask("Plate number");
    req.make = ask("Make (e.g. Toyota)");
    req.model = ask("Model (e.g. Corolla)");
    req.color = ask("Color");
    req.registrationDocument = ask("Registration document file name (optional)");

    const VehicleRegistrationResult r = vehicles_.registerVehicle(*user, req);
    out_ << (r.success ? "OK: " : "Error: ") << r.message << "\n";
}

void ConsoleView::listMyVehicles() {
    auto user = users_.currentUser();
    if (!user) { out_ << "Error: please log in first.\n"; return; }
    auto list = vehicles_.getVehiclesOf(*user);
    if (list.empty()) { out_ << "You have no registered vehicles.\n"; return; }
    std::sort(list.begin(), list.end());  // uses Vehicle::operator<
    for (const auto& v : list) out_ << v << "\n";  // uses operator<< for Vehicle
}

void ConsoleView::showProfile() {
    auto user = users_.currentUser();
    if (!user) { out_ << "Error: please log in first.\n"; return; }
    out_ << user->viewProfile() << "\n";
}

void ConsoleView::requestPermit() {
    std::shared_ptr<User> user = users_.currentUser();
    if (!user) { out_ << "Error: please log in first.\n"; return; }
    std::vector<Vehicle> list = vehicles_.getVehiclesOf(*user);
    if (list.empty()) { out_ << "Register a vehicle first (option 3).\n"; return; }
    int n = list.size();
    for (int i = 0; i < n; i++)
        out_ << list[i].getVehicleId() << "  " << list[i].getPlateNumber() << "\n";
    Result r = permits_.requestPermit(*user, ask("Vehicle ID"));
    out_ << (r ? "OK: " : "Error: ") << r.message << "\n";
}

void ConsoleView::myPermits() {
    std::shared_ptr<User> user = users_.currentUser();
    if (!user) { out_ << "Error: please log in first.\n"; return; }
    std::vector<ParkingPermit> list = permits_.permitsOf(*user);
    if (list.empty()) { out_ << "You have no permits.\n"; return; }
    int n = list.size();
    for (int i = 0; i < n; i++) out_ << list[i] << "\n";
    std::string id = ask("Permit ID to pay for (blank to skip)");
    if (id == "") return;
    std::string card = ask("Pay now? (y = payment succeeds, n = payment fails)");
    Result r = permits_.payAndIssue(*user, id, card == "y");
    out_ << (r ? "OK: " : "Error: ") << r.message << "\n";
}

void ConsoleView::registerVisitor() {
    std::shared_ptr<User> user = users_.currentUser();
    if (!user) { out_ << "Error: please log in first.\n"; return; }
    std::string name = ask("Visitor name");
    std::string plate = ask("Visitor plate number");
    std::string start = ask("Start date (YYYY-MM-DD)");
    std::string end = ask("End date (YYYY-MM-DD)");
    Result r = visitors_.registerVisitor(*user, name, plate, start, end);
    out_ << (r ? "OK: " : "Error: ") << r.message << "\n";
}

void ConsoleView::reviewRequests() {
    std::shared_ptr<User> user = users_.currentUser();
    if (!user) { out_ << "Error: please log in first.\n"; return; }
    if (!user->canApprovePermits()) { out_ << "Error: administrators only.\n"; return; }
    std::vector<ParkingPermit> list = permits_.pendingRequests(*user);
    if (list.empty()) { out_ << "No pending requests.\n"; return; }
    int n = list.size();
    for (int i = 0; i < n; i++) out_ << list[i] << "\n";
    std::string id = ask("Permit ID to review (blank to skip)");
    if (id == "") return;
    std::string decision = ask("Approve or reject (a/r)");
    Result r = Result::fail("Please answer a or r.");
    if (decision == "a") r = permits_.approvePermit(*user, id, ask("Expiry date (YYYY-MM-DD)"));
    else if (decision == "r") r = permits_.rejectPermit(*user, id);
    out_ << (r ? "OK: " : "Error: ") << r.message << "\n";
}

void ConsoleView::gateEntry() {
    Result r=gate_.enter(ask("Vehicle plate number"));
    out_ << (r ? "GATE OPEN: " : "GATE CLOSED: ") << r.message << "\n";
}
void ConsoleView::gateExit() {
    Result r=gate_.exit(ask("Vehicle plate number"));
    out_ << (r ? "OK: " : "Error: ") << r.message << "\n";
}
void ConsoleView::showAvailability() {
    out_ << parking_.getLotName() << ": " << parking_.getAvailableCount()
         << " of " << parking_.getCapacity() << " spaces available.\n";
}
void ConsoleView::recordViolation() {
    auto user=users_.currentUser();
    if(!user || (!user->canApprovePermits() && !user->canRecordViolations())) { out_<<"Error: security or administrator login required.\n"; return; }
    const std::string plate = ask("Vehicle plate");
    const std::string type = ask("Violation type");
    const std::string date = ask("Date (YYYY-MM-DD)");
    const std::string time = ask("Time (HH:MM)");
    const std::string details = ask("Details");
    Result r = violations_.recordViolation(plate, type, date, time, details);
    out_<<(r?"OK: ":"Error: ")<<r.message<<"\n";
}
void ConsoleView::issueFine() {
    auto user=users_.currentUser();
    if(!user || !user->canApprovePermits()) { out_<<"Error: administrator login required.\n"; return; }
    std::string id=ask("Violation ID");
    std::string amount=ask("Fine amount");
    try { Result r=violations_.issueFine(id,std::stod(amount)); out_<<(r?"OK: ":"Error: ")<<r.message<<"\n"; }
    catch(...) { out_<<"Error: enter a valid amount.\n"; }
}
void ConsoleView::payFine() {
    Result r=violations_.payFine(ask("Fine ID"),ask("Payment date (YYYY-MM-DD)"));
    out_<<(r?"OK: ":"Error: ")<<r.message<<"\n";
}
void ConsoleView::searchRecords() {
    auto user=users_.currentUser();
    if(!user || !user->canApprovePermits()) { out_<<"Error: administrator login required.\n"; return; }
    std::string key=ask("Enter vehicle plate or record ID");
    bool vehicleId = key.size()>1 && key[0]=='V' &&
        key.find_first_not_of("0123456789",1)==std::string::npos;
    bool otherId = key.rfind("PRM-",0)==0 || key.rfind("VIS-",0)==0 ||
                   key.rfind("VIO-",0)==0 || key.rfind("FIN-",0)==0;
    std::string result=(vehicleId || otherId) ? records_.searchById(key)
                                               : records_.searchByPlate(key);
    out_<<result;
}

void ConsoleView::createSecurityAccount() {
    auto user=users_.currentUser();
    if(!user || !user->canIssueFines()) {
        out_<<"Error: administrator login required.\n";
        return;
    }
    const std::string name=ask("Security officer full name");
    const std::string email=ask("Email");
    const std::string phone=ask("Phone number");
    const std::string password=ask("Password (min 6 characters)");
    const std::string employeeId=ask("Employee ID");
    const std::string department=ask("Department");
    Result r=users_.registerSecurity(name,email,phone,password,employeeId,department);
    out_<<(r?"OK: ":"Error: ")<<r.message<<"\n";
}
