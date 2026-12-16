#pragma once
#include <memory>
#include <string>

#include "DataStore.h"
#include "IUserRepository.h"

// Keeps users in memory (DataStore<std::shared_ptr<User>>) and mirrors every
// change to a CSV file. The store holds User pointers, so Student and Staff
// objects live side by side (polymorphism).
class CsvUserRepository : public IUserRepository {
public:
    explicit CsvUserRepository(std::string filePath);

    bool add(std::shared_ptr<User> user) override;
    std::shared_ptr<User> findById(const std::string& userId) const override;
    std::shared_ptr<User> findByEmail(const std::string& email) const override;
    std::vector<std::shared_ptr<User>> all() const override;
    std::string nextId() const override;

private:
    void load();
    bool save() const;

    std::string filePath_;
    DataStore<std::shared_ptr<User>> users_;  // insertion order
};
