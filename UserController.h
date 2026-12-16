#pragma once
#include <memory>
#include <string>

#include "../common/Result.h"
#include "../models/User.h"
#include "../storage/IUserRepository.h"

// Account creation and login/logout. Provides the "user is logged in"
// precondition that UC-01 (Register Vehicle) needs.
class UserController {
public:
    explicit UserController(IUserRepository& users) : users_(users) {}

    Result registerStudent(const std::string& fullName, const std::string& email,
                           const std::string& phone, const std::string& password,
                           const std::string& studentId);
    Result registerStaff(const std::string& fullName, const std::string& email,
                         const std::string& phone, const std::string& password,
                         const std::string& employeeId, const std::string& department);

    // Administrators are created by the system (see main.cpp), not through the
    // public "Create account" menu.
    Result registerAdministrator(const std::string& fullName, const std::string& email,
                                 const std::string& phone, const std::string& password,
                                 const std::string& employeeId, const std::string& department);
    Result registerSecurity(const std::string& fullName, const std::string& email,
                            const std::string& phone, const std::string& password,
                            const std::string& employeeId, const std::string& department);

    Result login(const std::string& email, const std::string& password);
    void logout();

    // nullptr when nobody is logged in.
    std::shared_ptr<User> currentUser() const { return current_; }

private:
    // Checks shared by every role (non-empty fields, email format, unique email,
    // password length). Returns a failed Result describing the first problem.
    Result validateCommon(const std::string& fullName, const std::string& email,
                          const std::string& password) const;

    IUserRepository& users_;
    std::shared_ptr<User> current_;
};
