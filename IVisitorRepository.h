#pragma once
#include <string>
#include <vector>

#include "../models/VisitorAuthorization.h"

// Where visitor authorizations are stored (see IPermitRepository).
// INTEGRATION POINT: Person 4's records search can use all() / findByPlate().
class IVisitorRepository {
public:
    virtual ~IVisitorRepository() {}

    virtual bool add(const VisitorAuthorization& authorization) = 0;
    virtual bool update(const VisitorAuthorization& authorization) = 0;
    virtual std::vector<VisitorAuthorization> all() const = 0;
    virtual std::vector<VisitorAuthorization> findByPlate(const std::string& plate) const = 0;
    virtual std::string nextId() const = 0;  // "VIS-001", "VIS-002", ...
};
