#pragma once
#include <iosfwd>
#include <string>
#include <vector>

// Abstract base class of every person who logs in to the system
// (Class Diagram, Section 11: <<abstract>> User).
//
// ABSTRACT CLASS : has pure virtual functions (= 0), so "User u;" will not
//                  compile; only Student, Staff, ... can be created.
// VIRTUAL FUNCS  : getRole(), getInstitutionalId(), getTypeTag(),
//                  extraFields() are pure virtual; viewProfile() and
//                  canRegisterVehicle() are virtual with a default body.
// POLYMORPHISM   : code that holds a User* / shared_ptr<User> calls the
//                  right subclass version at run time.
// ENCAPSULATION  : all state is private, including the logged-in flag.
class User {
public:
    // ---- Constructor type 2: PARAMETERIZED ----
    User(std::string userId, std::string fullName, std::string email,
         std::string phoneNumber, std::string passwordHash);

    // ---- Constructor type 3: COPY ----
    // A copy is a NEW object, so it never starts logged in, even if the
    // original is logged in.
    User(const User& other);
    User& operator=(const User& other);  // copy assignment (rule of three)

    virtual ~User() = default;  // virtual: deleting through User* is safe

    // ---- Operations from the class diagram ----
    bool login(const std::string& plainPassword);
    void logout();
    virtual std::string viewProfile() const;  // subclasses may extend it

    // ---- Pure virtual interface (must be overridden) ----
    virtual std::string getRole() const = 0;             // "Student", "Staff", ...
    virtual std::string getInstitutionalId() const = 0;  // studentID / employeeID
    virtual std::string getTypeTag() const = 0;          // key used in users.csv
    virtual std::vector<std::string> extraFields() const = 0;  // subclass columns
    // FR1: students and university staff may register vehicles. Subclasses
    // that must not (for example a future visitor role) can override this.
    virtual bool canRegisterVehicle() const { return true; }
    // FR2 / FR4 (Person 2): who may approve permits and who may authorize
    // visitors. Staff and ParkingAdministrator override these; students cannot.
    virtual bool canApprovePermits() const { return false; }
    virtual bool canRegisterVisitors() const { return false; }
    virtual bool canRecordViolations() const { return false; }
    virtual bool canIssueFines() const { return false; }

    // ---- OPERATOR OVERLOADING ----
    // Two users are the same account when their user IDs match.
    bool operator==(const User& other) const { return userId_ == other.userId_; }
    bool operator!=(const User& other) const { return !(*this == other); }

    // ---- Accessors ----
    const std::string& getUserId() const { return userId_; }
    const std::string& getFullName() const { return fullName_; }
    const std::string& getEmail() const { return email_; }
    const std::string& getPhoneNumber() const { return phoneNumber_; }
    const std::string& getPasswordHash() const { return passwordHash_; }
    bool isLoggedIn() const { return loggedIn_; }

    // Passwords are never stored in plain text. NOTE: this is a salted FNV-1a
    // hash, good enough for a course prototype but NOT production-grade.
    static std::string hashPassword(const std::string& plainPassword);

protected:
    // ---- Constructor type 1: DEFAULT ----
    // Protected because User is abstract: only subclasses can call it.
    User();

private:
    std::string userId_;
    std::string fullName_;
    std::string email_;
    std::string phoneNumber_;
    std::string passwordHash_;
    bool loggedIn_ = false;
};

// OPERATOR OVERLOADING (stream output). Because it calls virtual functions,
// it prints the right role for every subclass:  Dareen Khairy (Student, 2025)
std::ostream& operator<<(std::ostream& out, const User& user);
