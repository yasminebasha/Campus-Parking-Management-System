#include "Student.h"

// Default: User() runs first, then studentId_ is empty.
Student::Student() : User(), studentId_() {}

// Parameterized: forwards the shared fields to the base class.
Student::Student(std::string userId, std::string fullName, std::string email,
                 std::string phoneNumber, std::string passwordHash,
                 std::string studentId)
    : User(std::move(userId), std::move(fullName), std::move(email),
           std::move(phoneNumber), std::move(passwordHash)),
      studentId_(std::move(studentId)) {}

// Copy: the base part is copied by User's copy constructor.
Student::Student(const Student& other)
    : User(other), studentId_(other.studentId_) {}
