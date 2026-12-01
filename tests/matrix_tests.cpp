/**
 * @file matrix_tests.cpp
 * @brief Test runner for the matrix class.
 *
 * Constructs matrix objects and verifies constructors, matrix operations,
 * scalar operations, comparisons, overflow handling, and output formatting.
 */

#include "matrix.h"

#include <exception>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

/**
 * @brief Checks a test condition and reports a failure through an exception.
 * @param condition Condition that must be true.
 * @param message Description of the failed requirement.
 * @throws std::runtime_error If condition is false.
 */
void require(bool condition, const char* message)
{
    if (!condition) {
        throw std::runtime_error(message);
    }
}

/**
 * @brief Reads an element from a matrix for use in test assertions.
 * @param value Matrix to read.
 * @param row Zero-based row index.
 * @param column Zero-based column index.
 * @return Element at the requested position.
 * @throws std::out_of_range If row or column is outside the matrix.
 */
int read_element(const matrix& value, int row, int column)
{
    return value.pokaz(row, column);
}

/**
 * @brief Checks that a square matrix matches an expected row-major array.
 * @param actual Matrix to verify.
 * @param expected Pointer to size*size expected elements.
 * @param size Matrix size.
 * @param message Description of the failed requirement.
 * @throws std::runtime_error If an element differs from the expected value.
 */
void require_matrix(const matrix& actual, const int* expected, int size, const char* message)
{
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            require(read_element(actual, row, column) == expected[row * size + column],
                    message);
        }
    }
}

/**
 * @brief Executes one test and updates the failure count.
 * @tparam Test Callable test type.
 * @param name Human-readable test name.
 * @param expected Whether the test is expected to complete successfully.
 * @param test Callable containing the test operations.
 * @param failures Reference to the total failure count.
 *
 * Standard and unknown exceptions thrown by a test are caught, presented on
 * standard output, and compared with the expected outcome.
 */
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

/**
 * @brief Runs the matrix test suite and reports the result.
 *
 * The function creates matrix objects using the default, size-based, data,
 * copy, and allocation-based constructors. It executes matrix, scalar, and
 * comparison operations; verifies returned values and in-place behavior;
 * and checks invalid-input and overflow handling.
 *
 * Each test is run through run_test(), which catches standard and unknown
 * exceptions, prints PASS or FAIL on standard output, and increments the
 * failure count when the actual result differs from the expected result.
 * The final summary reports whether every test passed.
 *
 * @return Zero if all tests pass; one if at least one test fails.
 */
