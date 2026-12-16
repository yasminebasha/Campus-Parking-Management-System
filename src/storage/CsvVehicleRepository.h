#pragma once
#include <string>
#include <vector>

#include "DataStore.h"
#include "IVehicleRepository.h"

// Keeps vehicles in memory (in a DataStore<Vehicle> template instance) and
// mirrors every change to a CSV file.
// POLYMORPHISM: this class implements the abstract IVehicleRepository, so
// controllers can use it without knowing it is CSV based.
// It is also the last line of defence for the "no duplicate plate" rule:
// add() refuses a plate that already exists even if a controller forgot to check.
class CsvVehicleRepository : public IVehicleRepository {
public:
    explicit CsvVehicleRepository(std::string filePath);

    bool add(const Vehicle& vehicle) override;
    std::optional<Vehicle> findByPlate(const std::string& plate) const override;
    std::optional<Vehicle> findById(const std::string& vehicleId) const override;
    std::vector<Vehicle> findByOwner(const std::string& ownerId) const override;
    std::vector<Vehicle> all() const override;
    bool plateExists(const std::string& plate) const override;
    std::string nextId() const override;

private:
    void load();
    bool save() const;

    std::string filePath_;
    DataStore<Vehicle> store_;
};
