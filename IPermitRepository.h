#pragma once
#include <string>
#include <vector>

#include "../models/ParkingPermit.h"

// Where permits are stored. The controller only knows this abstract class,
// so the storage (CSV file, database...) can change without touching it.
// INTEGRATION POINT: Person 4's records search can use all() / findByPlate().
class IPermitRepository {
public:
    virtual ~IPermitRepository() {}

    virtual bool add(const ParkingPermit& permit) = 0;     // false if the id already exists
    virtual bool update(const ParkingPermit& permit) = 0;  // false if the id is unknown
    virtual std::vector<ParkingPermit> all() const = 0;
    virtual std::vector<ParkingPermit> findByPlate(const std::string& plate) const = 0;  // normalized plate
    virtual std::string nextId() const = 0;                // "PRM-001", "PRM-002", ...
};
