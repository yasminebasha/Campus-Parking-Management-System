#include "Vehicle.h"

#include <cctype>
#include <ostream>

#include "../common/StringUtil.h"
#include "../common/Validation.h"

// Constructor 1: default
Vehicle::Vehicle() = default;

// Constructor 2: parameterized (the plate is normalized on the way in)
Vehicle::Vehicle(std::string vehicleId, std::string plateNumber, std::string make,
                 std::string model, std::string color, std::string ownerId,
                 std::string registrationDocument, std::string registeredOn)
    : vehicleId_(std::move(vehicleId)),
      plateNumber_(normalizePlate(plateNumber)),
      make_(std::move(make)),
      model_(std::move(model)),
      color_(std::move(color)),
      ownerId_(std::move(ownerId)),
      registrationDocument_(std::move(registrationDocument)),
      registeredOn_(std::move(registeredOn)) {}

// Constructor 3: copy (member-by-member)
Vehicle::Vehicle(const Vehicle& other)
    : vehicleId_(other.vehicleId_),
      plateNumber_(other.plateNumber_),
      make_(other.make_),
      model_(other.model_),
      color_(other.color_),
      ownerId_(other.ownerId_),
      registrationDocument_(other.registrationDocument_),
      registeredOn_(other.registeredOn_) {}

bool Vehicle::updateDetails(const std::string& make, const std::string& model) {
    const std::string m = util::trim(make);
    const std::string d = util::trim(model);
    if (m.empty() || d.empty()) return false;
    make_ = m;
    model_ = d;
    return true;
}

std::string Vehicle::normalizePlate(const std::string& rawPlate) {
    std::string out;
    for (unsigned char c : rawPlate) {
        if (std::isspace(c) || c == '-') continue;
        out.push_back(static_cast<char>(std::toupper(c)));
    }
    return out;
}

bool Vehicle::isValidPlate(const std::string& p) {
    // Uses the function template util::inRange<std::size_t>.
    if (!util::inRange<std::size_t>(p.size(), 2, 10)) return false;
    for (unsigned char c : p) {
        if (!std::isalnum(c)) return false;
    }
    return true;
}

std::ostream& operator<<(std::ostream& out, const Vehicle& v) {
    return out << v.getVehicleId() << "  " << v.getPlateNumber() << "  " << v.getMake()
               << " " << v.getModel() << "  " << v.getColor() << "  registered "
               << v.getRegisteredOn();
}
