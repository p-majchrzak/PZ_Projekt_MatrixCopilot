#include "matrix.h"

#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

void require(bool condition, const char* message)
{
    if (!condition) {
        throw std::runtime_error(message);
    }
}

int read_element(matrix& value, int row, int column)
{
    std::ostringstream output;
    std::streambuf* previous = std::cout.rdbuf(output.rdbuf());
    try {
        value.pokaz(row, column);
    } catch (...) {
        std::cout.rdbuf(previous);
        throw;
    }
    std::cout.rdbuf(previous);

    int element = 0;
    output >> element;
    require(static_cast<bool>(output), "pokaz did not print a matrix element");
    return element;
}

void require_matrix(matrix& actual, const int* expected, int size, const char* message)
{
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            require(read_element(actual, row, column) == expected[row * size + column],
                    message);
        }
    }
}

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

    run_test("diagonalna_k rejects offsets outside the matrix", false, [&] {
        matrix created(3);
        int values[] = {1};
        created.diagonalna_k(3, values);
    }, failures);

    run_test("diagonalna_k rejects offsets below the matrix", false, [&] {
        matrix created(3);
        int values[] = {1};
        created.diagonalna_k(-3, values);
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

    run_test("diagonalna_k ignores a positive shift beyond the matrix range",
             true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna_k(3, diagonal_values);
        require_matrix(created, empty_matrix, 3,
                       "diagonalna_k(3) should leave the matrix zeroed");
    }, failures);

    run_test("diagonalna_k ignores a negative shift beyond the matrix range",
             true, [&] {
        matrix created(3, distinct_data);
        created.diagonalna_k(-3, diagonal_values);
        require_matrix(created, empty_matrix, 3,
                       "diagonalna_k(-3) should leave the matrix zeroed");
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
