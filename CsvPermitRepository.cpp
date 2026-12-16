#include "CsvPermitRepository.h"

#include "CsvFile.h"

CsvPermitRepository::CsvPermitRepository(std::string filePath) : filePath_(filePath) { load(); }

void CsvPermitRepository::load() {
    std::vector<csv::Row> rows = csv::readFile(filePath_);
    int n = rows.size();
    for (int i = 0; i < n; i++) {
        if (rows[i].size() < 6) continue;  // skip damaged lines
        permits_.push_back(ParkingPermit(rows[i][0], rows[i][1], rows[i][2], rows[i][3],
                                         rows[i][4], rows[i][5]));
    }
}

bool CsvPermitRepository::save() const {
    csv::Row header;
    header.push_back("permitId");
    header.push_back("vehicleId");
    header.push_back("plateNumber");
    header.push_back("ownerId");
    header.push_back("status");
    header.push_back("expiryDate");

    std::vector<csv::Row> rows;
    int n = permits_.size();
    for (int i = 0; i < n; i++) {
        csv::Row row;
        row.push_back(permits_[i].getId());
        row.push_back(permits_[i].getVehicleId());
        row.push_back(permits_[i].getPlate());
        row.push_back(permits_[i].getOwnerId());
        row.push_back(permits_[i].getStatus());
        row.push_back(permits_[i].getExpiryDate());
        rows.push_back(row);
    }
    return csv::writeFile(filePath_, header, rows);
}

bool CsvPermitRepository::add(const ParkingPermit& permit) {
    int n = permits_.size();
    for (int i = 0; i < n; i++)
        if (permits_[i].getId() == permit.getId()) return false;
    permits_.push_back(permit);
    return save();
}

bool CsvPermitRepository::update(const ParkingPermit& permit) {
    int n = permits_.size();
    for (int i = 0; i < n; i++) {
        if (permits_[i].getId() == permit.getId()) {
            permits_[i] = permit;
            return save();
        }
    }
    return false;
}

std::vector<ParkingPermit> CsvPermitRepository::findByPlate(const std::string& plate) const {
    std::vector<ParkingPermit> found;
    int n = permits_.size();
    for (int i = 0; i < n; i++)
        if (permits_[i].getPlate() == plate) found.push_back(permits_[i]);
    return found;
}

std::string CsvPermitRepository::nextId() const {
    return Authorization::makeId("PRM", permits_.size() + 1);
}
