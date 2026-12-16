#include "ParkingController.h"
#include "../models/Vehicle.h"
#include <fstream>
#include <sstream>
ParkingController::ParkingController(std::string path,int cap)
 : filePath_(std::move(path)), lot_("LOT-001","Main Campus Lot",cap) { load(); }
void ParkingController::load() {
    std::ifstream in(filePath_); std::string line;
    while(std::getline(in,line)) {
        std::istringstream ss(line); std::string space,plate;
        if(std::getline(ss,space,',') && std::getline(ss,plate)) {
            if(!plate.empty()) {
                // Restore by occupying the matching space in a deterministic order.
                for(const auto& s:lot_.getSpaces()) if(s.getId()==space) { lot_.assign(plate,space); break; }
            }
        }
    }
}
bool ParkingController::save() const {
    std::ofstream out(filePath_,std::ios::trunc); if(!out) return false;
    for(const auto& s:lot_.getSpaces()) if(s.isOccupied()) out<<s.getId()<<","<<s.getPlate()<<"\n";
    return static_cast<bool>(out);
}
Result ParkingController::park(const std::string& raw) {
    const std::string plate=Vehicle::normalizePlate(raw);
    if(!Vehicle::isValidPlate(plate)) return Result::fail("Invalid plate number.");
    if(lot_.containsPlate(plate)) return Result::fail("This vehicle is already parked.");
    std::string space;
    if(!lot_.assign(plate,space)) return Result::fail("The parking lot is full.");
    if(!save()) { lot_.releaseByPlate(plate); return Result::fail("Could not save parking status."); }
    return Result::ok("Vehicle parked in space "+space+".");
}
Result ParkingController::leave(const std::string& raw) {
    const std::string plate=Vehicle::normalizePlate(raw);
    if(!lot_.releaseByPlate(plate)) return Result::fail("This vehicle is not currently parked.");
    if(!save()) {
        std::string restoredSpace;
        lot_.assign(plate, restoredSpace);
        return Result::fail("Could not save parking status; vehicle remains parked.");
    }
    return Result::ok("Vehicle exited. Parking space released.");
}
int ParkingController::getAvailableCount() const { return lot_.getAvailableCount(); }
