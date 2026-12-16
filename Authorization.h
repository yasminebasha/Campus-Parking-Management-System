#pragma once
#include <iostream>
#include <string>

// Abstract base class: a permit and a visitor pass are both an "authorization"
// that allows a car to park.
//
// Inheritance   : ParkingPermit and VisitorAuthorization derive from it.
// Polymorphism  : each child decides for itself when it is valid (isValid)
//                 and how it is printed (print).
// Operator overloading : cout << authorization prints it.
// Static members: makeId and isValidDate belong to the class, not to an object.
class Authorization {
public:
    Authorization(std::string id, std::string plate) : id_(id), plate_(plate) {}
    virtual ~Authorization() {}

    const std::string& getId() const { return id_; }
    const std::string& getPlate() const { return plate_; }

    virtual bool isValid(const std::string& today) const = 0;  // pure virtual
    virtual void print(std::ostream& out) const = 0;

    friend std::ostream& operator<<(std::ostream& out, const Authorization& a) {
        a.print(out);
        return out;
    }

    // makeId("PRM", 7) gives "PRM-007"
    static std::string makeId(const std::string& prefix, int number) {
        std::string digits = "";
        while (number > 0) {
            digits = char('0' + number % 10) + digits;
            number = number / 10;
        }
        while (digits.size() < 3) digits = "0" + digits;
        return prefix + "-" + digits;
    }

    // Checks that the text looks like a date: YYYY-MM-DD.
    // Dates in this format can be compared with < and > as plain text.
    static bool isValidDate(const std::string& d) {
        if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
        for (int i = 0; i < 10; i++) {
            if (i == 4 || i == 7) continue;
            if (d[i] < '0' || d[i] > '9') return false;
        }
        int year = (d[0]-'0')*1000 + (d[1]-'0')*100 + (d[2]-'0')*10 + (d[3]-'0');
        int month = (d[5] - '0') * 10 + (d[6] - '0');
        int day = (d[8] - '0') * 10 + (d[9] - '0');
        if (year < 1 || month < 1 || month > 12 || day < 1) return false;
        const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        int maxDay = days[month-1];
        bool leap = (year%400==0) || (year%4==0 && year%100!=0);
        if (month==2 && leap) maxDay=29;
        return day <= maxDay;
    }

private:
    std::string id_;
    std::string plate_;
};