int main()
{
    int failures = 0;
    int initial_data[] = {7};
    int larger_data[] = {1, 2, 3, 4};
    int distinct_data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int random_data[] = {-1, -1, -1, -1, -1, -1, -1, -1, -1};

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

    run_test("copy assignment replaces storage with an independent matrix copy",
             true, [&] {
        matrix original(2, larger_data);
        matrix assigned(1, initial_data);
        matrix& returned = (assigned = original);
        require(&returned == &assigned,
                "copy assignment should return this matrix");
        require(assigned == original,
                "copy assignment did not copy matrix size and elements");
        assigned.wstaw(0, 0, 99);
        require(original.pokaz(0, 0) == 1,
                "copy assignment produced aliased storage");
        assigned = assigned;
        require(assigned.pokaz(0, 0) == 99,
                "self-assignment changed matrix contents");
        matrix empty;
        assigned = empty;
        require(assigned == empty,
                "copy assignment did not handle an empty matrix");
    }, failures);

    run_test("alokuj reallocates a 1x1 matrix to 3x3", true, [&] {
        matrix created(1, initial_data);
        created.alokuj(3);
    }, failures);

    run_test("alokuj accepts the existing matrix size", true, [&] {
        matrix created(2, larger_data);
        created.alokuj(2);
    }, failures);

    run_test("diagonalna writes the main diagonal and clears other elements", true, [&] {
        matrix created(3, distinct_data);
        int values[] = {11, 22, 33};
        matrix& returned = created.diagonalna(values);
        require(&returned == &created, "diagonalna should return this matrix");
        const int expected[] = {11, 0, 0, 0, 22, 0, 0, 0, 33};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "diagonalna produced an incorrect element");
            }
        }
    }, failures);

    run_test("diagonalna rejects a null data pointer", false, [&] {
        matrix created(2);
        created.diagonalna(nullptr);
    }, failures);

    run_test("diagonalna_k writes an upper diagonal", true, [&] {
        matrix created(3, distinct_data);
        int values[] = {12, 23};
        created.diagonalna_k(1, values);
        const int expected[] = {0, 12, 0, 0, 0, 23, 0, 0, 0};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "diagonalna_k produced an incorrect upper diagonal");
            }
        }
    }, failures);

    run_test("diagonalna_k with zero writes the main diagonal", true, [&] {
        matrix created(3, distinct_data);
        int values[] = {11, 22, 33};
        created.diagonalna_k(0, values);
        const int expected[] = {11, 0, 0, 0, 22, 0, 0, 0, 33};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "diagonalna_k with zero produced an incorrect element");
            }
        }
    }, failures);

    run_test("diagonalna_k writes a lower diagonal", true, [&] {
        matrix created(3, distinct_data);
        int values[] = {21, 32};
        created.diagonalna_k(-1, values);
        const int expected[] = {0, 0, 0, 21, 0, 0, 0, 32, 0};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "diagonalna_k produced an incorrect lower diagonal");
            }
        }
    }, failures);

    run_test("diagonalna_k clears the matrix for a positive out-of-range offset",
             true, [&] {
        matrix created(3, distinct_data);
        int values[] = {1};
        const int zeros[] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
        matrix& returned = created.diagonalna_k(3, values);
        require(&returned == &created, "diagonalna_k should return this matrix");
        require_matrix(created, zeros, 3,
                       "diagonalna_k did not clear the matrix for an invalid offset");
    }, failures);

    run_test("diagonalna_k clears the matrix for a negative out-of-range offset",
             true, [&] {
        matrix created(3, distinct_data);
        int values[] = {1};
        const int zeros[] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
        matrix& returned = created.diagonalna_k(-3, values);
        require(&returned == &created, "diagonalna_k should return this matrix");
        require_matrix(created, zeros, 3,
                       "diagonalna_k did not clear the matrix for an invalid offset");
    }, failures);

    run_test("diagonalna_k rejects a null data pointer", false, [&] {
        matrix created(2);
        created.diagonalna_k(0, nullptr);
    }, failures);

    run_test("kolumna copies values into the selected column", true, [&] {
        matrix created(3, distinct_data);
        int values[] = {10, 20, 30};
        matrix& returned = created.kolumna(1, values);
        require(&returned == &created, "kolumna should return this matrix");
        const int expected[] = {1, 10, 3, 4, 20, 6, 7, 30, 9};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "kolumna changed an incorrect element");
            }
        }
    }, failures);

    run_test("kolumna rejects an out-of-range index", false, [&] {
        matrix created(2);
        int values[] = {1, 2};
        created.kolumna(2, values);
    }, failures);

    run_test("kolumna rejects a null data pointer", false, [&] {
        matrix created(2);
        created.kolumna(1, nullptr);
    }, failures);

    run_test("wiersz copies values into the selected row", true, [&] {
        matrix created(3, distinct_data);
        int values[] = {10, 20, 30};
        matrix& returned = created.wiersz(1, values);
        require(&returned == &created, "wiersz should return this matrix");
        const int expected[] = {1, 2, 3, 10, 20, 30, 7, 8, 9};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "wiersz changed an incorrect element");
            }
        }
    }, failures);

    run_test("wiersz rejects an out-of-range index", false, [&] {
        matrix created(2);
        int values[] = {1, 2};
        created.wiersz(-1, values);
    }, failures);

    run_test("wiersz rejects a null data pointer", false, [&] {
        matrix created(2);
        created.wiersz(1, nullptr);
    }, failures);

    run_test("przekatna writes ones only on the main diagonal", true, [&] {
        int data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        matrix created(3, data);
        matrix& returned = created.przekatna();
        require(&returned == &created, "przekatna should return this matrix");
        const int expected[] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "przekatna produced an incorrect element");
            }
        }
    }, failures);

    run_test("pod_przekatna writes ones strictly below the main diagonal", true, [&] {
        int data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        matrix created(3, data);
        matrix& returned = created.pod_przekatna();
        require(&returned == &created, "pod_przekatna should return this matrix");
        const int expected[] = {0, 0, 0, 1, 0, 0, 1, 1, 0};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "pod_przekatna produced an incorrect element");
            }
        }
    }, failures);

    run_test("nad_przekatna writes ones strictly above the main diagonal", true, [&] {
        int data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        matrix created(3, data);
        matrix& returned = created.nad_przekatna();
        require(&returned == &created, "nad_przekatna should return this matrix");
        const int expected[] = {0, 1, 1, 0, 0, 1, 0, 0, 0};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "nad_przekatna produced an incorrect element");
            }
        }
    }, failures);

    run_test("szachownica matches the 4x4 assignment example", true, [&] {
        int data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
        matrix created(4, data);
        matrix& returned = created.szachownica();
        require(&returned == &created, "szachownica should return this matrix");
        const int expected[] = {
            0, 1, 0, 1,
            1, 0, 1, 0,
            0, 1, 0, 1,
            1, 0, 1, 0
        };
        for (int row = 0; row < 4; ++row) {
            for (int column = 0; column < 4; ++column) {
                require(created.pokaz(row, column) == expected[row * 4 + column],
                        "szachownica produced an incorrect element");
            }
        }
    }, failures);

    run_test("wstaw writes and pokaz returns the selected element", true, [&] {
        matrix created(3, distinct_data);
        matrix& returned = created.wstaw(1, 2, 42);
        require(&returned == &created, "wstaw should return this matrix");
        require(created.pokaz(1, 2) == 42, "wstaw did not update the requested element");
        require(created.pokaz(2, 1) == 8, "wstaw changed a different element");
    }, failures);

    run_test("wstaw rejects negative row indices", false, [&] {
        matrix created(3, distinct_data);
        created.wstaw(-1, 0, 42);
    }, failures);

    run_test("wstaw rejects negative column indices", false, [&] {
        matrix created(3, distinct_data);
        created.wstaw(0, -1, 42);
    }, failures);

    run_test("wstaw rejects row indices past the matrix size", false, [&] {
        matrix created(3, distinct_data);
        created.wstaw(3, 0, 42);
    }, failures);

    run_test("wstaw rejects column indices past the matrix size", false, [&] {
        matrix created(3, distinct_data);
        created.wstaw(0, 3, 42);
    }, failures);

    run_test("pokaz rejects negative column indices", false, [&] {
        matrix created(3, distinct_data);
        (void)created.pokaz(0, -1);
    }, failures);

    run_test("pokaz rejects negative row indices", false, [&] {
        matrix created(3, distinct_data);
        (void)created.pokaz(-1, 0);
    }, failures);

    run_test("pokaz rejects row indices past the matrix size", false, [&] {
        matrix created(3, distinct_data);
        (void)created.pokaz(3, 0);
    }, failures);

    run_test("pokaz rejects column indices past the matrix size", false, [&] {
        matrix created(3, distinct_data);
        (void)created.pokaz(0, 3);
    }, failures);

    run_test("dowroc transposes a matrix with distinct values", true, [&] {
        matrix created(3, distinct_data);
        matrix& returned = created.dowroc();
        require(&returned == &created, "dowroc should return this matrix");
        const int expected[] = {1, 4, 7, 2, 5, 8, 3, 6, 9};
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == expected[row * 3 + column],
                        "dowroc produced an incorrect transposed element");
            }
        }
    }, failures);

    run_test("losuj fills every element with a digit from 0 to 9", true, [&] {
        matrix created(3, distinct_data);
        matrix& returned = created.losuj();
        require(&returned == &created, "losuj should return this matrix");
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                const int value = created.pokaz(row, column);
                require(value >= 0 && value <= 9, "losuj produced a value outside 0..9");
            }
        }
    }, failures);

    run_test("losuj(x) changes exactly x elements to digits from 0 to 9", true, [&] {
        matrix created(3, random_data);
        matrix& returned = created.losuj(4);
        require(&returned == &created, "losuj(x) should return this matrix");
        int changed = 0;
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                const int value = created.pokaz(row, column);
                if (value != -1) {
                    require(value >= 0 && value <= 9,
                            "losuj(x) produced a value outside 0..9");
                    ++changed;
                }
            }
        }
        require(changed == 4, "losuj(x) changed a different number of elements");
    }, failures);

    run_test("losuj(0) does not change any elements", true, [&] {
        matrix created(3, random_data);
        created.losuj(0);
        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                require(created.pokaz(row, column) == -1,
                        "losuj(0) changed an element");
            }
        }
    }, failures);

    run_test("losuj(x) rejects a negative count", false, [&] {
        matrix created(3, random_data);
        created.losuj(-1);
    }, failures);

    run_test("losuj(x) rejects a count larger than the number of elements", false, [&] {
        matrix created(3, random_data);
        created.losuj(10);
    }, failures);

    int diagonal_values[] = {10, 20, 30};
    const int main_diagonal[] = {10, 0, 0, 0, 20, 0, 0, 0, 30};
    const int upper_diagonal[] = {0, 10, 0, 0, 0, 20, 0, 0, 0};
    const int lower_diagonal[] = {0, 0, 0, 10, 0, 0, 0, 20, 0};
    const int upper_edge_diagonal[] = {0, 0, 10, 0, 0, 0, 0, 0, 0};
    const int lower_edge_diagonal[] = {0, 0, 0, 0, 0, 0, 10, 0, 0};
    const int empty_matrix[] = {0, 0, 0, 0, 0, 0, 0, 0, 0};

    run_test("diagonalna writes table values on the main diagonal and zeros elsewhere",
             true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna(diagonal_values);
        require_matrix(created, main_diagonal, 3,
                       "diagonalna produced an incorrect matrix");
    }, failures);

    run_test("diagonalna_k(0) matches the main diagonal", true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna_k(0, diagonal_values);
        require_matrix(created, main_diagonal, 3,
                       "diagonalna_k(0) produced an incorrect matrix");
    }, failures);

    run_test("diagonalna_k(1) places values one diagonal above the main diagonal",
             true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna_k(1, diagonal_values);
        require_matrix(created, upper_diagonal, 3,
                       "diagonalna_k(1) produced an incorrect matrix");
    }, failures);

    run_test("diagonalna_k(-1) places values one diagonal below the main diagonal",
             true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna_k(-1, diagonal_values);
        require_matrix(created, lower_diagonal, 3,
                       "diagonalna_k(-1) produced an incorrect matrix");
    }, failures);

    run_test("diagonalna_k(2) places values on the upper edge diagonal", true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna_k(2, diagonal_values);
        require_matrix(created, upper_edge_diagonal, 3,
                       "diagonalna_k(2) produced an incorrect matrix");
    }, failures);

    run_test("diagonalna_k(-2) places values on the lower edge diagonal", true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna_k(-2, diagonal_values);
        require_matrix(created, lower_edge_diagonal, 3,
                       "diagonalna_k(-2) produced an incorrect matrix");
    }, failures);

    run_test("diagonalna_k accepts an out-of-range shift on an empty matrix",
             true, [&] {
        matrix created;
        matrix& returned = created.diagonalna_k(
            std::numeric_limits<int>::max(), nullptr);
        require(&returned == &created, "diagonalna_k should return this matrix");
    }, failures);

    run_test("diagonalna_k clears an out-of-range diagonal before reading its data",
             true, [&] {
        matrix created(3, distinct_data);
        matrix& returned = created.diagonalna_k(-3, nullptr);
        require(&returned == &created, "diagonalna_k should return this matrix");
        require_matrix(created, empty_matrix, 3,
                       "diagonalna_k did not clear the matrix for an invalid offset");
    }, failures);

    int edge_values[] = {10, 20, 30};
    const int first_column[] = {10, 2, 3, 20, 5, 6, 30, 8, 9};
    const int last_column[] = {1, 2, 10, 4, 5, 20, 7, 8, 30};
    const int first_row[] = {10, 20, 30, 4, 5, 6, 7, 8, 9};
    const int last_row[] = {1, 2, 3, 4, 5, 6, 10, 20, 30};

    run_test("kolumna writes values into the first column only", true, [&] {
        matrix created(3, distinct_data);
        created.kolumna(0, edge_values);
        require_matrix(created, first_column, 3,
                       "kolumna(0) produced an incorrect matrix");
    }, failures);

    run_test("kolumna writes values into the last column only", true, [&] {
        matrix created(3, distinct_data);
        created.kolumna(2, edge_values);
        require_matrix(created, last_column, 3,
                       "kolumna(2) produced an incorrect matrix");
    }, failures);

    run_test("wiersz writes values into the first row only", true, [&] {
        matrix created(3, distinct_data);
        created.wiersz(0, edge_values);
        require_matrix(created, first_row, 3,
                       "wiersz(0) produced an incorrect matrix");
    }, failures);

    run_test("wiersz writes values into the last row only", true, [&] {
        matrix created(3, distinct_data);
        created.wiersz(2, edge_values);
        require_matrix(created, last_row, 3,
                       "wiersz(2) produced an incorrect matrix");
    }, failures);

    run_test("matrix addition returns the element-wise sum without modifying inputs",
             true, [&] {
        int left_data[] = {1, 2, 3, 4};
        int right_data[] = {5, 6, 7, 8};
        const int expected[] = {6, 8, 10, 12};
        matrix left(2, left_data);
        matrix right(2, right_data);
        matrix result = left + right;
        require_matrix(result, expected, 2, "matrix addition returned incorrect values");
        require(left.pokaz(0, 0) == 1 && right.pokaz(1, 1) == 8,
                "matrix addition modified an input");
        result.wstaw(0, 0, 99);
        require(left.pokaz(0, 0) == 1, "matrix addition result aliases its input");
    }, failures);

    run_test("matrix multiplication returns the classical product", true, [&] {
        int left_data[] = {1, 2, 3, 4};
        int right_data[] = {5, 6, 7, 8};
        const int expected[] = {19, 22, 43, 50};
        matrix left(2, left_data);
        matrix right(2, right_data);
        matrix result = left * right;
        require_matrix(result, expected, 2, "matrix multiplication returned incorrect values");
        require(left.pokaz(0, 1) == 2 && right.pokaz(1, 0) == 7,
                "matrix multiplication modified an input");
    }, failures);

    run_test("matrix addition supports a 3x3 matrix", true, [&] {
        int values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        const int expected[] = {2, 4, 6, 8, 10, 12, 14, 16, 18};
        matrix value(3, values);
        matrix result = value + value;
        require_matrix(result, expected, 3, "3x3 matrix addition returned incorrect values");
    }, failures);

    run_test("matrix subtraction returns the element-wise difference", true, [&] {
        int left_data[] = {8, 7, 6, 5};
        int right_data[] = {1, 2, 3, 4};
        const int expected[] = {7, 5, 3, 1};
        matrix left(2, left_data);
        matrix right(2, right_data);
        matrix result = left - right;
        require_matrix(result, expected, 2,
                       "matrix subtraction returned incorrect values");
        require(left.pokaz(0, 0) == 8 && right.pokaz(1, 1) == 4,
                "matrix subtraction modified an input");
    }, failures);

    run_test("matrix addition rejects different sizes", false, [&] {
        matrix left(2, larger_data);
        matrix right(3, distinct_data);
        (void)(left + right);
    }, failures);

    run_test("matrix subtraction rejects different sizes", false, [&] {
        matrix left(2, larger_data);
        matrix right(3, distinct_data);
        (void)(left - right);
    }, failures);

    run_test("matrix multiplication rejects different sizes", false, [&] {
        matrix left(2, larger_data);
        matrix right(3, distinct_data);
        (void)(left * right);
    }, failures);

    run_test("matrix plus integer adds to every element", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {11, 12, 13, 14};
        matrix value(2, values);
        matrix result = value + 10;
        require_matrix(result, expected, 2, "matrix + int returned incorrect values");
        require(value.pokaz(0, 0) == 1, "matrix + int modified its input");
    }, failures);

    run_test("matrix times integer multiplies every element", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {3, 6, 9, 12};
        matrix value(2, values);
        matrix result = value * 3;
        require_matrix(result, expected, 2, "matrix * int returned incorrect values");
        require(value.pokaz(1, 1) == 4, "matrix * int modified its input");
    }, failures);

    run_test("matrix minus integer subtracts from every element", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {-1, 0, 1, 2};
        matrix value(2, values);
        matrix result = value - 2;
        require_matrix(result, expected, 2, "matrix - int returned incorrect values");
        require(value.pokaz(0, 0) == 1, "matrix - int modified its input");
    }, failures);

    run_test("integer plus matrix adds to every element", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {11, 12, 13, 14};
        matrix value(2, values);
        matrix result = 10 + value;
        require_matrix(result, expected, 2, "int + matrix returned incorrect values");
    }, failures);

    run_test("integer times matrix multiplies every element", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {3, 6, 9, 12};
        matrix value(2, values);
        matrix result = 3 * value;
        require_matrix(result, expected, 2, "int * matrix returned incorrect values");
    }, failures);

    run_test("integer minus matrix preserves operand order", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {9, 8, 7, 6};
        matrix value(2, values);
        matrix result = 10 - value;
        require_matrix(result, expected, 2, "int - matrix returned incorrect values");
    }, failures);

    run_test("matrix call adds the truncated positive double in place", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {3, 4, 5, 6};
        matrix value(2, values);
        matrix& returned = value(2.9);
        require(&returned == &value, "matrix call should return this matrix");
        require_matrix(value, expected, 2, "matrix call returned incorrect values");
    }, failures);

    run_test("matrix call truncates negative doubles toward zero", true, [&] {
        int values[] = {1, 2, 3, 4};
        const int expected[] = {0, 1, 2, 3};
        matrix value(2, values);
        value(-1.9);
        require_matrix(value, expected, 2, "matrix call truncated a negative value incorrectly");
    }, failures);

    run_test("matrix call rejects non-finite increments without changing the matrix",
             false, [&] {
        int values[] = {1, 2, 3, 4};
        matrix value(2, values);
        value(std::numeric_limits<double>::infinity());
        require(value.pokaz(0, 0) == 1, "failed matrix call modified the matrix");
    }, failures);

    run_test("matrix output aligns columns and separates rows", true, [&] {
        int values[] = {1, -22, 300, 4};
        matrix value(2, values);
        std::ostringstream output;
        output << value;
        require(output.str() == "  1 -22\n300   4",
                "matrix output was not aligned as expected");
    }, failures);

    run_test("alokuj returns this and allocates a default matrix", true, [&] {
        matrix value;
        matrix& returned = value.alokuj(30);
        require(&returned == &value, "alokuj should return this matrix");
        value.wstaw(29, 29, 42);
        require(value.pokaz(29, 29) == 42, "alokuj did not create a 30x30 matrix");
    }, failures);

    run_test("a 30x30 matrix supports core operations", true, [&] {
        std::vector<int> data(static_cast<std::size_t>(30) * 30);
        for (std::size_t i = 0; i < data.size(); ++i) {
            data[i] = static_cast<int>(i % 10);
        }
        matrix value(30, data.data());
        value.wstaw(29, 29, 7);
        matrix copy(value);
        require(copy.pokaz(29, 29) == 7, "30x30 copy lost data");
        matrix sum = value + value;
        require(sum.pokaz(29, 29) == 14, "30x30 matrix addition failed");
        require(value.pokaz(29, 29) == 7, "30x30 matrix addition modified input");
    }, failures);

    run_test("postfix increment modifies every element in place", true, [&] {
        int values[] = {1, 2, 3, 4};
        matrix value(2, values);
        matrix returned = value++;
        const int previous[] = {1, 2, 3, 4};
        require_matrix(returned, previous, 2, "postfix increment should return the previous matrix");
        const int expected[] = {2, 3, 4, 5};
        require_matrix(value, expected, 2, "postfix increment produced incorrect values");
    }, failures);

    run_test("postfix decrement modifies every element in place", true, [&] {
        int values[] = {1, 2, 3, 4};
        matrix value(2, values);
        matrix returned = value--;
        const int previous[] = {1, 2, 3, 4};
        require_matrix(returned, previous, 2, "postfix decrement should return the previous matrix");
        const int expected[] = {0, 1, 2, 3};
        require_matrix(value, expected, 2, "postfix decrement produced incorrect values");
    }, failures);

    run_test("compound scalar operators modify every element", true, [&] {
        int values[] = {2, 4, 6, 8};
        matrix value(2, values);
        value += 3;
        value -= 1;
        value *= 2;
        const int expected[] = {8, 12, 16, 20};
        require_matrix(value, expected, 2, "compound scalar operators produced incorrect values");
    }, failures);

    run_test("compound scalar operators detect overflow", false, [&] {
        int values[] = {std::numeric_limits<int>::max()};
        matrix value(1, values);
        value += 1;
    }, failures);

    run_test("equality comparison compares size and elements", true, [&] {
        int left_data[] = {1, 2, 3, 4};
        int equal_data[] = {1, 2, 3, 4};
        int different_data[] = {1, 2, 3, 5};
        matrix left(2, left_data);
        matrix equal(2, equal_data);
        matrix different(2, different_data);
        require(left == equal, "equal matrices should compare equal");
        require(!(left == different), "different matrices should not compare equal");
    }, failures);

    run_test("greater comparison requires every element to be greater", true, [&] {
        int left_data[] = {5, 6, 7, 8};
        int right_data[] = {1, 2, 3, 4};
        int mixed_data[] = {9, 2, 3, 4};
        matrix left(2, left_data);
        matrix right(2, right_data);
        matrix mixed(2, mixed_data);
        require(left > right, "all-greater matrices should compare greater");
        require(!(left > mixed), "one missing strict comparison should make result false");
    }, failures);

    run_test("less comparison requires every element to be less", true, [&] {
        int left_data[] = {1, 2, 3, 4};
        int right_data[] = {5, 6, 7, 8};
        int mixed_data[] = {0, 6, 7, 8};
        matrix left(2, left_data);
        matrix right(2, right_data);
        matrix mixed(2, mixed_data);
        require(left < right, "all-less matrices should compare less");
        require(!(left < mixed), "one missing strict comparison should make result false");
    }, failures);

    run_test("comparisons return false for matrices of different sizes", true, [&] {
        int left_data[] = {1};
        int right_data[] = {1, 2, 3, 4};
        matrix left(1, left_data);
        matrix right(2, right_data);
        require(!(left == right), "different sizes should not compare equal");
        require(!(left > right), "different sizes should not compare greater");
        require(!(left < right), "different sizes should not compare less");
    }, failures);

    run_test("matrix addition detects integer overflow", false, [&] {
        int values[] = {std::numeric_limits<int>::max()};
        matrix value(1, values);
        (void)(value + 1);
    }, failures);

    run_test("matrix subtraction detects integer overflow", false, [&] {
        int left_values[] = {std::numeric_limits<int>::min()};
        int right_values[] = {1};
        matrix left(1, left_values);
        matrix right(1, right_values);
        (void)(left - right);
    }, failures);

    run_test("matrix multiplication detects integer overflow", false, [&] {
        int values[] = {std::numeric_limits<int>::max()};
        matrix value(1, values);
        (void)(value * 2);
    }, failures);

    run_test("matrix product detects integer overflow", false, [&] {
        int values[] = {std::numeric_limits<int>::max()};
        matrix value(1, values);
        (void)(value * value);
    }, failures);

    run_test("post-increment returns the old matrix and increments the object", true, [&] {
        int values[] = {-1, 0, 4, 9};
        const int old_expected[] = {-1, 0, 4, 9};
        const int new_expected[] = {0, 1, 5, 10};
        matrix value(2, values);
        matrix previous = value++;
        require_matrix(previous, old_expected, 2,
                       "post-increment did not return the previous value");
        require_matrix(value, new_expected, 2,
                       "post-increment did not update the object");
    }, failures);

    run_test("post-decrement returns the old matrix and decrements the object", true, [&] {
        int values[] = {-1, 0, 4, 9};
        const int old_expected[] = {-1, 0, 4, 9};
        const int new_expected[] = {-2, -1, 3, 8};
        matrix value(2, values);
        matrix previous = value--;
        require_matrix(previous, old_expected, 2,
                       "post-decrement did not return the previous value");
        require_matrix(value, new_expected, 2,
                       "post-decrement did not update the object");
    }, failures);

    run_test("operator+= handles positive, negative, and zero arguments", true, [&] {
        int values[] = {1, 2, -3, 4};
        const int expected[] = {1, 2, -3, 4};
        matrix value(2, values);
        matrix& returned = (value += 2);
        require(&returned == &value, "operator+= should return this matrix");
        const int after_positive[] = {3, 4, -1, 6};
        require_matrix(value, after_positive, 2, "operator+= failed for a positive value");
        value += -2;
        require_matrix(value, expected, 2, "operator+= failed for a negative value");
        value += 0;
        require_matrix(value, expected, 2, "operator+= changed values for zero");
    }, failures);

    run_test("operator-= handles positive, negative, and zero arguments", true, [&] {
        int values[] = {1, 2, -3, 4};
        const int expected[] = {1, 2, -3, 4};
        matrix value(2, values);
        matrix& returned = (value -= 2);
        require(&returned == &value, "operator-= should return this matrix");
        const int after_positive[] = {-1, 0, -5, 2};
        require_matrix(value, after_positive, 2, "operator-= failed for a positive value");
        value -= -2;
        require_matrix(value, expected, 2, "operator-= failed for a negative value");
        value -= 0;
        require_matrix(value, expected, 2, "operator-= changed values for zero");
    }, failures);

    run_test("operator*= handles positive, negative, and zero arguments", true, [&] {
        int values[] = {1, -2, 3, 4};
        const int after_positive[] = {2, -4, 6, 8};
        const int after_negative[] = {-2, 4, -6, -8};
        const int after_zero[] = {0, 0, 0, 0};
        matrix value(2, values);
        matrix& returned = (value *= 2);
        require(&returned == &value, "operator*= should return this matrix");
        require_matrix(value, after_positive, 2, "operator*= failed for a positive value");
        value *= -1;
        require_matrix(value, after_negative, 2, "operator*= failed for a negative value");
        value *= 0;
        require_matrix(value, after_zero, 2, "operator*= failed for zero");
    }, failures);

    run_test("comparison operators handle equal and single-element-different matrices",
             true, [&] {
        int equal_left_data[] = {1, 2, 3, 4};
        int equal_right_data[] = {1, 2, 3, 4};
        int different_data[] = {1, 2, 3, 5};
        const matrix equal_left(2, equal_left_data);
        const matrix equal_right(2, equal_right_data);
        const matrix different(2, different_data);
        require(equal_left == equal_right, "equal matrices compared as unequal");
        require(!(equal_left == different),
                "matrices differing in one element compared as equal");
        require(!(equal_left > different) && !(equal_left < different),
                "strict comparison passed when an element was equal");
    }, failures);

    run_test("comparison operators require every corresponding element to match",
             true, [&] {
        int smaller_data[] = {1, 2, 3, 4};
        int larger_data[] = {5, 6, 7, 8};
        int mixed_data[] = {0, 3, 2, 6};
        const matrix smaller(2, smaller_data);
        const matrix larger(2, larger_data);
        const matrix mixed(2, mixed_data);
        require(larger > smaller, "operator> failed when every element was greater");
        require(smaller < larger, "operator< failed when every element was smaller");
        require(!(mixed > smaller) && !(mixed < smaller),
                "comparison passed for a mixed element-wise relationship");
    }, failures);

    run_test("comparison operators return false for different matrix sizes", true, [&] {
        int two_by_two_data[] = {1, 2, 3, 4};
        int three_by_three_data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        const matrix two_by_two(2, two_by_two_data);
        const matrix three_by_three(3, three_by_three_data);
        require(!(two_by_two == three_by_three),
                "operator== passed for different sizes");
        require(!(two_by_two > three_by_three),
                "operator> passed for different sizes");
        require(!(two_by_two < three_by_three),
                "operator< passed for different sizes");
    }, failures);

    run_test("compound operators do not partially modify a matrix on overflow",
             true, [&] {
        int addition_data[] = {1, std::numeric_limits<int>::max(), 3, 4};
        const int addition_expected[] = {1, std::numeric_limits<int>::max(), 3, 4};
        matrix addition(2, addition_data);
        bool addition_overflow = false;
        try {
            addition += 1;
        } catch (const std::overflow_error&) {
            addition_overflow = true;
        }
        require(addition_overflow, "operator+= did not detect overflow");
        require_matrix(addition, addition_expected, 2,
                       "operator+= partially modified the matrix on overflow");

        int subtraction_data[] = {0, std::numeric_limits<int>::min(), 3, 4};
        const int subtraction_expected[] = {
            0, std::numeric_limits<int>::min(), 3, 4
        };
        matrix subtraction(2, subtraction_data);
        bool subtraction_overflow = false;
        try {
            subtraction -= 1;
        } catch (const std::overflow_error&) {
            subtraction_overflow = true;
        }
        require(subtraction_overflow, "operator-= did not detect overflow");
        require_matrix(subtraction, subtraction_expected, 2,
                       "operator-= partially modified the matrix on overflow");

        int multiplication_data[] = {1, std::numeric_limits<int>::max(), 3, 4};
        const int multiplication_expected[] = {
            1, std::numeric_limits<int>::max(), 3, 4
        };
        matrix multiplication(2, multiplication_data);
        bool multiplication_overflow = false;
        try {
            multiplication *= 2;
        } catch (const std::overflow_error&) {
            multiplication_overflow = true;
        }
        require(multiplication_overflow, "operator*= did not detect overflow");
        require_matrix(multiplication, multiplication_expected, 2,
                       "operator*= partially modified the matrix on overflow");
    }, failures);

    run_test("matrix operators handle a 30x30 matrix", true, [&] {
        int values[30 * 30];
        int expected_values[30 * 30];
        for (int i = 0; i < 30 * 30; ++i) {
            values[i] = i - 450;
            expected_values[i] = (values[i] + 5) * 2;
        }
        const matrix original(30, values);
        const matrix expected(30, expected_values);
        matrix actual(30, values);
        actual += 5;
        require(actual > original, "operator> failed for a 30x30 matrix");
        actual *= 2;
        require(actual == expected, "compound operators gave incorrect 30x30 values");
    }, failures);

    // Tests for przekatna, pod_przekatna, nad_przekatna, and szachownica.
    int diagonal_1_values[] = {7};
    int diagonal_2_values[] = {7, 8};
    int diagonal_4_values[] = {7, 8, 9, 10};
    int diagonal_5_values[] = {7, 8, 9, 10, 11};
    const int diagonal_1_expected[] = {7};
    const int diagonal_2_expected[] = {7, 0, 0, 8};
    const int diagonal_4_expected[] = {
        7, 0, 0, 0,
        0, 8, 0, 0,
        0, 0, 9, 0,
        0, 0, 0, 10
    };
    const int diagonal_5_expected[] = {
        7, 0, 0, 0, 0,
        0, 8, 0, 0, 0,
        0, 0, 9, 0, 0,
        0, 0, 0, 10, 0,
        0, 0, 0, 0, 11
    };

    run_test("przekatna creates the expected 1x1 matrix", true, [&] {
        matrix created(1);
        created.przekatna(diagonal_1_values);
        require_matrix(created, diagonal_1_expected, 1,
                       "przekatna produced an incorrect 1x1 matrix");
    }, failures);

    run_test("przekatna creates the expected 2x2 matrix", true, [&] {
        matrix created(2);
        created.przekatna(diagonal_2_values);
        require_matrix(created, diagonal_2_expected, 2,
                       "przekatna produced an incorrect 2x2 matrix");
    }, failures);

    run_test("przekatna creates the expected 4x4 matrix", true, [&] {
        matrix created(4);
        created.przekatna(diagonal_4_values);
        require_matrix(created, diagonal_4_expected, 4,
                       "przekatna produced an incorrect 4x4 matrix");
    }, failures);

    run_test("przekatna creates the expected 5x5 matrix", true, [&] {
        matrix created(5);
        created.przekatna(diagonal_5_values);
        require_matrix(created, diagonal_5_expected, 5,
                       "przekatna produced an incorrect 5x5 matrix");
    }, failures);

    int lower_2_values[] = {1};
    int lower_4_values[] = {1, 2, 3, 4, 5, 6};
    int lower_5_values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    const int lower_1_expected[] = {0};
    const int lower_2_expected[] = {0, 0, 1, 0};
    const int lower_4_expected[] = {
        0, 0, 0, 0,
        1, 0, 0, 0,
        2, 3, 0, 0,
        4, 5, 6, 0
    };
    const int lower_5_expected[] = {
        0, 0, 0, 0, 0,
        1, 0, 0, 0, 0,
        2, 3, 0, 0, 0,
        4, 5, 6, 0, 0,
        7, 8, 9, 10, 0
    };

    run_test("pod_przekatna creates the expected 1x1 matrix", true, [&] {
        matrix created(1);
        created.pod_przekatna(nullptr);
        require_matrix(created, lower_1_expected, 1,
                       "pod_przekatna produced an incorrect 1x1 matrix");
    }, failures);

    run_test("pod_przekatna creates the expected 2x2 matrix", true, [&] {
        matrix created(2);
        created.pod_przekatna(lower_2_values);
        require_matrix(created, lower_2_expected, 2,
                       "pod_przekatna produced an incorrect 2x2 matrix");
    }, failures);

    run_test("pod_przekatna creates the expected 4x4 matrix", true, [&] {
        matrix created(4);
        created.pod_przekatna(lower_4_values);
        require_matrix(created, lower_4_expected, 4,
                       "pod_przekatna produced an incorrect 4x4 matrix");
    }, failures);

    run_test("pod_przekatna creates the expected 5x5 matrix", true, [&] {
        matrix created(5);
        created.pod_przekatna(lower_5_values);
        require_matrix(created, lower_5_expected, 5,
                       "pod_przekatna produced an incorrect 5x5 matrix");
    }, failures);

    int upper_2_values[] = {1};
    int upper_4_values[] = {1, 2, 3, 4, 5, 6};
    int upper_5_values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    const int upper_1_expected[] = {0};
    const int upper_2_expected[] = {0, 1, 0, 0};
    const int upper_4_expected[] = {
        0, 1, 2, 3,
        0, 0, 4, 5,
        0, 0, 0, 6,
        0, 0, 0, 0
    };
    const int upper_5_expected[] = {
        0, 1, 2, 3, 4,
        0, 0, 5, 6, 7,
        0, 0, 0, 8, 9,
        0, 0, 0, 0, 10,
        0, 0, 0, 0, 0
    };

    run_test("nad_przekatna creates the expected 1x1 matrix", true, [&] {
        matrix created(1);
        created.nad_przekatna(nullptr);
        require_matrix(created, upper_1_expected, 1,
                       "nad_przekatna produced an incorrect 1x1 matrix");
    }, failures);

    run_test("nad_przekatna creates the expected 2x2 matrix", true, [&] {
        matrix created(2);
        created.nad_przekatna(upper_2_values);
        require_matrix(created, upper_2_expected, 2,
                       "nad_przekatna produced an incorrect 2x2 matrix");
    }, failures);

    run_test("nad_przekatna creates the expected 4x4 matrix", true, [&] {
        matrix created(4);
        created.nad_przekatna(upper_4_values);
        require_matrix(created, upper_4_expected, 4,
                       "nad_przekatna produced an incorrect 4x4 matrix");
    }, failures);

    run_test("nad_przekatna creates the expected 5x5 matrix", true, [&] {
        matrix created(5);
        created.nad_przekatna(upper_5_values);
        require_matrix(created, upper_5_expected, 5,
                       "nad_przekatna produced an incorrect 5x5 matrix");
    }, failures);

    const int checkerboard_1_expected[] = {0};
    const int checkerboard_2_expected[] = {
        0, 1,
        1, 0
    };
    const int checkerboard_4_expected[] = {
        0, 1, 0, 1,
        1, 0, 1, 0,
        0, 1, 0, 1,
        1, 0, 1, 0
    };
    const int checkerboard_5_expected[] = {
        0, 1, 0, 1, 0,
        1, 0, 1, 0, 1,
        0, 1, 0, 1, 0,
        1, 0, 1, 0, 1,
        0, 1, 0, 1, 0
    };

    run_test("szachownica creates the expected 1x1 matrix", true, [&] {
        matrix created(1);
        created.szachownica();
        require_matrix(created, checkerboard_1_expected, 1,
                       "szachownica produced an incorrect 1x1 matrix");
    }, failures);

    run_test("szachownica creates the expected 2x2 matrix", true, [&] {
        matrix created(2);
        created.szachownica();
        require_matrix(created, checkerboard_2_expected, 2,
                       "szachownica produced an incorrect 2x2 matrix");
    }, failures);

    run_test("szachownica creates the expected 4x4 matrix", true, [&] {
        matrix created(4);
        created.szachownica();
        require_matrix(created, checkerboard_4_expected, 4,
                       "szachownica produced an incorrect 4x4 matrix");
    }, failures);

    run_test("szachownica creates the expected 5x5 matrix", true, [&] {
        matrix created(5);
        created.szachownica();
        require_matrix(created, checkerboard_5_expected, 5,
                       "szachownica produced an incorrect 5x5 matrix");
    }, failures);

    if (failures != 0) {
        std::cout << failures << " test(s) failed.\n";
        return 1;
    }

    std::cout << "All tests passed.\n";
    return 0;
}
