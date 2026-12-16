#pragma once
#include <optional>
#include <string>
#include <vector>

#include "../models/User.h"
#include "../models/Vehicle.h"
#include "../storage/IVehicleRepository.h"

// Data typed in by the user on the vehicle registration form.
struct VehicleRegistrationRequest {
    std::string plateNumber;
    std::string make;
    std::string model;
    std::string color;
    std::string registrationDocument;  // path/name of the uploaded document (optional)
};

struct VehicleRegistrationResult {
    bool success = false;
    std::string message;
    std::optional<Vehicle> vehicle;  // set only on success
};

// FR1 / UC-01 Register Vehicle.
class VehicleController {
public:
    explicit VehicleController(IVehicleRepository& vehicles) : vehicles_(vehicles) {}

    // Main scenario: owner is logged in, plate is valid and not yet registered
    // -> vehicle is saved and a confirmation is returned.
    // Exception flows: not logged in, role not allowed, missing/invalid fields,
    // duplicate plate (UC-01 step 4a).
    VehicleRegistrationResult registerVehicle(const User& owner,
                                              const VehicleRegistrationRequest& request);

    std::vector<Vehicle> getVehiclesOf(const User& owner) const;
    std::optional<Vehicle> findByPlate(const std::string& plate) const;

private:
    IVehicleRepository& vehicles_;
};
