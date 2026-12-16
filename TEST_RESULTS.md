# Automated Test Results — Phase 3

Execution environment: clean CMake build using GNU C++ 14.2.0, C++17 mode.

Commands executed from the project root:

```bash
cmake -S . -B build
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/test_everything
```

Results from the final combined runner:

- **43/43 individual test cases passed**.
- CTest: **3/3 test targets passed**.
- No compiler warnings were emitted with the configured `-Wall -Wextra -Wpedantic` flags.
- Console application launch and clean exit were smoke-tested.

Coverage includes vehicle registration and duplicate rejection, account validation and login, inheritance and polymorphism, CSV persistence, permit requests/approval/payment/expiry, visitor registration and date validity, parking-space allocation and release, gate authorization/denial, automatic violation recording, fine issue/payment, administrative search, Security-role violation recording, and expired visitor denial.

Important distinction: AT-04's five-second update requirement is supported by synchronous in-memory occupancy updates and covered by parking-state tests, but the five-second performance target must still be demonstrated manually on the team's target computer. Manual scenarios are listed in `MANUAL_TEST_PLAN.md`; fill in the actual tester/date/result fields after running them.
