#include "TestFramework.h"
#include <filesystem>
#include <string>
#include "../src/models/ParkingLot.h"
#include "../src/controllers/ParkingController.h"
#include "../src/controllers/ViolationController.h"
#include "../src/controllers/RecordsController.h"
#include "../src/controllers/GateController.h"
#include "../src/storage/CsvUserRepository.h"
#include "../src/storage/CsvVehicleRepository.h"
#include "../src/storage/CsvPermitRepository.h"
#include "../src/storage/CsvVisitorRepository.h"
#include "../src/controllers/UserController.h"
#include "../src/controllers/VehicleController.h"
#include "../src/controllers/PermitController.h"
#include "../src/controllers/VisitorController.h"

static std::string testDir() {
    std::string p="test_data_phase3";
    std::filesystem::create_directories(p);
    for(const auto& e:std::filesystem::directory_iterator(p))
        if(e.is_regular_file()) std::filesystem::remove(e.path());
    return p;
}
TEST(P3_ParkingLot_AssignsAndReleasesSpaces) {
    ParkingLot lot("L1","Test Lot",2);
    CHECK_EQ(lot.getAvailableCount(),2);
    std::string space;
    CHECK(lot.assign("ABC123",space));
    CHECK_EQ(lot.getAvailableCount(),1);
    CHECK(!lot.assign("ABC123",space));
    CHECK(lot.assign("XYZ789",space));
    CHECK_EQ(lot.getAvailableCount(),0);
    CHECK(!lot.assign("THIRD1",space));
    CHECK(lot.releaseByPlate("ABC123"));
    CHECK_EQ(lot.getAvailableCount(),1);
}
TEST(P3_ParkingController_PersistsOccupancy) {
    std::string d=testDir();
    {
      ParkingController p(d+"/parking.csv",2);
      CHECK(p.park("ABC-123").success);
      CHECK_EQ(p.getAvailableCount(),1);
      CHECK(!p.park("ABC123").success);
    }
    ParkingController loaded(d+"/parking.csv",2);
    CHECK_EQ(loaded.getAvailableCount(),1);
    CHECK(loaded.isParked("ABC123"));
    CHECK(loaded.leave("ABC123").success);
    CHECK_EQ(loaded.getAvailableCount(),2);
}
TEST(P4_ViolationAndFine_WorkAndPersist) {
    std::string d=testDir();
    std::string violationId, fineId;
    {
      ViolationController c(d+"/violations.csv",d+"/fines.csv");
      CHECK(!c.recordViolation("abc123","Bad date","2026-02-30","10:30").success);
      CHECK(!c.recordViolation("abc123","Bad time","2026-12-16","25:61").success);
      CHECK(c.recordViolation("abc-123","Unauthorized parking","2026-12-16","10:30","No permit").success);
      CHECK_EQ(c.allViolations().size(),size_t(1));
      violationId=c.allViolations()[0].getId();
      CHECK(c.issueFine(violationId,500.0).success);
      CHECK(!c.issueFine(violationId,500.0).success);
      fineId=c.allFines()[0].getId();
      CHECK(c.payFine(fineId,"2026-12-16").success);
      CHECK(!c.payFine(fineId,"2026-12-16").success);
    }
    ViolationController loaded(d+"/violations.csv",d+"/fines.csv");
    CHECK_EQ(loaded.allViolations().size(),size_t(1));
    CHECK_EQ(loaded.allFines().size(),size_t(1));
    CHECK(loaded.allFines()[0].isPaid());
    CHECK_EQ(loaded.violationsByPlate("ABC123").size(),size_t(1));
}
TEST(P3_Gate_DeniesUnregisteredOrUnauthorizedAndAllowsActivePermit) {
    std::string d=testDir();
    CsvUserRepository users(d+"/users.csv");
    CsvVehicleRepository vehicles(d+"/vehicles.csv");
    CsvPermitRepository permits(d+"/permits.csv");
    CsvVisitorRepository visitors(d+"/visitors.csv");
    UserController uc(users); VehicleController vc(vehicles);
    PermitController pc(permits,vehicles); VisitorController vsc(visitors);
    ParkingController parking(d+"/parking.csv",3);
    ViolationController violationController(d+"/violations.csv",d+"/fines.csv");
    GateController gate(vehicles,pc,vsc,parking,&violationController,d+"/gate_access.csv");
    CHECK(!gate.enter("NOPE123").success);
    CHECK(uc.registerStudent("Test Student","student@uni.edu","01012345678","secret1","S001").success);
    CHECK(uc.login("student@uni.edu","secret1").success);
    auto u=uc.currentUser();
    VehicleRegistrationRequest req; req.plateNumber="ABC123";req.make="Toyota";req.model="Corolla";req.color="Blue";
    CHECK(vc.registerVehicle(*u,req).success);
    CHECK(!gate.enter("ABC123").success); // registered, but no authorization
    CHECK_EQ(violationController.violationsByPlate("ABC123").size(),size_t(1));
    CHECK(pc.requestPermit(*u,"V001").success);
    CHECK(uc.registerAdministrator("Admin","admin@uni.edu","0100000000","admin123","E001","Parking").success);
    uc.logout(); CHECK(uc.login("admin@uni.edu","admin123").success);
    auto admin=uc.currentUser();
    CHECK(pc.approvePermit(*admin,pc.getLastId(),"2027-01-31").success);
    uc.logout(); CHECK(uc.login("student@uni.edu","secret1").success);u=uc.currentUser();
    CHECK(pc.payAndIssue(*u,"PRM-001",true).success);
    CHECK(gate.enter("ABC123").success);
    CHECK_EQ(parking.getAvailableCount(),2);
    CHECK(!gate.enter("ABC123").success);
    CHECK(gate.exit("ABC123").success);
    CHECK_EQ(parking.getAvailableCount(),3);
    CHECK_EQ(gate.accessRecords().size(),size_t(5)); // unregistered, unauthorized, allowed, duplicate, exit

    // Visitor vehicles can enter using an approved visitor authorization
    // even if they are not in the university user's registered-vehicle list.
    CHECK(uc.registerStaff("Host Staff","host@uni.edu","01099999999","secret2","E002","Faculty").success);
    uc.logout(); CHECK(uc.login("host@uni.edu","secret2").success);
    auto host=uc.currentUser();
    CHECK(vsc.registerVisitor(*host,"Guest","VIS999","2026-12-16","2026-12-17").success);
    CHECK(gate.enter("VIS999").success);
    CHECK(gate.exit("VIS999").success);
    CHECK_EQ(gate.accessRecords().size(),size_t(7));
    GateController reloadedGate(vehicles,pc,vsc,parking,&violationController,d+"/gate_access.csv");
    CHECK_EQ(reloadedGate.accessRecords().size(),size_t(7));

    // Security is a separate UniversityStaff role: may record violations,
    // but cannot approve permits or issue fines.
    CHECK(uc.registerSecurity("Security Officer","security@uni.edu","01011112222","secure1","E003","Campus Security").success);
    uc.logout(); CHECK(uc.login("security@uni.edu","secure1").success);
    auto security=uc.currentUser();
    CHECK(security->canRecordViolations());
    CHECK(!security->canApprovePermits());
    CHECK(!security->canIssueFines());
    CsvUserRepository reloadedUsers(d+"/users.csv");
    auto savedSecurity=reloadedUsers.findByEmail("security@uni.edu");
    CHECK(savedSecurity!=nullptr);
    CHECK_EQ(savedSecurity->getRole(),std::string("Security"));

    // AT-08 and AT-11: issue a fine for the recorded violation and search by plate/ID.
    auto vio=violationController.violationsByPlate("ABC123");
    CHECK_EQ(vio.size(),size_t(1));
    CHECK(violationController.issueFine(vio[0].getId(),250.0).success);
    RecordsController records(vehicles,permits,visitors,violationController);
    CHECK(records.searchByPlate("ABC123").find("VIOLATION")!=std::string::npos);
    CHECK(records.searchByPlate("ABC123").find("FINE")!=std::string::npos);
    CHECK(records.searchById("V001").find("VEHICLE")!=std::string::npos);
    CHECK(records.searchById(vio[0].getId()).find("VIOLATION")!=std::string::npos);
}
int main() { return runAllTests(); }

