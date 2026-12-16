#pragma once
#include <string>
#include <vector>
#include "ParkingSpace.h"
class ParkingLot {
public:
    ParkingLot(std::string id, std::string name, int capacity);
    const std::string& getId() const { return id_; }
    const std::string& getName() const { return name_; }
    int getCapacity() const { return capacity_; }
    int getAvailableCount() const;
    const std::vector<ParkingSpace>& getSpaces() const { return spaces_; }
    bool assign(const std::string& plate, std::string& assignedSpace);
    bool releaseByPlate(const std::string& plate);
    bool containsPlate(const std::string& plate) const;
private:
    std::string id_, name_;
    int capacity_;
    std::vector<ParkingSpace> spaces_;
};
