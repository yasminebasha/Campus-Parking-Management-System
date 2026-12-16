#pragma once
#include <memory>
#include <string>
#include <vector>

#include "../models/User.h"

// Abstraction the controllers depend on (Dependency Inversion). Swap the CSV
// implementation for SQLite or an in-memory fake without touching controllers.
class IUserRepository {
public:
    virtual ~IUserRepository() = default;

    // Returns false if the userId or email already exists.
    virtual bool add(std::shared_ptr<User> user) = 0;
    virtual std::shared_ptr<User> findById(const std::string& userId) const = 0;
    virtual std::shared_ptr<User> findByEmail(const std::string& email) const = 0;
    virtual std::vector<std::shared_ptr<User>> all() const = 0;
    virtual std::string nextId() const = 0;  // "U001", "U002", ...
};
