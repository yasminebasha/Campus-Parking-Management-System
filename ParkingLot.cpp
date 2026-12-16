#include "ParkingLot.h"
#include <algorithm>
ParkingLot::ParkingLot(std::string id, std::string name, int capacity)
 : id_(id), name_(name), capacity_(capacity > 0 ? capacity : 0) {
    for (int i=1;i<=capacity_;++i) {
        std::string n=std::to_string(i);
        if(n.size()<3) n=std::string(3-n.size(),'0')+n;
        spaces_.emplace_back(id_+"-S"+n,id_);
    }
}
int ParkingLot::getAvailableCount() const {
    int count=0; for(const auto& s:spaces_) if(!s.isOccupied()) ++count; return count;
}
bool ParkingLot::assign(const std::string& plate,std::string& assignedSpace) {
    if(containsPlate(plate)) return false;
    for(auto& s:spaces_) if(!s.isOccupied()) { s.occupy(plate); assignedSpace=s.getId(); return true; }
    return false;
}
bool ParkingLot::releaseByPlate(const std::string& plate) {
    for(auto& s:spaces_) if(s.isOccupied() && s.getPlate()==plate) { s.release(); return true; }
    return false;
}
bool ParkingLot::containsPlate(const std::string& plate) const {
    for(const auto& s:spaces_) if(s.isOccupied() && s.getPlate()==plate) return true;
    return false;
}
