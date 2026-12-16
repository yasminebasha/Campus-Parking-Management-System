#include "VehicleController.h"

#include "../common/StringUtil.h"

namespace {

VehicleRegistrationResult failure(std::string msg) {
    VehicleRegistrationResult r;
    r.success = false;
    r.message = std::move(msg);
    return r;
}

}  // namespace

VehicleRegistrationResult VehicleController::registerVehicle(
    const User& owner, const VehicleRegistrationRequest& req) {
    // Precondition 1 of UC-01: the user is logged in.
    if (!owner.isLoggedIn()) return failure("You must be logged in to register a vehicle.");
    if (!owner.canRegisterVehicle())
        return failure("Your account type is not allowed to register vehicles.");

    const std::string make = util::trim(req.make);
    const std::string model = util::trim(req.model);
    if (make.empty() || model.empty()) return failure("Vehicle make and model are required.");

    const std::string plate = Vehicle::normalizePlate(req.plateNumber);
    if (plate.empty()) return failure("Plate number is required.");
    if (!Vehicle::isValidPlate(plate))
        return failure("Plate number must be 2-10 letters or digits (spaces and hyphens are ignored).");

    // Main scenario step 3 / alternative flow 4a: plate must be unique.
    if (vehicles_.plateExists(plate))
        return failure("Plate number " + plate + " is already registered in the system.");

    Vehicle vehicle(vehicles_.nextId(), plate, make, model, util::trim(req.color),
                    owner.getUserId(), util::trim(req.registrationDocument), util::today());
    if (!vehicles_.add(vehicle)) return failure("The vehicle could not be saved. Please try again.");

    VehicleRegistrationResult ok;
    ok.success = true;
    ok.message = "Vehicle " + plate + " registered successfully (ID " + vehicle.getVehicleId() +
                 "). It is now eligible for a digital parking permit.";
    ok.vehicle = vehicle;
    return ok;
}

std::vector<Vehicle> VehicleController::getVehiclesOf(const User& owner) const {
    return vehicles_.findByOwner(owner.getUserId());
}

std::optional<Vehicle> VehicleController::findByPlate(const std::string& plate) const {
    return vehicles_.findByPlate(plate);
}
