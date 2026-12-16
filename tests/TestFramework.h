#pragma once
// Tiny dependency-free test framework (no network/package install needed).
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& testRegistry() {
    static std::vector<TestCase> r;
    return r;
}

inline int& failureCount() {
    static int n = 0;
    return n;
}

struct TestRegistrar {
    TestRegistrar(const std::string& name, std::function<void()> body) {
        testRegistry().push_back({name, std::move(body)});
    }
};

#define TEST(name)                                          \
    static void name();                                     \
    static TestRegistrar registrar_##name(#name, name);     \
    static void name()

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            std::cout << "    FAILED: " #cond " (" << __FILE__ << ":" << __LINE__ << ")\n"; \
            ++failureCount();                                                    \
        }                                                                        \
    } while (0)

#define CHECK_EQ(actual, expected)                                               \
    do {                                                                         \
        auto a_ = (actual);                                                      \
        auto e_ = (expected);                                                    \
        if (!(a_ == e_)) {                                                       \
            std::cout << "    FAILED: " #actual " == " #expected " (got '" << a_ \
                      << "', expected '" << e_ << "') (" << __FILE__ << ":" << __LINE__ << ")\n"; \
            ++failureCount();                                                    \
        }                                                                        \
    } while (0)

inline int runAllTests() {
    int failedTests = 0;
    for (const auto& t : testRegistry()) {
        const int before = failureCount();
        t.body();
        const bool ok = failureCount() == before;
        if (!ok) ++failedTests;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << t.name << "\n";
    }
    std::cout << "\n" << (testRegistry().size() - failedTests) << "/" << testRegistry().size()
              << " tests passed\n";
    return failedTests == 0 ? 0 : 1;
}
