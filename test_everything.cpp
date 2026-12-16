// One combined runner for all team tests.
// The existing test files each define their own main(), so rename those
// entry points while including their test cases in this single translation unit.
#define main person1_test_entry
#include "test_person1.cpp"
#undef main

#define main person2_test_entry
#include "test_person2.cpp"
#undef main

#define main phase3_test_entry
#include "test_phase3.cpp"
#undef main

int main() { return runAllTests(); }
