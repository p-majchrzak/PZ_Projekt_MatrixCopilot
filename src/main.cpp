#include "matrix.h"

#include <exception>
#include <iostream>
#include <utility>

namespace {

template <typename Test>
void run_test(const char* name, bool expected, Test&& test, int& failures)
{
    bool actual = false;
    try {
        std::forward<Test>(test)();
        actual = true;
    } catch (const std::exception& error) {
        std::cout << "  Exception: " << error.what() << '\n';
    } catch (...) {
        std::cout << "  Exception: unknown error\n";
    }

    const bool passed = actual == expected;
    std::cout << (passed ? "PASS" : "FAIL") << ": " << name
              << " (expected " << (expected ? "success" : "failure")
              << ", got " << (actual ? "success" : "failure") << ")\n";
    if (!passed) {
        ++failures;
    }
}

} // namespace

int main()
{
    int failures = 0;
    int initial_data[] = {7};
    int larger_data[] = {1, 2, 3, 4};

    run_test("default constructor creates an empty matrix", true, [] {
        matrix created;
    }, failures);

    run_test("size constructor creates a 1x1 matrix", true, [] {
        matrix created(1);
    }, failures);

    run_test("size constructor creates a matrix larger than 1x1", true, [] {
        matrix created(3);
    }, failures);

    run_test("data constructor creates a 1x1 matrix", true, [&] {
        matrix created(1, initial_data);
    }, failures);

    run_test("data constructor creates a 2x2 matrix", true, [&] {
        matrix created(2, larger_data);
    }, failures);

    run_test("copy constructor copies a 2x2 matrix", true, [&] {
        matrix original(2, larger_data);
        matrix copied(original);
    }, failures);

    run_test("alokuj reallocates a 1x1 matrix to 3x3", true, [&] {
        matrix created(1, initial_data);
        created.alokuj(3);
    }, failures);

    run_test("alokuj accepts the existing matrix size", true, [&] {
        matrix created(2, larger_data);
        created.alokuj(2);
    }, failures);

    if (failures != 0) {
        std::cout << failures << " test(s) failed.\n";
        return 1;
    }

    std::cout << "All tests passed.\n";
    return 0;
}