#include <sstream>
#include "../src/views/ConsoleView.h"
TEST(P4_SecurityCanRecordViolationThroughConsoleMenu) {
    std::string d=testDir();
    CsvUserRepository users(d+"/users.csv");
    CsvVehicleRepository vehicles(d+"/vehicles.csv");
    CsvPermitRepository permits(d+"/permits.csv");
    CsvVisitorRepository visitors(d+"/visitors.csv");
    UserController uc(users); VehicleController vc(vehicles);
    PermitController pc(permits,vehicles); VisitorController vsc(visitors);
    ParkingController parking(d+"/parking.csv",2);
    ViolationController violationController(d+"/violations.csv",d+"/fines.csv");
    GateController gate(vehicles,pc,vsc,parking,&violationController,d+"/gate_access.csv");
    RecordsController records(vehicles,permits,visitors,violationController);
    CHECK(uc.registerSecurity("Officer","officer@uni.edu","01011112222","secure1","E009","Security").success);
    CHECK(uc.login("officer@uni.edu","secure1").success);
    std::istringstream input("14\nABC123\nUnauthorized parking\n2026-12-16\n10:30\nSecurity patrol\n0\n");
    std::ostringstream output;
    ConsoleView view(uc,vc,pc,vsc,gate,parking,violationController,records,input,output);
    view.run();
    CHECK_EQ(violationController.violationsByPlate("ABC123").size(),size_t(1));
    CHECK(output.str().find("recorded")!=std::string::npos);
}

TEST(P3_ExpiredVisitorAuthorization_IsDeniedAtGate) {
    std::string d=testDir();
    CsvUserRepository users(d+"/users.csv");
    CsvVehicleRepository vehicles(d+"/vehicles.csv");
    CsvPermitRepository permits(d+"/permits.csv");
    CsvVisitorRepository visitors(d+"/visitors.csv");
    UserController uc(users); VehicleController vc(vehicles);
    PermitController pc(permits,vehicles); VisitorController vsc(visitors);
    CHECK(uc.registerStaff("Host","host@uni.edu","01099999999","secret2","E002","Faculty").success);
    CHECK(uc.login("host@uni.edu","secret2").success);
    auto host=uc.currentUser();
    vsc.setToday("2026-12-01");
    CHECK(vsc.registerVisitor(*host,"Old Guest","OLD123","2026-12-01","2026-12-02").success);
    vsc.setToday("2026-12-16");
    ParkingController parking(d+"/parking.csv",2);
    ViolationController violations(d+"/violations.csv",d+"/fines.csv");
    GateController gate(vehicles,pc,vsc,parking,&violations,d+"/gate_access.csv");
    CHECK(!gate.enter("OLD123").success);
    CHECK_EQ(parking.getAvailableCount(),2);
    CHECK_EQ(violations.violationsByPlate("OLD123").size(),size_t(1));
}
