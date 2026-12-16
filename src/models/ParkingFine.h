#pragma once
#include <string>
class ParkingFine {
public:
    ParkingFine(std::string id, std::string violationId, double amount,
                bool paid=false, std::string paymentDate="")
      : id_(id), violationId_(violationId), amount_(amount), paid_(paid), paymentDate_(paymentDate) {}
    const std::string& getId() const { return id_; }
    const std::string& getViolationId() const { return violationId_; }
    double getAmount() const { return amount_; }
    bool isPaid() const { return paid_; }
    const std::string& getPaymentDate() const { return paymentDate_; }
    void pay(const std::string& date) { paid_=true; paymentDate_=date; }
private:
    std::string id_, violationId_;
    double amount_;
    bool paid_;
    std::string paymentDate_;
};
