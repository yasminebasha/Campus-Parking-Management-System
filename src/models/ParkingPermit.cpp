#include "ParkingPermit.h"

ParkingPermit::ParkingPermit(std::string permitId, std::string vehicleId, std::string plate,
                             std::string ownerId)
    : Authorization(permitId, plate), vehicleId_(vehicleId), ownerId_(ownerId),
      status_("pending"), expiryDate_("") {}

ParkingPermit::ParkingPermit(std::string permitId, std::string vehicleId, std::string plate,
                             std::string ownerId, std::string status, std::string expiryDate)
    : Authorization(permitId, plate), vehicleId_(vehicleId), ownerId_(ownerId),
      status_(status), expiryDate_(expiryDate) {}

void ParkingPermit::approve(const std::string& expiryDate) {
    status_ = "approved";
    expiryDate_ = expiryDate;
}

void ParkingPermit::reject() { status_ = "rejected"; }
void ParkingPermit::issue() { status_ = "issued"; }
void ParkingPermit::expire() { status_ = "expired"; }

bool ParkingPermit::isValid(const std::string& today) const {
    return status_ == "issued" && today <= expiryDate_;
}

void ParkingPermit::print(std::ostream& out) const {
    out << "Permit " << getId() << "  " << getPlate() << "  " << status_;
    if (expiryDate_ != "") out << "  expires " << expiryDate_;
}
