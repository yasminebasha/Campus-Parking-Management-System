// Automated tests for Person 2's part: permits and visitors.
// AT-03 (permit), AT-05 and AT-06 (visitors) come from the Acceptance Tests Plan.
#include <cstdio>
#include <memory>
#include <string>

#include "TestFramework.h"
#include "../src/controllers/PermitController.h"
#include "../src/controllers/UserController.h"
#include "../src/controllers/VehicleController.h"
#include "../src/controllers/VisitorController.h"
#include "../src/storage/CsvPermitRepository.h"
#include "../src/storage/CsvUserRepository.h"
#include "../src/storage/CsvVehicleRepository.h"
#include "../src/storage/CsvVisitorRepository.h"

namespace {

// Uses a fresh set of csv files in /tmp for each test and deletes them afterwards.
class World {
public:
    World(const std::string& name)
        : prefix_("/tmp/p2test_" + name + "_"),
          users(prefix_ + "users.csv"), vehicles(prefix_ + "vehicles.csv"),
          permitRepo(prefix_ + "permits.csv"), visitorRepo(prefix_ + "visitors.csv"),
          userCtl(users), vehicleCtl(vehicles),
          permitCtl(permitRepo, vehicles), visitorCtl(visitorRepo) {}
    ~World() { cleanup(); }

    void cleanup() {
        std::remove((prefix_ + "users.csv").c_str());
        std::remove((prefix_ + "vehicles.csv").c_str());
        std::remove((prefix_ + "permits.csv").c_str());
        std::remove((prefix_ + "visitors.csv").c_str());
    }

    std::shared_ptr<User> student() {
        userCtl.registerStudent("Dareen Khairy", "dareen@uni.edu", "0100000000", "secret123", "20255079");
        userCtl.login("dareen@uni.edu", "secret123");
        return userCtl.currentUser();
    }
    std::shared_ptr<User> staff() {
        userCtl.registerStaff("Sara Ali", "sara@uni.edu", "0100000001", "secret123", "E100", "IT");
        userCtl.login("sara@uni.edu", "secret123");
        return userCtl.currentUser();
    }
    std::shared_ptr<User> admin() {
        userCtl.registerAdministrator("Parking Admin", "admin@uni.edu", "0100000002", "secret123", "E1", "Office");
        userCtl.login("admin@uni.edu", "secret123");
        return userCtl.currentUser();
    }
    // registers a vehicle for the user and returns its id
    std::string addVehicle(const User& u, const std::string& plate) {
        VehicleRegistrationRequest req = {plate, "Toyota", "Corolla", "White", "doc.pdf"};
        vehicleCtl.registerVehicle(u, req);
        std::vector<Vehicle> list = vehicleCtl.getVehiclesOf(u);
        return list[list.size() - 1].getVehicleId();
    }
    // request + approve + pay: gives back the permit id
    std::string issuePermit(const User& owner, const User& adm, const std::string& vehicleId,
                            const std::string& expiry) {
        permitCtl.requestPermit(owner, vehicleId);
        std::string id = permitCtl.getLastId();
        permitCtl.approvePermit(adm, id, expiry);
        permitCtl.payAndIssue(owner, id, true);
        return id;
    }

    std::string prefix_;
    CsvUserRepository users;
    CsvVehicleRepository vehicles;
    CsvPermitRepository permitRepo;
    CsvVisitorRepository visitorRepo;
    UserController userCtl;
    VehicleController vehicleCtl;
    PermitController permitCtl;
    VisitorController visitorCtl;
};

}  // namespace

// ---------------- AT-03: request, approve, pay, permit issued ----------------

TEST(AT03_PermitRequestApprovePayIssue) {
    World w("at03");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC 123");
    std::shared_ptr<User> admin = w.admin();

    w.permitCtl.setToday("2026-12-01");
    Result r = w.permitCtl.requestPermit(*student, vid);
    CHECK(r.success);
    std::string id = w.permitCtl.getLastId();
    CHECK_EQ(id, std::string("PRM-001"));
    CHECK(!w.permitCtl.hasValidPermit("ABC123"));  // not issued yet

    CHECK(w.permitCtl.pendingRequests(*admin).size() == 1);
    CHECK(w.permitCtl.approvePermit(*admin, id, "2027-06-30").success);
    CHECK(!w.permitCtl.hasValidPermit("ABC123"));  // approved but not paid

    CHECK(w.permitCtl.payAndIssue(*student, id, true).success);
    CHECK(w.permitCtl.hasValidPermit("abc-123"));  // plate is normalized
    CHECK_EQ(w.permitCtl.permitsOf(*student)[0].getStatus(), std::string("issued"));
    CHECK_EQ(w.permitCtl.permitsOf(*student)[0].getExpiryDate(), std::string("2027-06-30"));
}

