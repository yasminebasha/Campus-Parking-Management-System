#include "Staff.h"

Staff::Staff() : User(), employeeId_(), department_() {}

Staff::Staff(std::string userId, std::string fullName, std::string email,
             std::string phoneNumber, std::string passwordHash,
             std::string employeeId, std::string department)
    : User(std::move(userId), std::move(fullName), std::move(email),
           std::move(phoneNumber), std::move(passwordHash)),
      employeeId_(std::move(employeeId)),
      department_(std::move(department)) {}

Staff::Staff(const Staff& other)
    : User(other),
      employeeId_(other.employeeId_),
      department_(other.department_) {}

std::string Staff::viewProfile() const {
    return User::viewProfile() + "\nDept    : " + department_;
}
