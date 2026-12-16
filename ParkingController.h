#pragma once
#include <string>
#include <vector>
#include "../common/Result.h"
#include "../models/ParkingLot.h"
class ParkingController {
public:
    ParkingController(std::string filePath, int defaultCapacity=20);
    Result park(const std::string& plate);
    Result leave(const std::string& plate);
    int getAvailableCount() const;
    int getCapacity() const { return lot_.getCapacity(); }
    const std::string& getLotName() const { return lot_.getName(); }
    std::vector<ParkingSpace> spaces() const { return lot_.getSpaces(); }
    bool isParked(const std::string& plate) const { return lot_.containsPlate(plate); }
private:
    void load();
    bool save() const;
    std::string filePath_;
    ParkingLot lot_;
};
