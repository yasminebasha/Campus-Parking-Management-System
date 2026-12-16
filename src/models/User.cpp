#include "User.h"

#include <cstdint>
#include <iomanip>
#include <ostream>
#include <sstream>

// Constructor 1: default (strings are empty, not logged in)
User::User() = default;

// Constructor 2: parameterized
User::User(std::string userId, std::string fullName, std::string email,
           std::string phoneNumber, std::string passwordHash)
    : userId_(std::move(userId)),
      fullName_(std::move(fullName)),
      email_(std::move(email)),
      phoneNumber_(std::move(phoneNumber)),
      passwordHash_(std::move(passwordHash)) {}

// Constructor 3: copy (a copy is never logged in)
User::User(const User& other)
    : userId_(other.userId_),
      fullName_(other.fullName_),
      email_(other.email_),
      phoneNumber_(other.phoneNumber_),
      passwordHash_(other.passwordHash_),
      loggedIn_(false) {}

User& User::operator=(const User& other) {
    if (this != &other) {
        userId_ = other.userId_;
        fullName_ = other.fullName_;
        email_ = other.email_;
        phoneNumber_ = other.phoneNumber_;
        passwordHash_ = other.passwordHash_;
        loggedIn_ = false;
    }
    return *this;
}

bool User::login(const std::string& plainPassword) {
    loggedIn_ = (hashPassword(plainPassword) == passwordHash_);
    return loggedIn_;
}

void User::logout() { loggedIn_ = false; }

std::string User::viewProfile() const {
    std::ostringstream out;
    out << "User ID : " << userId_ << "\n"
        << "Name    : " << fullName_ << "\n"
        << "Role    : " << getRole() << " (" << getInstitutionalId() << ")\n"
        << "Email   : " << email_ << "\n"
        << "Phone   : " << phoneNumber_;
    return out.str();
}

std::string User::hashPassword(const std::string& plainPassword) {
    const std::string salted = "campus-parking-salt:" + plainPassword;
    std::uint64_t h = 1469598103934665603ULL;  // FNV-1a 64-bit offset basis
    for (unsigned char c : salted) {
        h ^= c;
        h *= 1099511628211ULL;  // FNV prime
    }
    std::ostringstream out;
    out << std::hex << std::setw(16) << std::setfill('0') << h;
    return out.str();
}

std::ostream& operator<<(std::ostream& out, const User& user) {
    return out << user.getFullName() << " (" << user.getRole() << ", "
               << user.getInstitutionalId() << ")";
}
