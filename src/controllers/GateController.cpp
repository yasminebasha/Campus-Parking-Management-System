#include "GateController.h"
#include "../models/Vehicle.h"
#include "../common/StringUtil.h"
#include <ctime>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <sstream>

namespace {
std::string currentTime() {
    std::time_t now=std::time(nullptr);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local,&now);
#else
    localtime_r(&now,&local);
#endif
    std::ostringstream out; out<<std::put_time(&local,"%H:%M"); return out.str();
}
}

GateController::GateController(IVehicleRepository& v,PermitController& p,
 VisitorController& a,ParkingController& park,ViolationController* violations,
 std::string accessLogFile)
 :vehicles_(v),permits_(p),visitors_(a),parking_(park),violations_(violations),
  accessLogFile_(std::move(accessLogFile)) {
    loadAccessRecords();
}
void GateController::loadAccessRecords() {
    std::ifstream in(accessLogFile_); std::string line;
    while(std::getline(in,line)) {
        std::stringstream row(line); std::string id,plate,action,date,time,result,space;
        if(std::getline(row,id,',') && std::getline(row,plate,',') &&
           std::getline(row,action,',') && std::getline(row,date,',') &&
           std::getline(row,time,',') && std::getline(row,result,',') &&
           std::getline(row,space))
            accessRecords_.emplace_back(id,plate,action,date,time,result,space=="-"?"":space);
    }
}
bool GateController::saveAccessRecords() const {
    std::filesystem::path path(accessLogFile_);
    if(path.has_parent_path()) {
        std::error_code ec;
        std::filesystem::create_directories(path.parent_path(),ec);
    }
    std::ofstream out(accessLogFile_,std::ios::trunc); if(!out) return false;
    for(const auto& r:accessRecords_)
        out<<r.getId()<<","<<r.getPlate()<<","<<r.getAction()<<","<<r.getDate()<<","
           <<r.getTime()<<","<<r.getResult()<<","<<(r.getSpaceId().empty()?"-":r.getSpaceId())<<"\n";
    return static_cast<bool>(out);
}
void GateController::recordAccess(const std::string& plate,const std::string& action,
                                  const std::string& result,const std::string& spaceId) {
    std::string id="GAR-"+std::to_string(accessRecords_.size()+1);
    while(id.size()<7) id.insert(4,"0");
    accessRecords_.emplace_back(id,plate,action,util::today(),currentTime(),result,spaceId);
    if(!saveAccessRecords()) accessRecords_.pop_back();
}
Result GateController::enter(const std::string& raw) {
    const std::string plate=Vehicle::normalizePlate(raw);
    if(!Vehicle::isValidPlate(plate)) return Result::fail("Gate denied: invalid plate.");
    const bool hasPermit=vehicles_.plateExists(plate) && permits_.hasValidPermit(plate);
    const bool hasVisitorPass=visitors_.isAuthorized(plate);
    if(!hasPermit && !hasVisitorPass) {
        if(violations_) {
            Result recorded=violations_->recordViolation(plate,"Unauthorized parking",util::today(),
                currentTime(),"Automatic violation: gate authorization check failed.");
            if(!recorded) {
                recordAccess(plate,"ENTRY","DENIED","");
                return Result::fail("Gate denied: no active authorization. Violation could not be saved: "+recorded.message);
            }
        }
        recordAccess(plate,"ENTRY","DENIED","");
        return Result::fail(violations_ ? "Gate denied: no active parking permit or visitor authorization. Violation recorded."
                                       : "Gate denied: no active parking permit or visitor authorization.");
    }
    if(parking_.getAvailableCount()<=0) {
        recordAccess(plate,"ENTRY","DENIED","");
        return Result::fail("Gate denied: parking lot is full.");
    }
    Result parked=parking_.park(plate);
    if(parked) {
        std::string space;
        const std::string marker="space ";
        auto pos=parked.message.find(marker);
        if(pos!=std::string::npos) space=parked.message.substr(pos+marker.size());
        recordAccess(plate,"ENTRY","ALLOWED",space);
    } else recordAccess(plate,"ENTRY","DENIED","");
    return parked;
}
Result GateController::exit(const std::string& raw) {
    const std::string plate=Vehicle::normalizePlate(raw);
    Result result=parking_.leave(plate);
    recordAccess(plate,"EXIT",result.success?"ALLOWED":"DENIED","");
    return result;
}
