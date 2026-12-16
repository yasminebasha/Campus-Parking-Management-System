#pragma once
#include "User.h"

// University staff / faculty member (class diagram: UniversityStaff).
// Person 2 and Person 4 can derive ParkingAdministrator and Security from
// this class (or from User) without touching any existing code.
class Staff : public User {
public:
    // Constructor type 1: DEFAULT
    Staff();
    // Constructor type 2: PARAMETERIZED
    Staff(std::string userId, std::string fullName, std::string email,
          std::string phoneNumber, std::string passwordHash,
          std::string employeeId, std::string department);
    // Constructor type 3: COPY
    Staff(const Staff& other);
    Staff& operator=(const Staff& other) = default;

    std::string getRole() const override { return "Staff"; }
    std::string getInstitutionalId() const override { return employeeId_; }
    std::string getTypeTag() const override { return "STAFF"; }
    std::vector<std::string> extraFields() const override {
        return {employeeId_, department_};
    }
    bool canRegisterVisitors() const override { return true; }  // FR4

    // POLYMORPHISM: overrides the virtual User::viewProfile() to add the
    // department, while reusing the base version for the common lines.
    std::string viewProfile() const override;

    const std::string& getEmployeeId() const { return employeeId_; }
    const std::string& getDepartment() const { return department_; }

private:
    std::string employeeId_;
    std::string department_;
};

// UML name used in the Phase 2 class diagram.
using UniversityStaff = Staff;
