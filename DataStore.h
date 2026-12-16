#pragma once
#include <cstddef>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

// CLASS TEMPLATE: one generic in-memory collection reused for any record type.
//   DataStore<Vehicle>                 -> used by CsvVehicleRepository
//   DataStore<std::shared_ptr<User>>   -> used by CsvUserRepository
// Persons 2-4 can reuse it for permits, parking spaces, fines, ...
//
// Because it is a template, the code lives entirely in this header.
template <typename T>
class DataStore {
public:
    void add(T item) { items_.push_back(std::move(item)); }

    // Undo the last add() (used when saving to disk fails).
    void removeLast() {
        if (!items_.empty()) items_.pop_back();
    }

    // MEMBER FUNCTION TEMPLATE: Predicate can be any lambda or function
    // taking `const T&` and returning bool. Returns nullptr if nothing matches.
    template <typename Predicate>
    const T* findIf(Predicate matches) const {
        for (const T& item : items_) {
            if (matches(item)) return &item;
        }
        return nullptr;
    }

    // All items that satisfy the predicate.
    template <typename Predicate>
    std::vector<T> filter(Predicate matches) const {
        std::vector<T> out;
        for (const T& item : items_) {
            if (matches(item)) out.push_back(item);
        }
        return out;
    }

    // Next sequential ID such as "V001", "U002".
    std::string nextId(const std::string& prefix) const {
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%s%03zu", prefix.c_str(), items_.size() + 1);
        return buf;
    }

    const std::vector<T>& all() const { return items_; }
    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }

    // OPERATOR OVERLOADING: store[i] gives the i-th item.
    const T& operator[](std::size_t index) const { return items_[index]; }

private:
    std::vector<T> items_;
};
