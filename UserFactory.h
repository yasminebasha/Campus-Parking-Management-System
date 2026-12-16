#pragma once
#include <memory>
#include <string>
#include <vector>

#include "User.h"

// Rebuilds the right User subclass from a stored type tag. Adding a new role
// means adding one entry in UserFactory.cpp; no repository code changes (OCP).
class UserFactory {
public:
    // Returns nullptr if the tag is unknown or the extra fields are missing.
    static std::shared_ptr<User> create(const std::string& typeTag,
                                        const std::string& userId,
                                        const std::string& fullName,
                                        const std::string& email,
                                        const std::string& phoneNumber,
                                        const std::string& passwordHash,
                                        const std::vector<std::string>& extras);
};
