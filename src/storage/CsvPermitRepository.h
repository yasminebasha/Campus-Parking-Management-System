#pragma once
#include <string>
#include <vector>

#include "IPermitRepository.h"

// Keeps the permits in a vector and saves them to data/permits.csv after every change.
class CsvPermitRepository : public IPermitRepository {
public:
    CsvPermitRepository(std::string filePath);

    bool add(const ParkingPermit& permit) override;
    bool update(const ParkingPermit& permit) override;
    std::vector<ParkingPermit> all() const override { return permits_; }
    std::vector<ParkingPermit> findByPlate(const std::string& plate) const override;
    std::string nextId() const override;

private:
    void load();
    bool save() const;

    std::string filePath_;
    std::vector<ParkingPermit> permits_;
};
