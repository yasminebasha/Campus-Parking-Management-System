// Automated tests for Person 1's part: users, vehicle registration, storage.
// AT-01 and AT-02 come straight from the Acceptance Tests Plan (Section 10).
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <type_traits>

#include "TestFramework.h"
#include "../src/common/Validation.h"
#include "../src/controllers/UserController.h"
#include "../src/controllers/VehicleController.h"
#include "../src/models/Staff.h"
#include "../src/models/Student.h"
#include "../src/storage/CsvFile.h"
#include "../src/storage/CsvUserRepository.h"
#include "../src/storage/CsvVehicleRepository.h"
#include "../src/storage/DataStore.h"

namespace fs = std::filesystem;

// Each test gets its own empty folder so tests never affect each other
// or the real data/ folder.
struct TempDir {
    fs::path path;
    explicit TempDir(const std::string& name) {
        path = fs::temp_directory_path() / ("campus_parking_test_" + name);
        fs::remove_all(path);
        fs::create_directories(path);
    }
    ~TempDir() { fs::remove_all(path); }
    std::string file(const std::string& f) const { return (path / f).string(); }
};

// Creates a logged-in student using the real controller.
static std::shared_ptr<User> loginStudent(UserController& uc, const std::string& email = "dareen@uni.edu") {
    uc.registerStudent("Dareen Khairy", email, "0100000000", "secret123", "20255079");
    uc.login(email, "secret123");
    return uc.currentUser();
}

static VehicleRegistrationRequest request(const std::string& plate) {
    return {plate, "Toyota", "Corolla", "White", "reg_doc.pdf"};
}

// ---------------- Acceptance tests from Section 10 ----------------

TEST(AT01_RegisterVehicle_SavesAndConfirms) {
    TempDir dir("at01");
    CsvUserRepository users(dir.file("users.csv"));
    CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
    UserController uc(users);
    VehicleController vc(vehicles);

    auto user = loginStudent(uc);
    auto result = vc.registerVehicle(*user, request("ABC 123"));

    CHECK(result.success);
    CHECK(result.vehicle.has_value());
    CHECK_EQ(result.vehicle->getPlateNumber(), std::string("ABC123"));
    CHECK_EQ(result.vehicle->getOwnerId(), user->getUserId());
    CHECK(!result.message.empty());                 // confirmation message
    CHECK(vehicles.plateExists("ABC123"));           // saved
}

TEST(AT02_DuplicatePlate_IsRejected) {
    TempDir dir("at02");
    CsvUserRepository users(dir.file("users.csv"));
    CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
    UserController uc(users);
    VehicleController vc(vehicles);

    auto user = loginStudent(uc);
    CHECK(vc.registerVehicle(*user, request("ABC123")).success);
    auto second = vc.registerVehicle(*user, request("ABC123"));

    CHECK(!second.success);
    CHECK(second.message.find("already registered") != std::string::npos);
    CHECK_EQ(vehicles.all().size(), size_t(1));      // nothing extra saved
}

// ---------------- Extra tests for Person 1's responsibilities ----------------

TEST(DuplicatePlate_IgnoresCaseSpacesAndHyphens) {
    TempDir dir("dup_norm");
    CsvUserRepository users(dir.file("users.csv"));
    CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
    UserController uc(users);
    VehicleController vc(vehicles);
    auto user = loginStudent(uc);

    CHECK(vc.registerVehicle(*user, request("abc 123")).success);
    CHECK(!vc.registerVehicle(*user, request("ABC-123")).success);
    CHECK(!vc.registerVehicle(*user, request(" Abc123 ")).success);
}

TEST(DuplicatePlate_RejectedAcrossDifferentOwners) {
    TempDir dir("dup_owner");
    CsvUserRepository users(dir.file("users.csv"));
    CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
    UserController uc(users);
    VehicleController vc(vehicles);

    auto student = loginStudent(uc, "a@uni.edu");
    uc.registerStaff("Judy Afify", "b@uni.edu", "0111", "secret123", "E77", "CS");
    uc.login("b@uni.edu", "secret123");
    auto staff = uc.currentUser();

    CHECK(vc.registerVehicle(*student, request("XYZ 999")).success);
    CHECK(!vc.registerVehicle(*staff, request("XYZ999")).success);
}

TEST(Repository_RefusesDuplicatePlateEvenWithoutControllerCheck) {
    TempDir dir("repo_dup");
    CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
    Vehicle a("V001", "AAA111", "Kia", "Rio", "Red", "U001", "", "2026-12-12");
    Vehicle b("V002", "aaa-111", "Kia", "Rio", "Red", "U002", "", "2026-12-12");
    CHECK(vehicles.add(a));
    CHECK(!vehicles.add(b));
}

