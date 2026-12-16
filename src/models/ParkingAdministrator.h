#pragma once
#include "Staff.h"

// Parking administrator (class diagram: a kind of university staff).
// Approves or rejects permit requests (FR2).
// Added by Person 2 because permit approval needs this role; Persons 3 and 4
// can use the same class for their administrator features.
class ParkingAdministrator : public Staff {
public:
    ParkingAdministrator(std::string userId, std::string fullName, std::string email,
                         std::string phoneNumber, std::string passwordHash,
                         std::string employeeId, std::string department);

    std::string getRole() const override { return "Administrator"; }
    std::string getTypeTag() const override { return "ADMIN"; }
    bool canApprovePermits() const override { return true; }
    bool canRecordViolations() const override { return true; }
    bool canIssueFines() const override { return true; }
};
