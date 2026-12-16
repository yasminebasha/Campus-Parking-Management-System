#pragma once
#include <string>
#include <vector>

#include "../common/Result.h"
#include "../models/ParkingPermit.h"
#include "../models/User.h"
#include "../storage/IPermitRepository.h"
#include "../storage/IVehicleRepository.h"

// FR2 / UC-02 Request Digital Parking Permit:
//   owner requests -> administrator approves or rejects -> owner pays -> permit issued.
class PermitController {
public:
    PermitController(IPermitRepository& permits, IVehicleRepository& vehicles);

    // For tests: pretend today is another date (YYYY-MM-DD). Default is the real date.
    void setToday(const std::string& date) { today_ = date; }
    // Id of the permit created by the last successful requestPermit.
    const std::string& getLastId() const { return lastId_; }

    // Owner: must be logged in, own the vehicle, and the vehicle has no live permit yet.
    Result requestPermit(const User& owner, const std::string& vehicleId);
    // Administrator only. The expiry date must be a valid future date.
    Result approvePermit(const User& admin, const std::string& permitId, const std::string& expiryDate);
    Result rejectPermit(const User& admin, const std::string& permitId);
    // Owner pays. Only a successful payment issues the permit.
    Result payAndIssue(const User& owner, const std::string& permitId, bool paymentSucceeded);

    // Marks issued permits whose expiry date has passed as "expired". Returns how many.
    int expireDuePermits();

    std::vector<ParkingPermit> pendingRequests(const User& admin) const;  // empty unless admin
    std::vector<ParkingPermit> permitsOf(const User& owner) const;

    // INTEGRATION POINT for Person 3 (gate) and Person 4 (violations):
    // true when the plate belongs to a registered vehicle with an issued, unexpired permit.
    bool hasValidPermit(const std::string& plate) const;

private:
    int findIndex(const std::vector<ParkingPermit>& list, const std::string& permitId) const;

    IPermitRepository& permits_;
    IVehicleRepository& vehicles_;
    std::string today_;
    std::string lastId_;
};
