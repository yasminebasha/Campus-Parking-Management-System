#pragma once
#include <string>
#include <vector>
#include "../models/GateAccessRecord.h"
#include "../common/Result.h"
#include "../storage/IVehicleRepository.h"
#include "ParkingController.h"
#include "PermitController.h"
#include "VisitorController.h"
#include "ViolationController.h"
class GateController {
public:
    GateController(IVehicleRepository& vehicles, PermitController& permits,
                   VisitorController& visitors, ParkingController& parking,
                   ViolationController* violations=nullptr,
                   std::string accessLogFile="data/gate_access.csv");
    Result enter(const std::string& plate);
    Result exit(const std::string& plate);
    const std::vector<GateAccessRecord>& accessRecords() const { return accessRecords_; }
private:
    void loadAccessRecords();
    void recordAccess(const std::string& plate, const std::string& action,
                      const std::string& result, const std::string& spaceId="");
    bool saveAccessRecords() const;
    IVehicleRepository& vehicles_;
    PermitController& permits_;
    VisitorController& visitors_;
    ParkingController& parking_;
    ViolationController* violations_;
    std::string accessLogFile_;
    std::vector<GateAccessRecord> accessRecords_;
};

// Name used by the Phase 2 UML class diagram.
using GateSystem = GateController;
