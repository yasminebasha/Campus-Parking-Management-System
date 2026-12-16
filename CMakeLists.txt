cmake_minimum_required(VERSION 3.14)
project(CampusParking CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Everything except main.cpp lives in a library so the app and the tests share it.
# Teammates: add your .cpp files to this list.
add_library(parking_core
  src/common/StringUtil.cpp
  src/models/User.cpp
  src/models/Student.cpp
  src/models/Staff.cpp
  src/models/Security.cpp
  src/models/UserFactory.cpp
  src/models/Vehicle.cpp
  src/models/ParkingPermit.cpp
  src/models/VisitorAuthorization.cpp
  src/models/ParkingAdministrator.cpp
  src/models/ParkingLot.cpp
  src/storage/CsvFile.cpp
  src/storage/CsvUserRepository.cpp
  src/storage/CsvVehicleRepository.cpp
  src/storage/CsvPermitRepository.cpp
  src/storage/CsvVisitorRepository.cpp
  src/controllers/UserController.cpp
  src/controllers/VehicleController.cpp
  src/controllers/PermitController.cpp
  src/controllers/VisitorController.cpp
  src/controllers/ParkingController.cpp
  src/controllers/GateController.cpp
  src/controllers/ViolationController.cpp
  src/controllers/RecordsController.cpp
  src/views/ConsoleView.cpp
)
target_include_directories(parking_core PUBLIC src)

add_executable(parking src/main.cpp)
target_link_libraries(parking PRIVATE parking_core)

enable_testing()
add_executable(run_tests tests/test_person1.cpp tests/test_person2.cpp)
target_link_libraries(run_tests PRIVATE parking_core)
add_test(NAME person1_person2_tests COMMAND run_tests)

add_executable(run_phase3_tests tests/test_phase3.cpp)
target_link_libraries(run_phase3_tests PRIVATE parking_core)
add_test(NAME phase3_integration_tests COMMAND run_phase3_tests)

add_executable(test_everything tests/test_everything.cpp)
target_link_libraries(test_everything PRIVATE parking_core)
add_test(NAME all_project_tests COMMAND test_everything)
