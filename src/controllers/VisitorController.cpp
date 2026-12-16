#include "VisitorController.h"

#include "../common/StringUtil.h"
#include "../models/Vehicle.h"

VisitorController::VisitorController(IVisitorRepository& visitors)
    : visitors_(visitors), today_(util::today()), lastId_("") {}

Result VisitorController::registerVisitor(const User& host, const std::string& visitorName,
                                          const std::string& plate, const std::string& startDate,
                                          const std::string& endDate) {
    if (!host.isLoggedIn()) return Result::fail("You must be logged in to register a visitor.");
    if (!host.canRegisterVisitors()) return Result::fail("Only university staff can register visitors.");

    std::string name = util::trim(visitorName);
    std::string key = Vehicle::normalizePlate(plate);
    if (name == "") return Result::fail("The visitor's name is required.");
    if (!Vehicle::isValidPlate(key))
        return Result::fail("Plate number must be 2-10 letters or digits (spaces and hyphens are ignored).");
    if (!Authorization::isValidDate(startDate) || !Authorization::isValidDate(endDate))
        return Result::fail("Dates must be written as YYYY-MM-DD.");
    if (endDate < startDate) return Result::fail("The end date is before the start date.");
    if (endDate < today_) return Result::fail("The visit is already over.");

    VisitorAuthorization authorization(visitors_.nextId(), name, key, startDate, endDate,
                                       host.getUserId());
    if (!visitors_.add(authorization)) return Result::fail("The authorization could not be saved.");
    lastId_ = authorization.getId();
    return Result::ok("Visitor " + name + " authorized for " + key + " from " + startDate + " to " +
                      endDate + " (" + authorization.getId() + ").");
}

Result VisitorController::cancel(const User& host, const std::string& authorizationId) {
    if (!host.isLoggedIn()) return Result::fail("You must be logged in.");
    if (!host.canRegisterVisitors()) return Result::fail("Only university staff can cancel visitor passes.");

    std::vector<VisitorAuthorization> all = visitors_.all();
    int n = all.size();
    for (int i = 0; i < n; i++) {
        if (all[i].getId() == authorizationId) {
            all[i].cancel();
            if (!visitors_.update(all[i])) return Result::fail("The change could not be saved.");
            return Result::ok("Authorization " + authorizationId + " cancelled.");
        }
    }
    return Result::fail("Authorization " + authorizationId + " was not found.");
}

bool VisitorController::isAuthorized(const std::string& plate) const {
    std::string key = Vehicle::normalizePlate(plate);
    std::vector<VisitorAuthorization> found = visitors_.findByPlate(key);
    int n = found.size();
    for (int i = 0; i < n; i++)
        if (found[i].isValid(today_)) return true;
    return false;
}
