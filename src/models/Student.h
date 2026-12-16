#pragma once
#include "User.h"

// A registered student.
// INHERITANCE: Student IS-A User; it reuses login/logout/profile code and
// only adds what is specific to students.
class Student : public User {
public:
    // Constructor type 1: DEFAULT (empty student)
    Student();
    // Constructor type 2: PARAMETERIZED
    Student(std::string userId, std::string fullName, std::string email,
            std::string phoneNumber, std::string passwordHash,
            std::string studentId);
    // Constructor type 3: COPY (calls the User copy constructor first)
    Student(const Student& other);
    Student& operator=(const Student& other) = default;

    // Overrides of the pure virtual functions declared in User
    std::string getRole() const override { return "Student"; }
    std::string getInstitutionalId() const override { return studentId_; }
    std::string getTypeTag() const override { return "STUDENT"; }
    std::vector<std::string> extraFields() const override { return {studentId_}; }

    const std::string& getStudentId() const { return studentId_; }

private:
    std::string studentId_;
};