TEST(Registration_RequiresLogin) {
    TempDir dir("nologin");
    CsvUserRepository users(dir.file("users.csv"));
    CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
    UserController uc(users);
    VehicleController vc(vehicles);

    uc.registerStudent("Retal Omar", "r@uni.edu", "0122", "secret123", "20255082");
    auto user = users.findByEmail("r@uni.edu");   // exists but never logged in
    auto result = vc.registerVehicle(*user, request("LOG 111"));

    CHECK(!result.success);
    CHECK(vehicles.all().empty());
}

TEST(Registration_RejectsInvalidInput) {
    TempDir dir("invalid");
    CsvUserRepository users(dir.file("users.csv"));
    CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
    UserController uc(users);
    VehicleController vc(vehicles);
    auto user = loginStudent(uc);

    CHECK(!vc.registerVehicle(*user, {"", "Kia", "Rio", "", ""}).success);          // no plate
    CHECK(!vc.registerVehicle(*user, {"A", "Kia", "Rio", "", ""}).success);         // too short
    CHECK(!vc.registerVehicle(*user, {"AB#12", "Kia", "Rio", "", ""}).success);     // bad char
    CHECK(!vc.registerVehicle(*user, {"ABC123", "", "Rio", "", ""}).success);       // no make
    CHECK(!vc.registerVehicle(*user, {"ABC123", "Kia", "  ", "", ""}).success);     // no model
    CHECK(vehicles.all().empty());
}

TEST(Persistence_DataSurvivesRestart) {
    TempDir dir("persist");
    {
        CsvUserRepository users(dir.file("users.csv"));
        CsvVehicleRepository vehicles(dir.file("vehicles.csv"));
        UserController uc(users);
        VehicleController vc(vehicles);
        auto user = loginStudent(uc);
        CHECK(vc.registerVehicle(*user, {"SAV 321", "Honda", "Civic, Sport", "Blue", ""}).success);
    }
    // "Restart": brand-new repositories read the same files.
    CsvUserRepository users2(dir.file("users.csv"));
    CsvVehicleRepository vehicles2(dir.file("vehicles.csv"));
    UserController uc2(users2);
    VehicleController vc2(vehicles2);

    CHECK(uc2.login("dareen@uni.edu", "secret123").success);
    auto found = vc2.findByPlate("sav-321");
    CHECK(found.has_value());
    CHECK_EQ(found->getModel(), std::string("Civic, Sport"));   // comma survived CSV
    CHECK(!vc2.registerVehicle(*uc2.currentUser(), request("SAV321")).success);
    CHECK_EQ(vehicles2.nextId(), std::string("V002"));
}

TEST(Inheritance_AndPolymorphism_OfUsers) {
    std::vector<std::shared_ptr<User>> people;
    people.push_back(std::make_shared<Student>("U001", "S", "s@u.edu", "1", User::hashPassword("p"), "2025"));
    people.push_back(std::make_shared<Staff>("U002", "T", "t@u.edu", "2", User::hashPassword("p"), "E1", "Math"));

    CHECK_EQ(people[0]->getRole(), std::string("Student"));
    CHECK_EQ(people[1]->getRole(), std::string("Staff"));
    CHECK_EQ(people[0]->getInstitutionalId(), std::string("2025"));
    CHECK_EQ(people[1]->getInstitutionalId(), std::string("E1"));
    CHECK(people[1]->viewProfile().find("Staff") != std::string::npos);
    CHECK(dynamic_cast<Staff*>(people[1].get()) != nullptr);
}

TEST(Login_WrongPasswordFails_AndLogoutWorks) {
    TempDir dir("login");
    CsvUserRepository users(dir.file("users.csv"));
    UserController uc(users);
    uc.registerStudent("Yasmine", "y@uni.edu", "0133", "secret123", "20255085");

    CHECK(!uc.login("y@uni.edu", "wrong").success);
    CHECK(uc.currentUser() == nullptr);
    CHECK(uc.login("Y@UNI.EDU", "secret123").success);   // email is case-insensitive
    CHECK(uc.currentUser()->isLoggedIn());
    uc.logout();
    CHECK(uc.currentUser() == nullptr);
}

