#include "VisitorAuthorization.h"

VisitorAuthorization::VisitorAuthorization(std::string authorizationId, std::string visitorName,
                                           std::string plate, std::string startDate,
                                           std::string endDate, std::string hostId)
    : Authorization(authorizationId, plate), visitorName_(visitorName), startDate_(startDate),
      endDate_(endDate), hostId_(hostId), cancelled_(false) {}

VisitorAuthorization::VisitorAuthorization(std::string authorizationId, std::string visitorName,
                                           std::string plate, std::string startDate,
                                           std::string endDate, std::string hostId,
                                           bool cancelled)
    : Authorization(authorizationId, plate), visitorName_(visitorName), startDate_(startDate),
      endDate_(endDate), hostId_(hostId), cancelled_(cancelled) {}

bool VisitorAuthorization::isValid(const std::string& today) const {
    return !cancelled_ && startDate_ <= today && today <= endDate_;
}

void VisitorAuthorization::print(std::ostream& out) const {
    out << "Visitor " << getId() << "  " << visitorName_ << "  " << getPlate() << "  "
        << startDate_ << " -> " << endDate_;
    if (cancelled_) out << "  (cancelled)";
}
