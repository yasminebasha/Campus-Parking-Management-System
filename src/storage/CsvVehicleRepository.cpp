#include "CsvVehicleRepository.h"

#include "CsvFile.h"

namespace {

const csv::Row kHeader = {"vehicleId", "plateNumber", "make",
                          "model",     "color",       "ownerId",
                          "registrationDocument",     "registeredOn"};

}  // namespace

CsvVehicleRepository::CsvVehicleRepository(std::string filePath)
    : filePath_(std::move(filePath)) {
    load();
}

void CsvVehicleRepository::load() {
    for (const auto& r : csv::readFile(filePath_)) {
        if (r.size() < 8) continue;  // skip corrupt lines
        Vehicle v(r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7]);
        if (!plateExists(v.getPlateNumber())) store_.add(std::move(v));
    }
}

bool CsvVehicleRepository::save() const {
    std::vector<csv::Row> rows;
    for (const auto& v : store_.all()) {
        rows.push_back({v.getVehicleId(), v.getPlateNumber(), v.getMake(),
                        v.getModel(), v.getColor(), v.getOwnerId(),
                        v.getRegistrationDocument(), v.getRegisteredOn()});
    }
    return csv::writeFile(filePath_, kHeader, rows);
}

bool CsvVehicleRepository::add(const Vehicle& vehicle) {
    if (plateExists(vehicle.getPlateNumber())) return false;
    store_.add(vehicle);
    if (!save()) {  // keep memory and disk consistent
        store_.removeLast();
        return false;
    }
    return true;
}

std::optional<Vehicle> CsvVehicleRepository::findByPlate(const std::string& plate) const {
    // A "probe" vehicle (parameterized constructor) holding the plate we look
    // for; Vehicle::operator== then compares normalized plates.
    const Vehicle probe("", plate, "", "", "", "", "", "");
    const Vehicle* found = store_.findIf([&](const Vehicle& v) { return v == probe; });
    if (!found) return std::nullopt;
    return *found;  // uses the Vehicle copy constructor
}

std::optional<Vehicle> CsvVehicleRepository::findById(const std::string& vehicleId) const {
    const Vehicle* found =
        store_.findIf([&](const Vehicle& v) { return v.getVehicleId() == vehicleId; });
    if (!found) return std::nullopt;
    return *found;
}

std::vector<Vehicle> CsvVehicleRepository::findByOwner(const std::string& ownerId) const {
    return store_.filter([&](const Vehicle& v) { return v.getOwnerId() == ownerId; });
}

std::vector<Vehicle> CsvVehicleRepository::all() const { return store_.all(); }

bool CsvVehicleRepository::plateExists(const std::string& plate) const {
    return findByPlate(plate).has_value();
}

std::string CsvVehicleRepository::nextId() const { return store_.nextId("V"); }