TEST(Accounts_RejectDuplicateEmailAndBadInput) {
    TempDir dir("accounts");
    CsvUserRepository users(dir.file("users.csv"));
    UserController uc(users);

    CHECK(uc.registerStudent("A", "a@uni.edu", "1", "secret123", "1").success);
    CHECK(!uc.registerStudent("B", "A@uni.edu", "2", "secret123", "2").success);   // duplicate email
    CHECK(!uc.registerStudent("C", "not-an-email", "3", "secret123", "3").success);
    CHECK(!uc.registerStudent("D", "d@uni.edu", "4", "123", "4").success);          // short password
    CHECK(!uc.registerStudent("", "e@uni.edu", "5", "secret123", "5").success);     // no name
    CHECK_EQ(users.all().size(), size_t(1));
}

TEST(Passwords_AreNotStoredInPlainText) {
    TempDir dir("hash");
    {
        CsvUserRepository users(dir.file("users.csv"));
        UserController uc(users);
        uc.registerStudent("A", "a@uni.edu", "1", "mySecretPw", "1");
    }
    std::ifstream in(dir.file("users.csv"));
    std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    CHECK(content.find("mySecretPw") == std::string::npos);
}

TEST(CsvFile_RoundTripsQuotesAndCommas) {
    csv::Row row = {"plain", "with,comma", "with \"quote\"", ""};
    CHECK(csv::parseRow(csv::joinRow(row)) == row);
}


// ================= OOP concept tests (course requirements) =================

// ---- Three types of constructors: default, parameterized, copy ----
TEST(Constructors_Vehicle_Default_Parameterized_Copy) {
    Vehicle empty;                                                   // default
    CHECK(empty.getPlateNumber().empty());
    CHECK(empty.getVehicleId().empty());

    Vehicle car("V001", "abc 123", "Toyota", "Corolla", "White", "U001", "doc.pdf", "2026-12-12");  // parameterized
    CHECK_EQ(car.getPlateNumber(), std::string("ABC123"));
    CHECK_EQ(car.getMake(), std::string("Toyota"));

    Vehicle copy(car);                                               // copy
    CHECK_EQ(copy.getVehicleId(), std::string("V001"));
    CHECK_EQ(copy.getOwnerId(), std::string("U001"));
    copy.updateDetails("Kia", "Rio");                                // copy is independent
    CHECK_EQ(car.getMake(), std::string("Toyota"));
}

TEST(Constructors_Student_And_Staff_Default_Parameterized_Copy) {
    Student s0;                                                      // default
    CHECK(s0.getUserId().empty());
    CHECK(!s0.isLoggedIn());

    Student s1("U001", "Dareen", "d@u.edu", "01", User::hashPassword("pw"), "2025");  // parameterized
    CHECK(s1.login("pw"));
    Student s2(s1);                                                  // copy
    CHECK_EQ(s2.getStudentId(), std::string("2025"));
    CHECK(s1.isLoggedIn());
    CHECK(!s2.isLoggedIn());                                         // a copy never starts logged in
    s0 = s1;                                                         // copy assignment
    CHECK_EQ(s0.getFullName(), std::string("Dareen"));
    CHECK(!s0.isLoggedIn());

    Staff t0;                                                        // default
    CHECK(t0.getEmployeeId().empty());
    Staff t1("U002", "Judy", "j@u.edu", "02", User::hashPassword("pw"), "E7", "CS");   // parameterized
    Staff t2(t1);                                                    // copy
    CHECK_EQ(t2.getDepartment(), std::string("CS"));
    CHECK_EQ(t2.getEmployeeId(), std::string("E7"));
}

// ---- Inheritance, abstract classes, virtual functions, polymorphism ----
TEST(Inheritance_And_AbstractClasses) {
    static_assert(std::is_base_of<User, Student>::value, "Student must inherit User");
    static_assert(std::is_base_of<User, Staff>::value, "Staff must inherit User");
    static_assert(std::is_abstract<User>::value, "User must be abstract");
    static_assert(std::is_abstract<IVehicleRepository>::value, "interface must be abstract");
    static_assert(std::is_abstract<IUserRepository>::value, "interface must be abstract");
    static_assert(!std::is_abstract<Student>::value, "Student is a concrete class");
    static_assert(std::has_virtual_destructor<User>::value, "User needs a virtual destructor");
    CHECK(true);
}

TEST(Polymorphism_VirtualFunctionsPickTheRightSubclass) {
    std::vector<std::shared_ptr<User>> people;
    people.push_back(std::make_shared<Student>("U001", "Sara", "s@u.edu", "1", User::hashPassword("p"), "2025"));
    people.push_back(std::make_shared<Staff>("U002", "Omar", "o@u.edu", "2", User::hashPassword("p"), "E1", "Math"));

    // Same call through User*, different behaviour per real type.
    CHECK_EQ(people[0]->getRole(), std::string("Student"));
    CHECK_EQ(people[1]->getRole(), std::string("Staff"));
    CHECK_EQ(people[0]->getTypeTag(), std::string("STUDENT"));
    CHECK_EQ(people[1]->getTypeTag(), std::string("STAFF"));
    CHECK(people[0]->viewProfile().find("Dept") == std::string::npos);   // base version
    CHECK(people[1]->viewProfile().find("Dept    : Math") != std::string::npos);  // Staff override
    CHECK_EQ(people[1]->extraFields().size(), size_t(2));
}

