#pragma once
#include <string>
class Violation {
public:
    Violation(std::string id, std::string plate, std::string type,
              std::string date, std::string time, std::string details="")
      : id_(id), plate_(plate), type_(type), date_(date), time_(time), details_(details) {}
    const std::string& getId() const { return id_; }
    const std::string& getPlate() const { return plate_; }
    const std::string& getType() const { return type_; }
    const std::string& getDate() const { return date_; }
    const std::string& getTime() const { return time_; }
    const std::string& getDetails() const { return details_; }
private:
    std::string id_, plate_, type_, date_, time_, details_;
};
