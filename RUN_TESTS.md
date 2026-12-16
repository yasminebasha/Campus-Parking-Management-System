# Running the full test suite

From the project root:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The standalone combined runner can also be launched directly:

```bash
./build/test_everything
```

Expected result: **41/41 tests passed** (the test count may increase if more tests are added).

The individual source file `tests/test_everything.cpp` includes the Person 1, Person 2 and Phase 3 test cases in one runner. It should be built through the included CMake project so it links against the same `parking_core` library as the application.


Quick launchers are included: run `TEST_PROJECT.bat` on Windows or `./TEST_PROJECT.sh` on Linux/macOS.
