#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>

/**
 * @brief Square integer matrix with dynamically allocated storage.
 *
 * The matrix owns a row-major n-by-n array through std::unique_ptr.
 * Methods that modify the matrix return a reference to *this.
 */
class matrix {
public:
    /** @brief Constructs an empty 0-by-0 matrix without allocating storage. */
    matrix();

    /**
     * @brief Constructs an n-by-n matrix.
     * @param n Matrix size.
     * @throws std::invalid_argument If n is negative.
     * @throws std::length_error If the requested allocation is too large.
     */
    explicit matrix(int n);

    /**
     * @brief Constructs an n-by-n matrix and copies row-major data.
     * @param n Matrix size.
     * @param t Pointer to at least n*n integer elements.
     * @throws std::invalid_argument If n is positive and t is null.
     */
    matrix(int n, int* t);

    /**
     * @brief Constructs an independent copy of another matrix.
     * @param m Matrix to copy.
     * @throws std::length_error If allocation of the copy is too large.
     */
    matrix(const matrix& m);

    /**
     * @brief Replaces this matrix with an independent copy of another matrix.
     * @param m Matrix to copy.
     * @return Reference to this matrix.
     */
    matrix& operator=(const matrix& m);

    /** @brief Releases owned matrix storage. */
    ~matrix();

    /**
     * @brief Allocates or enlarges storage to an n-by-n matrix.
     * @param n Requested matrix size.
     * @return Reference to this matrix.
     * @throws std::invalid_argument If n is not positive.
     */
    matrix& alokuj(int n);

    /**
     * @brief Sets one matrix element.
     * @param x Zero-based row index.
     * @param y Zero-based column index.
     * @param wartosc Value to store.
     * @return Reference to this matrix.
     * @throws std::out_of_range If x or y is outside the matrix.
     */
    matrix& wstaw(int x, int y, int wartosc);

    /**
     * @brief Returns one matrix element.
     * @param x Zero-based row index.
     * @param y Zero-based column index.
     * @return Element at (x, y).
     * @throws std::out_of_range If x or y is outside the matrix.
     */
    int pokaz(int x, int y) const;

    /** @brief Transposes the matrix in place. @return Reference to this matrix. */
    matrix& dowroc();

    /**
     * @brief Fills every element with a random digit from 0 to 9.
     * @return Reference to this matrix.
     */
    matrix& losuj();

    /**
     * @brief Replaces exactly x randomly selected elements with digits from 0 to 9.
     * @param x Number of elements to replace.
     * @return Reference to this matrix.
     * @throws std::invalid_argument If x is negative or greater than the element count.
     */
    matrix& losuj(int x);

    /**
     * @brief Writes values onto the main diagonal and zeros elsewhere.
     * @param t Pointer to at least n values.
     * @return Reference to this matrix.
     * @throws std::invalid_argument If t is null for a non-empty matrix.
     */
    matrix& diagonalna(int* t);

    /**
     * @brief Writes values onto the diagonal shifted by k and zeros elsewhere.
     * @param k Shift: 0 for the main diagonal, positive upward, negative downward.
     * @param t Pointer to values for the selected diagonal.
     * @return Reference to this matrix.
     * @throws std::invalid_argument If t is null for a selected diagonal.
     */
    matrix& diagonalna_k(int k, int* t);

    /**
     * @brief Creates a matrix with t values on the main diagonal.
     * @param t Pointer to at least n values.
     * @return Reference to this matrix.
     */
    matrix& przekatna(int* t);

    /**
     * @brief Writes t values below the main diagonal, row by row.
     * @param t Pointer to n*(n-1)/2 values, or null for a 1-by-1 matrix.
     * @return Reference to this matrix.
     * @throws std::invalid_argument If t is null for a non-empty triangle.
     */
    matrix& pod_przekatna(int* t);

    /**
     * @brief Writes t values above the main diagonal, row by row.
     * @param t Pointer to n*(n-1)/2 values, or null for a 1-by-1 matrix.
     * @return Reference to this matrix.
     * @throws std::invalid_argument If t is null for a non-empty triangle.
     */
    matrix& nad_przekatna(int* t);

    /**
     * @brief Copies n values into a column.
     * @param x Zero-based column index.
     * @param t Pointer to n values.
     * @return Reference to this matrix.
     * @throws std::out_of_range If x is outside the matrix.
     * @throws std::invalid_argument If t is null.
     */
    matrix& kolumna(int x, int* t);

