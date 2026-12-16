#pragma once
#include <string>

#include "Authorization.h"

// FR4 temporary parking authorization for a visitor's car.
// It is valid from startDate to endDate (both included) unless it is cancelled.
class VisitorAuthorization : public Authorization {
public:
    // New authorization.
    VisitorAuthorization(std::string authorizationId, std::string visitorName,
                         std::string plate, std::string startDate, std::string endDate,
                         std::string hostId);
    // Used when loading from the file.
    VisitorAuthorization(std::string authorizationId, std::string visitorName,
                         std::string plate, std::string startDate, std::string endDate,
                         std::string hostId, bool cancelled);

    const std::string& getVisitorName() const { return visitorName_; }
    const std::string& getStartDate() const { return startDate_; }
    const std::string& getEndDate() const { return endDate_; }
    const std::string& getHostId() const { return hostId_; }
    bool isCancelled() const { return cancelled_; }

    void cancel() { cancelled_ = true; }

    bool isValid(const std::string& today) const override;
    void print(std::ostream& out) const override;

private:
    std::string visitorName_;
    std::string startDate_;
    std::string endDate_;
    std::string hostId_;
    bool cancelled_;
};
