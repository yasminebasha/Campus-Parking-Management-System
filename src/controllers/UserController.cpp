#include "UserController.h"

#include "../common/StringUtil.h"
#include "../common/Validation.h"
#include "../models/ParkingAdministrator.h"
#include "../models/Staff.h"
#include "../models/Student.h"
#include "../models/Security.h"

Result UserController::validateCommon(const std::string& fullName,
                                      const std::string& email,
                                      const std::string& password) const {
    if (util::trim(fullName).empty()) return Result::fail("Full name is required.");
    const std::string e = util::trim(email);
    const auto at = e.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= e.size() ||
        e.find('.', at) == std::string::npos) {
        return Result::fail("Please enter a valid email address.");
    }
    if (users_.findByEmail(e)) return Result::fail("This email is already registered.");
    if (!util::inRange<std::size_t>(password.size(), 6, 128))
        return Result::fail("Password must be 6 to 128 characters.");
    return Result::ok();
}

Result UserController::registerStudent(const std::string& fullName,
                                       const std::string& email,
                                       const std::string& phone,
                                       const std::string& password,
                                       const std::string& studentId) {
    if (Result r = validateCommon(fullName, email, password); !r) return r;
    if (util::trim(studentId).empty()) return Result::fail("Student ID is required.");

    auto student = std::make_shared<Student>(
        users_.nextId(), util::trim(fullName), util::trim(email), util::trim(phone),
        User::hashPassword(password), util::trim(studentId));
    if (!users_.add(student)) return Result::fail("Could not save the account.");
    return Result::ok("Student account created. Your user ID is " + student->getUserId() + ".");
}

Result UserController::registerStaff(const std::string& fullName,
                                     const std::string& email,
                                     const std::string& phone,
                                     const std::string& password,
                                     const std::string& employeeId,
                                     const std::string& department) {
    if (Result r = validateCommon(fullName, email, password); !r) return r;
    if (util::trim(employeeId).empty()) return Result::fail("Employee ID is required.");

    auto staff = std::make_shared<Staff>(
        users_.nextId(), util::trim(fullName), util::trim(email), util::trim(phone),
        User::hashPassword(password), util::trim(employeeId), util::trim(department));
    if (!users_.add(staff)) return Result::fail("Could not save the account.");
    return Result::ok("Staff account created. Your user ID is " + staff->getUserId() + ".");
}

Result UserController::registerAdministrator(const std::string& fullName,
                                             const std::string& email,
                                             const std::string& phone,
                                             const std::string& password,
                                             const std::string& employeeId,
                                             const std::string& department) {
    if (Result r = validateCommon(fullName, email, password); !r) return r;
    if (util::trim(employeeId).empty()) return Result::fail("Employee ID is required.");

    auto admin = std::make_shared<ParkingAdministrator>(
        users_.nextId(), util::trim(fullName), util::trim(email), util::trim(phone),
        User::hashPassword(password), util::trim(employeeId), util::trim(department));
    if (!users_.add(admin)) return Result::fail("Could not save the account.");
    return Result::ok("Administrator account created. User ID is " + admin->getUserId() + ".");
}

Result UserController::registerSecurity(const std::string& fullName,
                                         const std::string& email,
                                         const std::string& phone,
                                         const std::string& password,
                                         const std::string& employeeId,
                                         const std::string& department) {
    if (Result r = validateCommon(fullName, email, password); !r) return r;
    if (util::trim(employeeId).empty()) return Result::fail("Employee ID is required.");
    auto security = std::make_shared<Security>(
        users_.nextId(), util::trim(fullName), util::trim(email), util::trim(phone),
        User::hashPassword(password), util::trim(employeeId), util::trim(department));
    if (!users_.add(security)) return Result::fail("Could not save the security account.");
    return Result::ok("Security account created. User ID is " + security->getUserId() + ".");
}

Result UserController::login(const std::string& email, const std::string& password) {
    auto user = users_.findByEmail(util::trim(email));
    // Same message for "no such user" and "wrong password" so the system does
    // not reveal which emails exist.
    if (!user || !user->login(password)) return Result::fail("Invalid email or password.");
    current_ = user;
    return Result::ok("Welcome, " + user->getFullName() + ".");
}

void UserController::logout() {
    if (current_) current_->logout();
    current_.reset();
}
