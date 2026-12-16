#include "CsvVisitorRepository.h"

#include "CsvFile.h"

CsvVisitorRepository::CsvVisitorRepository(std::string filePath) : filePath_(filePath) { load(); }

void CsvVisitorRepository::load() {
    std::vector<csv::Row> rows = csv::readFile(filePath_);
    int n = rows.size();
    for (int i = 0; i < n; i++) {
        if (rows[i].size() < 7) continue;  // skip damaged lines
        bool cancelled = (rows[i][6] == "1");
        items_.push_back(VisitorAuthorization(rows[i][0], rows[i][1], rows[i][2], rows[i][3],
                                              rows[i][4], rows[i][5], cancelled));
    }
}

bool CsvVisitorRepository::save() const {
    csv::Row header;
    header.push_back("authorizationId");
    header.push_back("visitorName");
    header.push_back("plateNumber");
    header.push_back("startDate");
    header.push_back("endDate");
    header.push_back("hostId");
    header.push_back("cancelled");

    std::vector<csv::Row> rows;
    int n = items_.size();
    for (int i = 0; i < n; i++) {
        csv::Row row;
        row.push_back(items_[i].getId());
        row.push_back(items_[i].getVisitorName());
        row.push_back(items_[i].getPlate());
        row.push_back(items_[i].getStartDate());
        row.push_back(items_[i].getEndDate());
        row.push_back(items_[i].getHostId());
        row.push_back(items_[i].isCancelled() ? "1" : "0");
        rows.push_back(row);
    }
    return csv::writeFile(filePath_, header, rows);
}

bool CsvVisitorRepository::add(const VisitorAuthorization& authorization) {
    int n = items_.size();
    for (int i = 0; i < n; i++)
        if (items_[i].getId() == authorization.getId()) return false;
    items_.push_back(authorization);
    return save();
}

bool CsvVisitorRepository::update(const VisitorAuthorization& authorization) {
    int n = items_.size();
    for (int i = 0; i < n; i++) {
        if (items_[i].getId() == authorization.getId()) {
            items_[i] = authorization;
            return save();
        }
    }
    return false;
}

std::vector<VisitorAuthorization> CsvVisitorRepository::findByPlate(const std::string& plate) const {
    std::vector<VisitorAuthorization> found;
    int n = items_.size();
    for (int i = 0; i < n; i++)
        if (items_[i].getPlate() == plate) found.push_back(items_[i]);
    return found;
}

std::string CsvVisitorRepository::nextId() const {
    return Authorization::makeId("VIS", items_.size() + 1);
}
