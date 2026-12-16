#include "CsvUserRepository.h"

#include <algorithm>
#include <cctype>

#include "../models/UserFactory.h"
#include "CsvFile.h"

namespace {

const csv::Row kHeader = {"type",         "userId",       "fullName", "email",
                          "phoneNumber",  "passwordHash", "extra1",   "extra2"};

std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

}  // namespace

CsvUserRepository::CsvUserRepository(std::string filePath)
    : filePath_(std::move(filePath)) {
    load();
}

void CsvUserRepository::load() {
    for (const auto& row : csv::readFile(filePath_)) {
        if (row.size() < 6) continue;  // skip corrupt lines
        std::vector<std::string> extras(row.begin() + 6, row.end());
        auto user = UserFactory::create(row[0], row[1], row[2], row[3], row[4],
                                        row[5], extras);
        if (user) users_.add(std::move(user));
    }
}

bool CsvUserRepository::save() const {
    std::vector<csv::Row> rows;
    for (const auto& u : users_.all()) {
        // Virtual calls: each subclass reports its own type tag and extra columns.
        csv::Row r = {u->getTypeTag(),    u->getUserId(),       u->getFullName(),
                      u->getEmail(),      u->getPhoneNumber(),  u->getPasswordHash()};
        for (const auto& x : u->extraFields()) r.push_back(x);
        rows.push_back(std::move(r));
    }
    return csv::writeFile(filePath_, kHeader, rows);
}

bool CsvUserRepository::add(std::shared_ptr<User> user) {
    if (!user) return false;
    if (findById(user->getUserId()) || findByEmail(user->getEmail())) return false;
    users_.add(user);
    if (!save()) {  // keep memory and disk consistent
        users_.removeLast();
        return false;
    }
    return true;
}

std::shared_ptr<User> CsvUserRepository::findById(const std::string& userId) const {
    auto* found = users_.findIf(
        [&](const std::shared_ptr<User>& u) { return u->getUserId() == userId; });
    return found ? *found : nullptr;
}

std::shared_ptr<User> CsvUserRepository::findByEmail(const std::string& email) const {
    const std::string key = lower(email);
    auto* found = users_.findIf(
        [&](const std::shared_ptr<User>& u) { return lower(u->getEmail()) == key; });
    return found ? *found : nullptr;
}

std::vector<std::shared_ptr<User>> CsvUserRepository::all() const { return users_.all(); }

std::string CsvUserRepository::nextId() const { return users_.nextId("U"); }
