#pragma once
#include <string>
#include <vector>

#include "../common/Result.h"
#include "../models/User.h"
#include "../models/VisitorAuthorization.h"
#include "../storage/IVisitorRepository.h"

// FR4 / UC-04 Register Visitor: university staff give a visitor's car a temporary pass.
class VisitorController {
public:
    VisitorController(IVisitorRepository& visitors);

    // For tests: pretend today is another date (YYYY-MM-DD). Default is the real date.
    void setToday(const std::string& date) { today_ = date; }
    const std::string& getLastId() const { return lastId_; }

    // Checks: logged in, staff role, name and plate given, valid dates,
    // end date not before the start date, visit not already over.
    Result registerVisitor(const User& host, const std::string& visitorName,
                           const std::string& plate, const std::string& startDate,
                           const std::string& endDate);
    Result cancel(const User& host, const std::string& authorizationId);

    // INTEGRATION POINT for Person 3 (gate) and Person 4 (violations):
    // true when a valid (not cancelled, inside its dates) authorization exists for the plate.
    bool isAuthorized(const std::string& plate) const;

    std::vector<VisitorAuthorization> listAll() const { return visitors_.all(); }

private:
    IVisitorRepository& visitors_;
    std::string today_;
    std::string lastId_;
};
