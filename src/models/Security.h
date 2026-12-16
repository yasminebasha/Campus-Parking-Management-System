#pragma once
#include "Staff.h"

// Campus security/enforcement role from the Phase 2 class diagram.
// Security can record violations but cannot approve permits or issue fines.
class Security : public Staff {
public:
    Security(std::string userId, std::string fullName, std::string email,
             std::string phoneNumber, std::string passwordHash,
             std::string employeeId, std::string department);
    std::string getRole() const override { return "Security"; }
    std::string getTypeTag() const override { return "SECURITY"; }
    bool canRecordViolations() const override { return true; }
    bool canRegisterVisitors() const override { return false; }
};
