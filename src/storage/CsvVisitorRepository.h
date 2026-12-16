#pragma once
#include <string>
#include <vector>

#include "IVisitorRepository.h"

// Keeps the visitor authorizations in a vector and saves them to data/visitors.csv.
class CsvVisitorRepository : public IVisitorRepository {
public:
    CsvVisitorRepository(std::string filePath);

    bool add(const VisitorAuthorization& authorization) override;
    bool update(const VisitorAuthorization& authorization) override;
    std::vector<VisitorAuthorization> all() const override { return items_; }
    std::vector<VisitorAuthorization> findByPlate(const std::string& plate) const override;
    std::string nextId() const override;

private:
    void load();
    bool save() const;

    std::string filePath_;
    std::vector<VisitorAuthorization> items_;
};
