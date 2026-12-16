#include "ParkingAdministrator.h"

ParkingAdministrator::ParkingAdministrator(std::string userId, std::string fullName,
                                           std::string email, std::string phoneNumber,
                                           std::string passwordHash, std::string employeeId,
                                           std::string department)
    : Staff(userId, fullName, email, phoneNumber, passwordHash, employeeId, department) {}