TEST(Permit_RejectedNeverValid) {
    World w("reject");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC123");
    std::shared_ptr<User> admin = w.admin();
    w.permitCtl.requestPermit(*student, vid);
    std::string id = w.permitCtl.getLastId();
    CHECK(w.permitCtl.rejectPermit(*admin, id).success);
    CHECK(!w.permitCtl.payAndIssue(*student, id, true).success);
    CHECK(!w.permitCtl.hasValidPermit("ABC123"));
    CHECK(w.permitCtl.pendingRequests(*admin).empty());
}

TEST(Permit_OnlyAdministratorDecides) {
    World w("roles");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC123");
    w.permitCtl.requestPermit(*student, vid);
    std::string id = w.permitCtl.getLastId();
    CHECK(!w.permitCtl.approvePermit(*student, id, "2027-06-30").success);
    CHECK(!w.permitCtl.rejectPermit(*student, id).success);
    CHECK(w.permitCtl.pendingRequests(*student).empty());
}

TEST(Permit_FailedPaymentDoesNotIssue) {
    World w("pay");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC123");
    std::shared_ptr<User> admin = w.admin();
    w.permitCtl.requestPermit(*student, vid);
    std::string id = w.permitCtl.getLastId();
    w.permitCtl.approvePermit(*admin, id, "2027-06-30");
    CHECK(!w.permitCtl.payAndIssue(*student, id, false).success);
    CHECK(!w.permitCtl.hasValidPermit("ABC123"));
    CHECK(w.permitCtl.payAndIssue(*student, id, true).success);  // can retry
    CHECK(w.permitCtl.hasValidPermit("ABC123"));
}

TEST(Permit_RequestRules) {
    World w("rules");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC123");
    CHECK(!w.permitCtl.requestPermit(*student, "V999").success);  // not my vehicle
    CHECK(w.permitCtl.requestPermit(*student, vid).success);
    CHECK(!w.permitCtl.requestPermit(*student, vid).success);        // already has one
    w.userCtl.logout();
    CHECK(!w.permitCtl.requestPermit(*student, vid).success);        // logged out
}

TEST(Permit_ExpiryDateValidated) {
    World w("dates");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC123");
    std::shared_ptr<User> admin = w.admin();
    w.permitCtl.setToday("2026-12-01");
    w.permitCtl.requestPermit(*student, vid);
    std::string id = w.permitCtl.getLastId();
    CHECK(!w.permitCtl.approvePermit(*admin, id, "2026-11-30").success);  // in the past
    CHECK(!w.permitCtl.approvePermit(*admin, id, "30/06/2027").success);  // wrong format
    CHECK(!w.permitCtl.approvePermit(*admin, id, "2027-13-01").success);  // no month 13
    CHECK(w.permitCtl.approvePermit(*admin, id, "2027-06-30").success);
}

TEST(Permit_ExpiresAfterExpiryDate) {
    World w("expire");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC123");
    std::shared_ptr<User> admin = w.admin();
    w.permitCtl.setToday("2026-12-01");
    w.issuePermit(*student, *admin, vid, "2026-12-31");
    CHECK(w.permitCtl.hasValidPermit("ABC123"));
    w.permitCtl.setToday("2026-12-31");
    CHECK(w.permitCtl.hasValidPermit("ABC123"));    // last day still valid
    w.permitCtl.setToday("2027-01-01");
    CHECK(!w.permitCtl.hasValidPermit("ABC123"));
    CHECK_EQ(w.permitCtl.expireDuePermits(), 1);
    CHECK_EQ(w.permitCtl.permitsOf(*student)[0].getStatus(), std::string("expired"));
    CHECK(w.permitCtl.requestPermit(*student, vid).success);  // may request a new one
}

TEST(Permit_UnknownPlateHasNoPermit) {
    World w("unknown");
    CHECK(!w.permitCtl.hasValidPermit("ZZZ999"));
}

// ---------------- AT-05 / AT-06: visitors ----------------

TEST(AT05_StaffRegistersVisitor) {
    World w("at05");
    std::shared_ptr<User> staff = w.staff();
    w.visitorCtl.setToday("2026-12-01");
    Result r = w.visitorCtl.registerVisitor(*staff, "  Omar Hassan ", "xyz-789", "2026-12-02", "2026-12-04");
    CHECK(r.success);
    CHECK_EQ(w.visitorCtl.getLastId(), std::string("VIS-001"));
    CHECK(!w.visitorCtl.isAuthorized("XYZ789"));       // visit has not started
    w.visitorCtl.setToday("2026-12-03");
    CHECK(w.visitorCtl.isAuthorized("xyz 789"));
    CHECK_EQ(w.visitorCtl.listAll()[0].getVisitorName(), std::string("Omar Hassan"));
}

