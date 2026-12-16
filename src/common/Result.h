#pragma once
#include <string>

// Simple success/failure value returned by controllers so that the View can
// show a message without the controller ever printing anything itself.
struct Result {
    bool success;
    std::string message;

    static Result ok(std::string msg = "") { return {true, std::move(msg)}; }
    static Result fail(std::string msg) { return {false, std::move(msg)}; }
    explicit operator bool() const { return success; }
};
