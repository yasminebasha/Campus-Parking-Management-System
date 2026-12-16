#include "UserFactory.h"

#include <functional>
#include <map>

#include "ParkingAdministrator.h"
#include "Staff.h"
#include "Student.h"
#include "Security.h"

namespace {

using Creator = std::function<std::shared_ptr<User>(
    const std::string&, const std::string&, const std::string&,
    const std::string&, const std::string&, const std::vector<std::string>&)>;

const std::map<std::string, Creator>& registry() {
    static const std::map<std::string, Creator> r = {
        {"STUDENT",
         [](const std::string& id, const std::string& name, const std::string& email,
            const std::string& phone, const std::string& hash,
            const std::vector<std::string>& x) -> std::shared_ptr<User> {
             if (x.size() < 1) return nullptr;
             return std::make_shared<Student>(id, name, email, phone, hash, x[0]);
         }},
        {"STAFF",
         [](const std::string& id, const std::string& name, const std::string& email,
            const std::string& phone, const std::string& hash,
            const std::vector<std::string>& x) -> std::shared_ptr<User> {
             if (x.size() < 2) return nullptr;
             return std::make_shared<Staff>(id, name, email, phone, hash, x[0], x[1]);
         }},
        {"ADMIN",
         [](const std::string& id, const std::string& name, const std::string& email,
            const std::string& phone, const std::string& hash,
            const std::vector<std::string>& x) -> std::shared_ptr<User> {
             if (x.size() < 2) return nullptr;
             return std::make_shared<ParkingAdministrator>(id, name, email, phone, hash, x[0], x[1]);
         }},
        {"SECURITY",
         [](const std::string& id, const std::string& name, const std::string& email,
            const std::string& phone, const std::string& hash,
            const std::vector<std::string>& x) -> std::shared_ptr<User> {
             if (x.size() < 2) return nullptr;
             return std::make_shared<Security>(id, name, email, phone, hash, x[0], x[1]);
         }},
    };
    return r;
}

}  // namespace

std::shared_ptr<User> UserFactory::create(
    const std::string& typeTag, const std::string& userId,
    const std::string& fullName, const std::string& email,
    const std::string& phoneNumber, const std::string& passwordHash,
    const std::vector<std::string>& extras) {
    auto it = registry().find(typeTag);
    if (it == registry().end()) return nullptr;
    return it->second(userId, fullName, email, phoneNumber, passwordHash, extras);
}
