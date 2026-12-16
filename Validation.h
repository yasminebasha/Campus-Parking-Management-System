#pragma once

namespace util {

// FUNCTION TEMPLATE: works for any type that supports operator<
// (int, size_t, double, std::string, ...). The compiler generates a separate
// version for every type it is called with.
//
//   inRange(5, 1, 10)            -> true
//   inRange(plate.size(), 2u, 10u)
template <typename T>
bool inRange(const T& value, const T& low, const T& high) {
    return !(value < low) && !(high < value);
}

}  // namespace util
