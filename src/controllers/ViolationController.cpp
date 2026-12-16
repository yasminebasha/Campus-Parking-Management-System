#include "ViolationController.h"
#include "../models/Vehicle.h"
#include "../models/Authorization.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
static std::string cleanField(std::string s) {
    for(char& c:s) if(c==',' || c=='\n' || c=='\r') c=' ';
    return s;
}
ViolationController::ViolationController(std::string v,std::string f)
 : violationsFile_(std::move(v)),finesFile_(std::move(f)){load();}
void ViolationController::load() {
    { std::ifstream in(violationsFile_); std::string line;
      while(std::getline(in,line)){std::stringstream ss(line);std::string id,p,t,d,tm,det;
        if(std::getline(ss,id,',')&&std::getline(ss,p,',')&&std::getline(ss,t,',')&&
           std::getline(ss,d,',')&&std::getline(ss,tm,',')&&std::getline(ss,det))
          violations_.emplace_back(id,p,t,d,tm,det);}}
    { std::ifstream in(finesFile_); std::string line;
      while(std::getline(in,line)){std::stringstream ss(line);std::string id,vid,amt,paid,date;
        if(std::getline(ss,id,',')&&std::getline(ss,vid,',')&&std::getline(ss,amt,',')&&
           std::getline(ss,paid,',')&&std::getline(ss,date)){
          try{fines_.emplace_back(id,vid,std::stod(amt),paid=="1",date);}catch(...){}}}}
}
bool ViolationController::saveViolations() const {
 std::ofstream o(violationsFile_,std::ios::trunc);if(!o)return false;
 for(const auto& v:violations_)o<<v.getId()<<","<<v.getPlate()<<","<<cleanField(v.getType())<<","<<v.getDate()<<","<<v.getTime()<<","<<cleanField(v.getDetails())<<"\n";
 return bool(o);
}
bool ViolationController::saveFines() const {
 std::ofstream o(finesFile_,std::ios::trunc);if(!o)return false;
 o<<std::fixed<<std::setprecision(2);
 for(const auto& f:fines_)o<<f.getId()<<","<<f.getViolationId()<<","<<f.getAmount()<<","<<(f.isPaid()?1:0)<<","<<f.getPaymentDate()<<"\n";
 return bool(o);
}
Result ViolationController::recordViolation(const std::string& raw,const std::string& type,
 const std::string& date,const std::string& time,const std::string& details) {
 std::string plate=Vehicle::normalizePlate(raw);
 if(!Vehicle::isValidPlate(plate))return Result::fail("Invalid vehicle plate.");
 if(type.empty()||date.empty()||time.empty())return Result::fail("Violation type, date and time are required.");
 if(!Authorization::isValidDate(date))return Result::fail("Date must use YYYY-MM-DD.");
 if(time.size()!=5 || time[2]!=':' || time[0]<'0' || time[0]>'2' ||
    time[1]<'0' || time[1]>'9' || time[3]<'0' || time[3]>'5' ||
    time[4]<'0' || time[4]>'9' || (time[0]=='2' && time[1]>'3'))
    return Result::fail("Time must use 24-hour HH:MM format.");
 std::string id="VIO-"+std::to_string(violations_.size()+1);
 while(id.size()<7)id.insert(4,"0");
 violations_.emplace_back(id,plate,type,date,time,details);
 if(!saveViolations()){violations_.pop_back();return Result::fail("Could not save violation.");}
 return Result::ok("Violation "+id+" recorded.");
}
Result ViolationController::issueFine(const std::string& vid,double amount) {
 if(amount<=0)return Result::fail("Fine amount must be greater than zero.");
 bool found=false;for(const auto& v:violations_)if(v.getId()==vid)found=true;
 if(!found)return Result::fail("Violation not found.");
 for(const auto& f:fines_)if(f.getViolationId()==vid)return Result::fail("A fine already exists for this violation.");
 std::string id="FIN-"+std::to_string(fines_.size()+1);while(id.size()<7)id.insert(4,"0");
 fines_.emplace_back(id,vid,amount);
 if(!saveFines()){fines_.pop_back();return Result::fail("Could not save fine.");}
 return Result::ok("Fine "+id+" issued.");
}
Result ViolationController::payFine(const std::string& id,const std::string& date) {
 if(!Authorization::isValidDate(date))return Result::fail("Payment date must use YYYY-MM-DD.");
 for(auto& f:fines_) if(f.getId()==id) {
   if(f.isPaid()) return Result::fail("Fine is already paid.");
   ParkingFine previous=f;
   f.pay(date);
   if(!saveFines()) { f=previous; return Result::fail("Could not save payment."); }
   return Result::ok("Fine marked as paid.");
 }
 return Result::fail("Fine not found.");
}
std::vector<Violation> ViolationController::violationsByPlate(const std::string& raw) const {
 std::string p=Vehicle::normalizePlate(raw);std::vector<Violation> out;
 for(const auto& v:violations_) {
   if(v.getPlate()==p) out.push_back(v);
 }
 return out;
}
std::vector<ParkingFine> ViolationController::finesByViolation(const std::string& id) const {
 std::vector<ParkingFine> out;for(const auto& f:fines_)if(f.getViolationId()==id)out.push_back(f);return out;
}
