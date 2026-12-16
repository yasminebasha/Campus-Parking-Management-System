#pragma once
#include <string>
class ParkingSpace {
public:
    ParkingSpace(std::string id, std::string lotId, bool occupied=false, std::string plate="")
      : id_(id), lotId_(lotId), occupied_(occupied), plate_(plate) {}
    const std::string& getId() const { return id_; }
    const std::string& getLotId() const { return lotId_; }
    bool isOccupied() const { return occupied_; }
    const std::string& getPlate() const { return plate_; }
    void occupy(const std::string& plate) { occupied_=true; plate_=plate; }
    void release() { occupied_=false; plate_.clear(); }
private:
    std::string id_, lotId_;
    bool occupied_;
    std::string plate_;
};
