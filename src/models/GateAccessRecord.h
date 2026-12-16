#pragma once
#include <string>

// Records one attempted or successful vehicle entry/exit at a gate.
class GateAccessRecord {
public:
    GateAccessRecord(std::string id, std::string plate, std::string action,
                     std::string date, std::string time, std::string result,
                     std::string spaceId="")
      : id_(id), plate_(plate), action_(action), date_(date), time_(time),
        result_(result), spaceId_(spaceId) {}
    const std::string& getId() const { return id_; }
    const std::string& getPlate() const { return plate_; }
    const std::string& getAction() const { return action_; }
    const std::string& getDate() const { return date_; }
    const std::string& getTime() const { return time_; }
    const std::string& getResult() const { return result_; }
    const std::string& getSpaceId() const { return spaceId_; }
private:
    std::string id_, plate_, action_, date_, time_, result_, spaceId_;
};
