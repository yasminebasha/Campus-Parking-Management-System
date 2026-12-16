#pragma once
#include <iosfwd>
#include <string>

// A registered vehicle (class diagram: Vehicle). Owned by exactly one User,
// referenced by ownerId so the model has no dependency on the User class.
class Vehicle {
public:
    // ---- Constructor type 1: DEFAULT (empty vehicle) ----
    Vehicle();

    // ---- Constructor type 2: PARAMETERIZED ----
    Vehicle(std::string vehicleId, std::string plateNumber, std::string make,
            std::string model, std::string color, std::string ownerId,
            std::string registrationDocument, std::string registeredOn);

    // ---- Constructor type 3: COPY ----
    Vehicle(const Vehicle& other);
    Vehicle& operator=(const Vehicle& other) = default;

    // ---- Operations from the class diagram ----
    bool updateDetails(const std::string& make, const std::string& model);
    const std::string& getPlateNumber() const { return plateNumber_; }

    // ---- OPERATOR OVERLOADING ----
    // Business rule "one plate = one vehicle": two vehicles are equal when
    // their (normalized) plates are equal, whatever the owner or model is.
    bool operator==(const Vehicle& other) const { return plateNumber_ == other.plateNumber_; }
    bool operator!=(const Vehicle& other) const { return !(*this == other); }
    // Lets std::sort order vehicles alphabetically by plate.
    bool operator<(const Vehicle& other) const { return plateNumber_ < other.plateNumber_; }

    // ---- Accessors ----
    const std::string& getVehicleId() const { return vehicleId_; }
    const std::string& getMake() const { return make_; }
    const std::string& getModel() const { return model_; }
    const std::string& getColor() const { return color_; }
    const std::string& getOwnerId() const { return ownerId_; }
    const std::string& getRegistrationDocument() const { return registrationDocument_; }
    const std::string& getRegisteredOn() const { return registeredOn_; }

    // ---- Plate rules (business rule: one plate = one vehicle) ----
    // Canonical form used for storing and comparing plates: upper-case, with
    // spaces and hyphens removed, so "abc 123" and "ABC-123" are the same plate.
    static std::string normalizePlate(const std::string& rawPlate);
    // A normalized plate must be 2-10 letters/digits.
    static bool isValidPlate(const std::string& normalizedPlate);

private:
    std::string vehicleId_;
    std::string plateNumber_;  // always stored normalized
    std::string make_;
    std::string model_;
    std::string color_;
    std::string ownerId_;
    std::string registrationDocument_;
    std::string registeredOn_;
};

// OPERATOR OVERLOADING (stream output): std::cout << vehicle;
std::ostream& operator<<(std::ostream& out, const Vehicle& vehicle);
