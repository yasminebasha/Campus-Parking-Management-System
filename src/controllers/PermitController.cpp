#include "PermitController.h"

#include "../common/StringUtil.h"
#include "../models/Vehicle.h"

PermitController::PermitController(IPermitRepository& permits, IVehicleRepository& vehicles)
    : permits_(permits), vehicles_(vehicles), today_(util::today()), lastId_("") {}

// position of the permit with this id in the list, or -1
int PermitController::findIndex(const std::vector<ParkingPermit>& list,
                                const std::string& permitId) const {
    int n = list.size();
    for (int i = 0; i < n; i++)
        if (list[i].getId() == permitId) return i;
    return -1;
}

Result PermitController::requestPermit(const User& owner, const std::string& vehicleId) {
    if (!owner.isLoggedIn()) return Result::fail("You must be logged in to request a permit.");

    // the vehicle must be one of this owner's vehicles
    std::vector<Vehicle> mine = vehicles_.findByOwner(owner.getUserId());
    int v = -1;
    int count = mine.size();
    for (int i = 0; i < count; i++)
        if (mine[i].getVehicleId() == vehicleId) v = i;
    if (v == -1) return Result::fail("Vehicle " + vehicleId + " was not found among your vehicles.");

    // a vehicle can only have one live permit
    std::vector<ParkingPermit> all = permits_.all();
    int n = all.size();
    for (int i = 0; i < n; i++) {
        std::string st = all[i].getStatus();
        if (all[i].getVehicleId() == vehicleId && (st == "pending" || st == "approved" || st == "issued"))
            return Result::fail("This vehicle already has a " + st + " permit (" + all[i].getId() + ").");
    }

    ParkingPermit permit(permits_.nextId(), vehicleId, mine[v].getPlateNumber(), owner.getUserId());
    if (!permits_.add(permit)) return Result::fail("The request could not be saved.");
    lastId_ = permit.getId();
    return Result::ok("Permit request " + permit.getId() + " sent to the administrator.");
}

Result PermitController::approvePermit(const User& admin, const std::string& permitId,
                                       const std::string& expiryDate) {
    if (!admin.isLoggedIn()) return Result::fail("You must be logged in.");
    if (!admin.canApprovePermits()) return Result::fail("Only administrators can approve permits.");

    std::vector<ParkingPermit> all = permits_.all();
    int i = findIndex(all, permitId);
    if (i == -1) return Result::fail("Permit " + permitId + " was not found.");
    if (all[i].getStatus() != "pending") return Result::fail("Permit " + permitId + " is not pending.");
    if (!Authorization::isValidDate(expiryDate) || expiryDate <= today_)
        return Result::fail("The expiry date must be a future date written as YYYY-MM-DD.");

    all[i].approve(expiryDate);
    if (!permits_.update(all[i])) return Result::fail("The decision could not be saved.");
    return Result::ok("Permit " + permitId + " approved until " + expiryDate + ". Waiting for payment.");
}

Result PermitController::rejectPermit(const User& admin, const std::string& permitId) {
    if (!admin.isLoggedIn()) return Result::fail("You must be logged in.");
    if (!admin.canApprovePermits()) return Result::fail("Only administrators can reject permits.");

    std::vector<ParkingPermit> all = permits_.all();
    int i = findIndex(all, permitId);
    if (i == -1 || all[i].getStatus() != "pending")
        return Result::fail("There is no pending permit with the ID " + permitId + ".");

    all[i].reject();
    if (!permits_.update(all[i])) return Result::fail("The decision could not be saved.");
    return Result::ok("Permit " + permitId + " rejected.");
}

Result PermitController::payAndIssue(const User& owner, const std::string& permitId,
                                     bool paymentSucceeded) {
    if (!owner.isLoggedIn()) return Result::fail("You must be logged in to pay for a permit.");

    std::vector<ParkingPermit> all = permits_.all();
    int i = findIndex(all, permitId);
    if (i == -1 || all[i].getOwnerId() != owner.getUserId())
        return Result::fail("Permit " + permitId + " was not found among your permits.");
    if (all[i].getStatus() != "approved") return Result::fail("The permit must be approved before it can be paid.");
    if (!paymentSucceeded) return Result::fail("Payment failed. The permit was not issued.");

    all[i].issue();
    if (!permits_.update(all[i])) return Result::fail("The permit could not be saved.");
    return Result::ok("Payment accepted. Permit " + permitId + " is valid until " +
                      all[i].getExpiryDate() + ".");
}

int PermitController::expireDuePermits() {
    std::vector<ParkingPermit> all = permits_.all();
    int changed = 0;
    int n = all.size();
    for (int i = 0; i < n; i++) {
        if (all[i].getStatus() == "issued" && all[i].getExpiryDate() < today_) {
            all[i].expire();
            permits_.update(all[i]);
            changed++;
        }
    }
    return changed;
}

std::vector<ParkingPermit> PermitController::pendingRequests(const User& admin) const {
    std::vector<ParkingPermit> pending;
    if (!admin.isLoggedIn() || !admin.canApprovePermits()) return pending;
    std::vector<ParkingPermit> all = permits_.all();
    int n = all.size();
    for (int i = 0; i < n; i++)
        if (all[i].getStatus() == "pending") pending.push_back(all[i]);
    return pending;
}

std::vector<ParkingPermit> PermitController::permitsOf(const User& owner) const {
    std::vector<ParkingPermit> mine;
    std::vector<ParkingPermit> all = permits_.all();
    int n = all.size();
    for (int i = 0; i < n; i++)
        if (all[i].getOwnerId() == owner.getUserId()) mine.push_back(all[i]);
    return mine;
}

bool PermitController::hasValidPermit(const std::string& plate) const {
    std::string key = Vehicle::normalizePlate(plate);
    if (!vehicles_.plateExists(key)) return false;  // the vehicle must be registered
    std::vector<ParkingPermit> found = permits_.findByPlate(key);
    int n = found.size();
    for (int i = 0; i < n; i++)
        if (found[i].isValid(today_)) return true;
    return false;
}
