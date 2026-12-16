#include "RecordsController.h"
#include "../models/Vehicle.h"
#include <sstream>
#include <iomanip>
std::string RecordsController::searchByPlate(const std::string& raw) const {
 std::string plate=Vehicle::normalizePlate(raw);std::ostringstream out;bool any=false;
 auto vehicle=vehicles_.findByPlate(plate);
 if(vehicle){out<<"VEHICLE: "<<*vehicle<<"\n";any=true;}
 for(const auto& p:permits_.findByPlate(plate)){out<<"PERMIT: "<<p<<"\n";any=true;}
 for(const auto& a:visitors_.findByPlate(plate)){out<<"VISITOR: "<<a<<"\n";any=true;}
 for(const auto& v:violations_.violationsByPlate(plate)){
   out<<"VIOLATION: "<<v.getId()<<" | "<<v.getType()<<" | "<<v.getDate()<<" "<<v.getTime()<<"\n";any=true;
   for(const auto& f:violations_.finesByViolation(v.getId()))
     out<<"FINE: "<<f.getId()<<" | "<<std::fixed<<std::setprecision(2)<<f.getAmount()
        <<" | "<<(f.isPaid()?"PAID":"UNPAID")<<"\n";
 }
 if(!any)return "No records found for plate "+plate+".";
 return out.str();
}
std::string RecordsController::searchById(const std::string& id) const {
 std::ostringstream out;bool any=false;
 auto vehicle=vehicles_.findById(id);
 if(vehicle){out<<"VEHICLE: "<<*vehicle<<"\n";any=true;}
 for(const auto& p:permits_.all())if(p.getId()==id){out<<"PERMIT: "<<p<<"\n";any=true;}
 for(const auto& a:visitors_.all())if(a.getId()==id){out<<"VISITOR: "<<a<<"\n";any=true;}
 for(const auto& v:violations_.allViolations())if(v.getId()==id){
   out<<"VIOLATION: "<<v.getId()<<" | "<<v.getPlate()<<" | "<<v.getType()<<" | "<<v.getDate()<<" "<<v.getTime()<<"\n";any=true;
   for(const auto& f:violations_.finesByViolation(v.getId()))
     out<<"FINE: "<<f.getId()<<" | "<<f.getAmount()<<" | "<<(f.isPaid()?"PAID":"UNPAID")<<"\n";
 }
 for(const auto& f:violations_.allFines())if(f.getId()==id){out<<"FINE: "<<f.getId()<<" | "<<f.getViolationId()<<" | "<<f.getAmount()<<" | "<<(f.isPaid()?"PAID":"UNPAID")<<"\n";any=true;}
 if(!any) return "No record found with ID "+id+".";
 return out.str();
}
