#pragma once
#include <string>

namespace util {

// Removes leading and trailing whitespace.
std::string trim(const std::string& s);

// Today's date as YYYY-MM-DD (local time).
std::string today();

}  // namespace util