TEST(AT06_VisitorAuthorizationEnds) {
    World w("at06");
    std::shared_ptr<User> staff = w.staff();
    w.visitorCtl.setToday("2026-12-01");
    w.visitorCtl.registerVisitor(*staff, "Omar", "XYZ789", "2026-12-01", "2026-12-02");
    CHECK(w.visitorCtl.isAuthorized("XYZ789"));
    w.visitorCtl.setToday("2026-12-02");
    CHECK(w.visitorCtl.isAuthorized("XYZ789"));        // last day
    w.visitorCtl.setToday("2026-12-03");
    CHECK(!w.visitorCtl.isAuthorized("XYZ789"));       // over
}

TEST(Visitor_Validation) {
    World w("vval");
    std::shared_ptr<User> staff = w.staff();
    w.visitorCtl.setToday("2026-12-01");
    CHECK(!w.visitorCtl.registerVisitor(*staff, "", "XYZ789", "2026-12-01", "2026-12-02").success);
    CHECK(!w.visitorCtl.registerVisitor(*staff, "Omar", "!", "2026-12-01", "2026-12-02").success);
    CHECK(!w.visitorCtl.registerVisitor(*staff, "Omar", "XYZ789", "bad", "2026-12-02").success);
    CHECK(!w.visitorCtl.registerVisitor(*staff, "Omar", "XYZ789", "2026-12-05", "2026-12-02").success);
    CHECK(!w.visitorCtl.registerVisitor(*staff, "Omar", "XYZ789", "2026-11-01", "2026-11-02").success);
    CHECK(w.visitorCtl.listAll().empty());
}

TEST(Visitor_StudentCannotRegister) {
    World w("vstud");
    std::shared_ptr<User> student = w.student();
    CHECK(!w.visitorCtl.registerVisitor(*student, "Omar", "XYZ789", "2026-12-01", "2026-12-02").success);
}

TEST(Visitor_CancelStopsAccess) {
    World w("vcancel");
    std::shared_ptr<User> staff = w.staff();
    w.visitorCtl.setToday("2026-12-01");
    w.visitorCtl.registerVisitor(*staff, "Omar", "XYZ789", "2026-12-01", "2026-12-05");
    CHECK(w.visitorCtl.isAuthorized("XYZ789"));
    CHECK(w.visitorCtl.cancel(*staff, "VIS-001").success);
    CHECK(!w.visitorCtl.isAuthorized("XYZ789"));
    CHECK(!w.visitorCtl.cancel(*staff, "VIS-099").success);
}

// ---------------- Storage: data survives a restart ----------------

TEST(Storage_PermitsAndVisitorsSurviveRestart) {
    World w("restart");
    std::shared_ptr<User> student = w.student();
    std::string vid = w.addVehicle(*student, "ABC123");
    std::shared_ptr<User> admin = w.admin();
    std::shared_ptr<User> staff = w.staff();
    w.permitCtl.setToday("2026-12-01");
    w.visitorCtl.setToday("2026-12-01");
    w.issuePermit(*student, *admin, vid, "2027-06-30");
    w.visitorCtl.registerVisitor(*staff, "Omar", "XYZ789", "2026-12-01", "2026-12-05");

    // open the same files again, like restarting the program
    CsvUserRepository users2(w.prefix_ + "users.csv");
    CsvVehicleRepository vehicles2(w.prefix_ + "vehicles.csv");
    CsvPermitRepository permits2(w.prefix_ + "permits.csv");
    CsvVisitorRepository visitors2(w.prefix_ + "visitors.csv");
    PermitController permitCtl2(permits2, vehicles2);
    VisitorController visitorCtl2(visitors2);
    permitCtl2.setToday("2026-12-01");
    visitorCtl2.setToday("2026-12-01");
    CHECK(permitCtl2.hasValidPermit("ABC123"));
    CHECK(visitorCtl2.isAuthorized("XYZ789"));
    CHECK_EQ(permits2.nextId(), std::string("PRM-002"));

    // the administrator role is remembered after a restart
    UserController userCtl2(users2);
    CHECK(userCtl2.login("admin@uni.edu", "secret123").success);
    CHECK(userCtl2.currentUser()->canApprovePermits());
}