    /**
     * @brief Copies n values into a row.
     * @param y Zero-based row index.
     * @param t Pointer to n values.
     * @return Reference to this matrix.
     * @throws std::out_of_range If y is outside the matrix.
     * @throws std::invalid_argument If t is null.
     */
    matrix& wiersz(int y, int* t);

    /** @brief Sets ones on the main diagonal and zeros elsewhere. @return Reference to this matrix. */
    matrix& przekatna();

    /** @brief Sets ones strictly below the main diagonal and zeros elsewhere. @return Reference to this matrix. */
    matrix& pod_przekatna();

    /** @brief Sets ones strictly above the main diagonal and zeros elsewhere. @return Reference to this matrix. */
    matrix& nad_przekatna();

    /** @brief Fills the matrix in checkerboard pattern starting with zero. @return Reference to this matrix. */
    matrix& szachownica();

    /**
     * @brief Adds two matrices element by element.
     * @param m Matrix to add.
     * @return Matrix sum.
     * @throws std::invalid_argument If matrix sizes differ.
     * @throws std::overflow_error If an element-wise result exceeds int limits.
     */
    matrix operator+(const matrix& m) const;

    /**
     * @brief Subtracts two matrices element by element.
     * @param m Matrix to subtract.
     * @return Matrix difference.
     * @throws std::invalid_argument If matrix sizes differ.
     * @throws std::overflow_error If an element-wise result exceeds int limits.
     */
    matrix operator-(const matrix& m) const;

    /**
     * @brief Performs classical matrix multiplication.
     * @param m Matrix to multiply.
     * @return Matrix product.
     * @throws std::invalid_argument If matrix sizes differ.
     * @throws std::overflow_error If an intermediate or final result exceeds int limits.
     */
    matrix operator*(const matrix& m) const;

    /** @brief Adds value to every element. @param value Added value. @return Result matrix. */
    matrix operator+(int value) const;

    /** @brief Multiplies every element by value. @param value Scalar multiplier. @return Result matrix. */
    matrix operator*(int value) const;

    /** @brief Subtracts value from every element. @param value Subtracted value. @return Result matrix. */
    matrix operator-(int value) const;
    /** @brief Increments every element by one and returns this matrix. @return Reference to this matrix. */
    matrix& operator++();

    /** @brief Post-increment increments every element by one. @param ignored Postfix marker. @return Matrix copy before increment. */
    matrix operator++(int ignored);

    /** @brief Decrements every element by one and returns this matrix. @return Reference to this matrix. */
    matrix& operator--();

    /** @brief Post-decrement decrements every element by one. @param ignored Postfix marker. @return Matrix copy before decrement. */
    matrix operator--(int ignored);

    /** @brief Adds value to every element in place. @param value Added value. @return Reference to this matrix. */
    matrix& operator+=(int value);

    /** @brief Subtracts value from every element in place. @param value Subtracted value. @return Reference to this matrix. */
    matrix& operator-=(int value);

    /** @brief Multiplies every element in place. @param value Scalar multiplier. @return Reference to this matrix. */
    matrix& operator*=(int value);

    /**
     * @brief Adds the truncated integral part of value to every element in place.
     * @param value Increment, including its fractional part.
     * @return Reference to this matrix.
     * @throws std::invalid_argument If value is not finite.
     * @throws std::overflow_error If value or a result is outside int limits.
     */
    matrix& operator()(double value);

    /** @brief Tests every element pair for equality. @param m Compared matrix. @return true if sizes and all elements match. */
    bool operator==(const matrix& m) const;

    /** @brief Tests whether every corresponding element is strictly greater. @param m Compared matrix. @return true if sizes match and all elements are greater. */
    bool operator>(const matrix& m) const;

    /** @brief Tests whether every corresponding element is strictly less. @param m Compared matrix. @return true if sizes match and all elements are less. */
    bool operator<(const matrix& m) const;

    /** @brief Adds an integer on the left. @param value Added scalar. @param m Matrix. @return Result matrix. */
    friend matrix operator+(int value, const matrix& m);
    /** @brief Multiplies an integer and matrix. @param value Scalar multiplier. @param m Matrix. @return Result matrix. */
    friend matrix operator*(int value, const matrix& m);
    /** @brief Subtracts a matrix from an integer. @param value Left scalar. @param m Matrix. @return Result matrix. */
    friend matrix operator-(int value, const matrix& m);
    /**
     * @brief Writes the matrix in aligned row-major text form.
     * @param output Output stream.
     * @param m Matrix to write.
     * @return Reference to output.
     */
    friend std::ostream& operator<<(std::ostream& output, const matrix& m);

private:
    int size_;
    std::unique_ptr<int[]> data_;

    std::size_t index(int x, int y) const;
};
