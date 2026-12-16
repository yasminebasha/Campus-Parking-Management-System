#pragma once
#include <optional>
#include <string>
#include <vector>

#include "../models/Vehicle.h"

// Abstraction the controllers depend on (Dependency Inversion).
//
// INTEGRATION POINT for the team: Person 2 (permits), Person 3 (gate entry)
// and Person 4 (violations, search) look vehicles up through this interface.
// Plates passed to find/exists are normalized internally, so callers can pass
// raw text such as "abc 123".
class IVehicleRepository {
public:
    virtual ~IVehicleRepository() = default;

    // Returns false (and stores nothing) if the plate is already registered.
    virtual bool add(const Vehicle& vehicle) = 0;
    virtual std::optional<Vehicle> findByPlate(const std::string& plate) const = 0;
    virtual std::optional<Vehicle> findById(const std::string& vehicleId) const = 0;
    virtual std::vector<Vehicle> findByOwner(const std::string& ownerId) const = 0;
    virtual std::vector<Vehicle> all() const = 0;
    virtual bool plateExists(const std::string& plate) const = 0;
    virtual std::string nextId() const = 0;  // "V001", "V002", ...
};
