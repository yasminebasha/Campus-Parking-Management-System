#pragma once
#include <string>
#include <vector>
#include "../common/Result.h"
#include "../models/Violation.h"
#include "../models/ParkingFine.h"
class ViolationController {
public:
    ViolationController(std::string violationsFile, std::string finesFile);
    Result recordViolation(const std::string& plate, const std::string& type,
                           const std::string& date, const std::string& time,
                           const std::string& details="");
    Result issueFine(const std::string& violationId, double amount);
    Result payFine(const std::string& fineId, const std::string& paymentDate);
    std::vector<Violation> allViolations() const { return violations_; }
    std::vector<ParkingFine> allFines() const { return fines_; }
    std::vector<Violation> violationsByPlate(const std::string& plate) const;
    std::vector<ParkingFine> finesByViolation(const std::string& violationId) const;
private:
    void load();
    bool saveViolations() const;
    bool saveFines() const;
    std::string violationsFile_, finesFile_;
    std::vector<Violation> violations_;
    std::vector<ParkingFine> fines_;
};
