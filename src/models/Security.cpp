#include "Security.h"
Security::Security(std::string userId, std::string fullName, std::string email,
                   std::string phoneNumber, std::string passwordHash,
                   std::string employeeId, std::string department)
 : Staff(std::move(userId),std::move(fullName),std::move(email),std::move(phoneNumber),
         std::move(passwordHash),std::move(employeeId),std::move(department)) {}
