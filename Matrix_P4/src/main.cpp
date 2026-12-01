/**
 * @file main.cpp
 * @brief Practical demonstration of the matrix class.
 */

#include "matrix.h"

#include <iostream>
#include <stdexcept>

namespace {

/**
 * @brief Prints a short label and the contents of a matrix.
 * @param label Description of the matrix being displayed.
 * @param value Matrix to print.
 */
void show_matrix(const char* label, const matrix& value)
{
    std::cout << label << '\n' << value << "\n\n";
}

} // namespace

/**
 * @brief Demonstrates matrix construction, methods, operators, and error handling.
 * @return Zero after completing the demonstration.
 */
int main()
{
    std::cout << "Matrix library - practical usage example\n"
              << "========================================\n\n";

    std::cout << "Constructors and element access\n"
              << "-------------------------------\n";
    matrix empty;
    show_matrix("Default-constructed empty matrix:", empty);

    matrix zeroes(2);
    show_matrix("A 2x2 matrix created with the size constructor:", zeroes);

    int source_values[] = {1, 2, 3, 4};
    matrix original(2, source_values);
    show_matrix("A matrix created from row-major input data:", original);

    matrix copied(original);
    show_matrix("A deep copy made with the copy constructor:", copied);

    matrix assigned;
    assigned = original;
    show_matrix("A deep copy made with copy assignment:", assigned);

    {
        matrix scoped(1);
        scoped.wstaw(0, 0, 42);
        show_matrix("A matrix whose lifetime is limited to this block:", scoped);
    }
    std::cout << "Leaving the block destroys the matrix and releases its storage.\n\n";

    std::cout << "The value at row 0, column 1 is "
              << original.pokaz(0, 1) << ".\n\n";
    original.wstaw(0, 1, 20);
    show_matrix("After wstaw(0, 1, 20):", original);

    std::cout << "Allocation and data layout\n"
              << "--------------------------\n";
    matrix allocated;
    allocated.alokuj(2);
    int first_row[] = {5, 6};
    int second_column[] = {7, 8};
    allocated.wiersz(0, first_row);
    allocated.kolumna(1, second_column);
    show_matrix("After alokuj(2), wiersz(0, ...) and kolumna(1, ...):", allocated);

    std::cout << "Matrix-building methods\n"
              << "-----------------------\n";
    int diagonal_values[] = {10, 20};
    matrix built(2, source_values);
    built.diagonalna(diagonal_values);
    show_matrix("diagonalna(values) places supplied values on the main diagonal:", built);

    int shifted_values[] = {30};
    built.diagonalna_k(1, shifted_values);
    show_matrix("diagonalna_k(1, values) selects the upper diagonal:", built);

    built.przekatna(diagonal_values);
    show_matrix("przekatna(values) is the data-taking diagonal helper:", built);
    built.pod_przekatna(source_values);
    show_matrix("pod_przekatna(values) fills below the diagonal:", built);
    built.nad_przekatna(source_values);
    show_matrix("nad_przekatna(values) fills above the diagonal:", built);

    built.przekatna();
    show_matrix("przekatna() creates the identity pattern:", built);
    built.pod_przekatna();
    show_matrix("pod_przekatna() creates a lower-triangle pattern:", built);
    built.nad_przekatna();
    show_matrix("nad_przekatna() creates an upper-triangle pattern:", built);
    built.szachownica();
    show_matrix("szachownica() creates a checkerboard pattern:", built);

    std::cout << "Random values (the particular digits vary per run)\n";
    matrix random_values(3);
    random_values.losuj();
    show_matrix("losuj() fills every element:", random_values);
    random_values.losuj(3);
    show_matrix("losuj(3) replaces three randomly selected elements:", random_values);

    std::cout << "Working with a larger matrix\n"
              << "----------------------------\n";
    matrix large_matrix(30);
    large_matrix.losuj();
    const int top_right_before = large_matrix.pokaz(0, 29);
    const int bottom_left_before = large_matrix.pokaz(29, 0);
    large_matrix.dowroc();
    std::cout << "Transposed a randomly populated 30x30 matrix. Before: "
              << "top-right=" << top_right_before << ", bottom-left="
              << bottom_left_before << ". After: top-right="
              << large_matrix.pokaz(0, 29) << ", bottom-left="
              << large_matrix.pokaz(29, 0) << ".\n\n";

    matrix transposed(original);
    transposed.dowroc();
    show_matrix("dowroc() transposes the edited matrix:", transposed);

    std::cout << "Arithmetic operators\n"
              << "--------------------\n";
    int left_values[] = {1, 2, 3, 4};
    int right_values[] = {5, 6, 7, 8};
    matrix left(2, left_values);
    matrix right(2, right_values);
    show_matrix("Left operand:", left);
    show_matrix("Right operand:", right);
    show_matrix("left + right (element-wise addition):", left + right);
    show_matrix("left - right (element-wise subtraction):", left - right);
    show_matrix("left * right (matrix multiplication):", left * right);
    show_matrix("left + 10 (matrix plus scalar):", left + 10);
    show_matrix("left * 3 (matrix times scalar):", left * 3);
    show_matrix("left - 2 (matrix minus scalar):", left - 2);
    show_matrix("10 + left (scalar plus matrix):", 10 + left);
    show_matrix("3 * left (scalar times matrix):", 3 * left);
    show_matrix("10 - left (scalar minus matrix):", 10 - left);

    std::cout << "In-place, increment, and call operators\n"
              << "---------------------------------------\n";
    matrix adjusted(left);
    adjusted += 2;
    show_matrix("After adjusted += 2:", adjusted);
    adjusted -= 1;
    show_matrix("After adjusted -= 1:", adjusted);
    adjusted *= 2;
    show_matrix("After adjusted *= 2:", adjusted);
    adjusted(1.9);
    show_matrix("After adjusted(1.9), which adds the truncated value 1:", adjusted);

    matrix prefix_increment(left);
    show_matrix("Result of prefix ++prefix_increment:", ++prefix_increment);
    matrix postfix_increment(left);
    matrix before_increment = postfix_increment++;
    show_matrix("Value returned by postfix_increment++:", before_increment);
    show_matrix("Object after postfix increment:", postfix_increment);

    matrix prefix_decrement(left);
    show_matrix("Result of prefix --prefix_decrement:", --prefix_decrement);
    matrix postfix_decrement(left);
    matrix before_decrement = postfix_decrement--;
    show_matrix("Value returned by postfix_decrement--:", before_decrement);
    show_matrix("Object after postfix decrement:", postfix_decrement);

    std::cout << "Comparisons\n"
              << "-----------\n";
    matrix equal_to_left(left);
    int greater_values[] = {2, 3, 4, 5};
    int lesser_values[] = {0, 1, 2, 3};
    matrix greater_than_left(2, greater_values);
    matrix less_than_left(2, lesser_values);
    std::cout << "left == equal_to_left: " << std::boolalpha
              << (left == equal_to_left) << '\n'
              << "greater_than_left > left: " << (greater_than_left > left) << '\n'
              << "less_than_left < left: " << (less_than_left < left) << "\n\n";

    std::cout << "Exception handling\n"
              << "------------------\n";
    try {
        (void)left.pokaz(5, 0);
    } catch (const std::out_of_range& error) {
        std::cout << "Caught an invalid element access: " << error.what() << '\n';
    }

    try {
        matrix different_size(3);
        (void)(left + different_size);
    } catch (const std::invalid_argument& error) {
        std::cout << "Caught an incompatible matrix operation: "
                  << error.what() << '\n';
    }

    try {
        (void)left.losuj(100);
    } catch (const std::invalid_argument& error) {
        std::cout << "Caught an invalid randomization request: "
                  << error.what() << '\n';
    }

    std::cout << "\nThe stream operator << above formats each matrix for display.\n";
    return 0;
}