TEST(Polymorphism_RepositoryUsedThroughAbstractInterface) {
    TempDir dir("iface");
    CsvVehicleRepository concrete(dir.file("vehicles.csv"));
    IVehicleRepository& repo = concrete;       // controllers only see the interface
    CHECK(repo.add(Vehicle("V001", "AB 12", "Kia", "Rio", "Red", "U001", "", "2026-12-12")));
    CHECK(repo.plateExists("ab-12"));
    CHECK(!repo.add(Vehicle("V002", "AB12", "Kia", "Rio", "Red", "U002", "", "2026-12-12")));
}

// ---- Operator overloading ----
TEST(Operators_Vehicle_EqualityOrderingAndStream) {
    Vehicle a("V001", "abc 123", "Toyota", "Corolla", "White", "U001", "", "2026-12-12");
    Vehicle b("V002", "ABC-123", "Kia", "Rio", "Red", "U002", "", "2026-12-13");
    Vehicle c("V003", "ZZZ 999", "Kia", "Rio", "Red", "U002", "", "2026-12-13");

    CHECK(a == b);          // same plate => same vehicle
    CHECK(a != c);
    CHECK(a < c);
    CHECK(!(c < a));

    std::ostringstream out;
    out << a;
    CHECK_EQ(out.str(), std::string("V001  ABC123  Toyota Corolla  White  registered 2026-12-12"));
}

TEST(Operators_User_EqualityAndStream) {
    Student s("U001", "Sara", "s@u.edu", "1", User::hashPassword("p"), "2025");
    Staff t("U001", "Other", "o@u.edu", "2", User::hashPassword("p"), "E1", "Math");
    Staff u("U002", "Omar", "m@u.edu", "3", User::hashPassword("p"), "E2", "CS");
    CHECK(s == t);          // same user ID
    CHECK(s != u);

    std::ostringstream out;
    const User& base = u;   // printed through the base class, still shows "Staff"
    out << base;
    CHECK_EQ(out.str(), std::string("Omar (Staff, E2)"));
}

TEST(Operators_DataStore_IndexOperator) {
    DataStore<int> numbers;
    numbers.add(10);
    numbers.add(20);
    CHECK_EQ(numbers[0], 10);
    CHECK_EQ(numbers[1], 20);
}

// ---- Templates ----
TEST(Templates_FunctionTemplate_InRange_WorksForManyTypes) {
    CHECK(util::inRange(5, 1, 10));
    CHECK(!util::inRange(11, 1, 10));
    CHECK(util::inRange(2.5, 1.0, 3.0));
    CHECK(util::inRange(std::string("b"), std::string("a"), std::string("c")));
    CHECK(!util::inRange(std::string("z"), std::string("a"), std::string("c")));
    CHECK(util::inRange<std::size_t>(2, 2, 10));    // both ends are included
    CHECK(util::inRange<std::size_t>(10, 2, 10));
}

TEST(Templates_ClassTemplate_DataStore_WorksForManyTypes) {
    DataStore<int> ints;
    CHECK(ints.empty());
    ints.add(1); ints.add(2); ints.add(3); ints.add(4);
    CHECK_EQ(ints.size(), size_t(4));
    const int* firstEven = ints.findIf([](int n) { return n % 2 == 0; });
    CHECK(firstEven != nullptr);
    CHECK_EQ(*firstEven, 2);
    CHECK(ints.findIf([](int n) { return n > 99; }) == nullptr);
    CHECK_EQ(ints.filter([](int n) { return n > 1; }).size(), size_t(3));
    CHECK_EQ(ints.nextId("X"), std::string("X005"));
    ints.removeLast();
    CHECK_EQ(ints.size(), size_t(3));

    DataStore<std::string> words;
    words.add("alpha"); words.add("beta");
    CHECK(words.findIf([](const std::string& w) { return w == "beta"; }) != nullptr);

    DataStore<Vehicle> cars;
    cars.add(Vehicle("V001", "AAA111", "Kia", "Rio", "Red", "U001", "", "2026-12-12"));
    CHECK_EQ(cars.nextId("V"), std::string("V002"));
}

int main() { return runAllTests(); }
