#pragma once
#include <string>
#include <vector>
#include "../storage/IVehicleRepository.h"
#include "../storage/IPermitRepository.h"
#include "../storage/IVisitorRepository.h"
#include "ViolationController.h"
class RecordsController {
public:
    RecordsController(IVehicleRepository& v, IPermitRepository& p,
                      IVisitorRepository& a, ViolationController& violations)
      : vehicles_(v), permits_(p), visitors_(a), violations_(violations) {}
    std::string searchByPlate(const std::string& plate) const;
    std::string searchById(const std::string& id) const;
private:
    IVehicleRepository& vehicles_;
    IPermitRepository& permits_;
    IVisitorRepository& visitors_;
    ViolationController& violations_;
};
