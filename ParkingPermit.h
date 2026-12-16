#pragma once
#include <string>

#include "Authorization.h"

// FR2 digital parking permit.
// Status: "pending" -> "approved" -> "issued" -> "expired", or "pending" -> "rejected".
class ParkingPermit : public Authorization {
public:
    // New request (status "pending").
    ParkingPermit(std::string permitId, std::string vehicleId, std::string plate,
                  std::string ownerId);
    // Used when loading from the file.
    ParkingPermit(std::string permitId, std::string vehicleId, std::string plate,
                  std::string ownerId, std::string status, std::string expiryDate);

    const std::string& getVehicleId() const { return vehicleId_; }
    const std::string& getOwnerId() const { return ownerId_; }
    const std::string& getStatus() const { return status_; }
    const std::string& getExpiryDate() const { return expiryDate_; }

    void approve(const std::string& expiryDate);
    void reject();
    void issue();
    void expire();

    bool isValid(const std::string& today) const override;  // issued and not past expiry
    void print(std::ostream& out) const override;

private:
    std::string vehicleId_;
    std::string ownerId_;
    std::string status_;
    std::string expiryDate_;  // YYYY-MM-DD
};
