#include "matrix.h"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <limits>
#include <ostream>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

std::size_t element_count(int n)
{
    if (n < 0) {
        throw std::invalid_argument("Matrix size cannot be negative");
    }

    const auto size = static_cast<std::size_t>(n);
    if (size != 0 && size > std::numeric_limits<std::size_t>::max() / size) {
        throw std::length_error("Matrix size is too large");
    }

    const auto count = size * size;
    if (count > std::numeric_limits<std::size_t>::max() / sizeof(int)) {
        throw std::length_error("Matrix allocation is too large");
    }

    return count;
}

int checked_int(long long value)
{
    if (value < std::numeric_limits<int>::min()
        || value > std::numeric_limits<int>::max()) {
        throw std::overflow_error("Matrix arithmetic result is out of range");
    }

    return static_cast<int>(value);
}

int checked_sum(int lhs, int rhs)
{
    return checked_int(static_cast<long long>(lhs) + rhs);
}

int checked_product(int lhs, int rhs)
{
    return checked_int(static_cast<long long>(lhs) * rhs);
}

std::mt19937& random_engine()
{
    static thread_local std::mt19937 engine(std::random_device{}());
    return engine;
}

} // namespace

/** @brief Implements the default 0-by-0 matrix constructor. */
matrix::matrix()
    : size_(0), data_(nullptr)
{
}

/** @brief Constructs an n-by-n matrix and allocates row-major storage. */
matrix::matrix(int n)
    : size_(n), data_(std::make_unique<int[]>(element_count(n)))
{
}

/** @brief Constructs an n-by-n matrix and copies row-major input data. */
matrix::matrix(int n, int* t)
    : matrix(n)
{
    const std::size_t count = element_count(n);
    if (count != 0 && t == nullptr) {
        throw std::invalid_argument("Matrix data cannot be null");
    }

    if (count != 0) {
        for (std::size_t i = 0; i < count; ++i) {
            data_[i] = t[i];
        }
    }
}

/** @brief Constructs a deep copy of another matrix. */
matrix::matrix(const matrix& m)
    : size_(m.size_), data_(std::make_unique<int[]>(element_count(m.size_)))
{
    const std::size_t count = element_count(m.size_);
    if (count != 0) {
        for (std::size_t i = 0; i < count; ++i) {
            data_[i] = m.data_[i];
        }
    }
}

/** @brief Assigns an independent copy of another matrix. */
matrix& matrix::operator=(const matrix& m)
{
    if (this == &m) {
        return *this;
    }

    const std::size_t count = element_count(m.size_);
    std::unique_ptr<int[]> new_data;
    if (count != 0) {
        new_data = std::make_unique<int[]>(count);
        for (std::size_t i = 0; i < count; ++i) {
            new_data[i] = m.data_[i];
        }
    }

    data_.swap(new_data);
    size_ = m.size_;
    return *this;
}

/** @brief Releases matrix-owned storage. */
matrix::~matrix() = default;

/**
 * @brief Allocates storage for n*n elements or enlarges existing storage.
 * Existing storage is retained when n is equal to or smaller than the current size.
 */
matrix& matrix::alokuj(int n)
{
    if (n <= 0) {
        throw std::invalid_argument("Matrix size must be positive");
    }

    if (n <= size_) {
        return *this;
    }

    auto new_data = std::make_unique<int[]>(element_count(n));
    for (int row = 0; row < size_; ++row) {
        for (int column = 0; column < size_; ++column) {
            new_data[static_cast<std::size_t>(row) * n + column]
                = data_[static_cast<std::size_t>(row) * size_ + column];
        }
    }

    data_.swap(new_data);
    size_ = n;
    return *this;
}

std::size_t matrix::index(int x, int y) const
{
    if (x < 0 || y < 0 || x >= size_ || y >= size_) {
        throw std::out_of_range("Matrix index is out of range");
    }

    return static_cast<std::size_t>(x) * static_cast<std::size_t>(size_)
        + static_cast<std::size_t>(y);
}

matrix& matrix::wstaw(int x, int y, int wartosc)
{
    data_[index(x, y)] = wartosc;
    return *this;
}

int matrix::pokaz(int x, int y) const
{
    return data_[index(x, y)];
}

matrix& matrix::dowroc()
{
    for (int row = 0; row < size_; ++row) {
        for (int column = row + 1; column < size_; ++column) {
            std::swap(data_[static_cast<std::size_t>(row) * size_ + column],
                      data_[static_cast<std::size_t>(column) * size_ + row]);
        }
    }
    return *this;
}

matrix& matrix::losuj()
{
    const auto count = element_count(size_);
    std::uniform_int_distribution<int> digit(0, 9);
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = digit(random_engine());
    }
    return *this;
}

matrix& matrix::losuj(int x)
{
    const auto count = element_count(size_);
    if (x < 0 || static_cast<std::size_t>(x) > count) {
        throw std::invalid_argument("Randomized element count is out of range");
    }
    if (x == 0) {
        return *this;
    }

    auto positions = std::make_unique<std::size_t[]>(count);
    for (std::size_t i = 0; i < count; ++i) {
        positions[i] = i;
    }

    std::uniform_int_distribution<int> digit(0, 9);
    for (std::size_t i = 0; i < static_cast<std::size_t>(x); ++i) {
        std::uniform_int_distribution<std::size_t> choose(i, count - 1);
        const std::size_t selected = choose(random_engine());
        std::swap(positions[i], positions[selected]);
        data_[positions[i]] = digit(random_engine());
    }
    return *this;
}

matrix& matrix::diagonalna(int* t)
{
    if (size_ == 0) {
        return *this;
    }
    if (t == nullptr) {
        throw std::invalid_argument("Diagonal data cannot be null");
    }

    const auto count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = 0;
    }
    for (int i = 0; i < size_; ++i) {
        data_[static_cast<std::size_t>(i) * size_ + i] = t[i];
    }
    return *this;
}

matrix& matrix::diagonalna_k(int k, int* t)
{
    if (size_ == 0) {
        return *this;
    }

    if (k < -(size_ - 1) || k > size_ - 1) {
        const std::size_t count = element_count(size_);
        for (std::size_t i = 0; i < count; ++i) {
            data_[i] = 0;
        }
        return *this;
    }

    const int distance = k < 0 ? -k : k;
    const int diagonal_size = size_ - distance;
    if (t == nullptr) {
        throw std::invalid_argument("Diagonal data cannot be null");
    }

    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = 0;
    }
    for (int i = 0; i < diagonal_size; ++i) {
        const int row = k < 0 ? i + distance : i;
        const int column = k > 0 ? i + distance : i;
        data_[static_cast<std::size_t>(row) * size_ + column] = t[i];
    }
    return *this;
}

matrix& matrix::przekatna(int* t)
{
    return diagonalna(t);
}

matrix& matrix::pod_przekatna(int* t)
{
    if (size_ == 0) {
        return *this;
    }

    const auto size = static_cast<std::size_t>(size_);
    const std::size_t value_count = size * (size - 1) / 2;
    if (value_count != 0 && t == nullptr) {
        throw std::invalid_argument("Lower triangle data cannot be null");
    }

    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = 0;
    }
    std::size_t value_index = 0;
    for (int row = 1; row < size_; ++row) {
        for (int column = 0; column < row; ++column) {
            data_[static_cast<std::size_t>(row) * size + column] = t[value_index++];
        }
    }
    return *this;
}

matrix& matrix::nad_przekatna(int* t)
{
    if (size_ == 0) {
        return *this;
    }

    const auto size = static_cast<std::size_t>(size_);
    const std::size_t value_count = size * (size - 1) / 2;
    if (value_count != 0 && t == nullptr) {
        throw std::invalid_argument("Upper triangle data cannot be null");
    }

    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = 0;
    }
    std::size_t value_index = 0;
    for (int row = 0; row < size_; ++row) {
        for (int column = row + 1; column < size_; ++column) {
            data_[static_cast<std::size_t>(row) * size + column] = t[value_index++];
        }
    }
    return *this;
}

matrix& matrix::kolumna(int x, int* t)
{
    if (x < 0 || x >= size_) {
        throw std::out_of_range("Column index is out of range");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Column data cannot be null");
    }

    for (int row = 0; row < size_; ++row) {
        data_[static_cast<std::size_t>(row) * size_ + x] = t[row];
    }
    return *this;
}

matrix& matrix::wiersz(int y, int* t)
{
    if (y < 0 || y >= size_) {
        throw std::out_of_range("Row index is out of range");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Row data cannot be null");
    }

    const std::size_t row_start = static_cast<std::size_t>(y) * size_;
    for (int column = 0; column < size_; ++column) {
        data_[row_start + column] = t[column];
    }
    return *this;
}

matrix& matrix::przekatna()
{
    for (int row = 0; row < size_; ++row) {
        for (int column = 0; column < size_; ++column) {
            data_[static_cast<std::size_t>(row) * size_ + column]
                = row == column ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::pod_przekatna()
{
    for (int row = 0; row < size_; ++row) {
        for (int column = 0; column < size_; ++column) {
            data_[static_cast<std::size_t>(row) * size_ + column]
                = row > column ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::nad_przekatna()
{
    for (int row = 0; row < size_; ++row) {
        for (int column = 0; column < size_; ++column) {
            data_[static_cast<std::size_t>(row) * size_ + column]
                = row < column ? 1 : 0;
        }
    }
    return *this;
}

matrix& matrix::szachownica()
{
    for (int row = 0; row < size_; ++row) {
        for (int column = 0; column < size_; ++column) {
            data_[static_cast<std::size_t>(row) * size_ + column]
                = (row + column) % 2;
        }
    }
    return *this;
}

matrix matrix::operator+(const matrix& m) const
{
    if (size_ != m.size_) {
        throw std::invalid_argument("Matrix sizes must match for addition");
    }

    matrix result(size_);
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        result.data_[i] = checked_sum(data_[i], m.data_[i]);
    }
    return result;
}

matrix matrix::operator-(const matrix& m) const
{
    if (size_ != m.size_) {
        throw std::invalid_argument("Matrix sizes must match for subtraction");
    }

    matrix result(size_);
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        result.data_[i] = checked_int(
            static_cast<long long>(data_[i]) - m.data_[i]);
    }
    return result;
}

matrix matrix::operator*(const matrix& m) const
{
    if (size_ != m.size_) {
        throw std::invalid_argument("Matrix sizes must match for multiplication");
    }

    matrix result(size_);
    for (int row = 0; row < size_; ++row) {
        for (int column = 0; column < size_; ++column) {
            long long sum = 0;
            for (int inner = 0; inner < size_; ++inner) {
                const long long product =
                    static_cast<long long>(data_[static_cast<std::size_t>(row) * size_ + inner])
                    * m.data_[static_cast<std::size_t>(inner) * size_ + column];

                if ((product > 0 && sum > std::numeric_limits<long long>::max() - product)
                    || (product < 0 && sum < std::numeric_limits<long long>::min() - product)) {
                    throw std::overflow_error("Matrix multiplication result is out of range");
                }
                sum += product;
            }
            result.data_[static_cast<std::size_t>(row) * size_ + column] = checked_int(sum);
        }
    }
    return result;
}

matrix matrix::operator+(int value) const
{
    matrix result(size_);
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        result.data_[i] = checked_sum(data_[i], value);
    }
    return result;
}

matrix matrix::operator*(int value) const
{
    matrix result(size_);
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        result.data_[i] = checked_product(data_[i], value);
    }
    return result;
}

matrix matrix::operator-(int value) const
{
    matrix result(size_);
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        result.data_[i] = checked_int(static_cast<long long>(data_[i]) - value);
    }
    return result;
}

/** @brief Prefix increment; adds one to every element. */
matrix& matrix::operator++()
{
    return *this += 1;
}

/** @brief Postfix increment; adds one to every element. */
matrix matrix::operator++(int)
{
    matrix previous(*this);
    *this += 1;
    return previous;
}

/** @brief Prefix decrement; subtracts one from every element. */
matrix& matrix::operator--()
{
    return *this -= 1;
}

/** @brief Postfix decrement; subtracts one from every element. */
matrix matrix::operator--(int)
{
    matrix previous(*this);
    *this -= 1;
    return previous;
}

/** @brief Adds an integer to every element in place. */
matrix& matrix::operator+=(int value)
{
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        (void)checked_sum(data_[i], value);
    }
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = checked_sum(data_[i], value);
    }
    return *this;
}

/** @brief Subtracts an integer from every element in place. */
matrix& matrix::operator-=(int value)
{
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        (void)checked_int(static_cast<long long>(data_[i]) - value);
    }
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = checked_int(static_cast<long long>(data_[i]) - value);
    }
    return *this;
}

/** @brief Multiplies every element in place by an integer. */
matrix& matrix::operator*=(int value)
{
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        (void)checked_product(data_[i], value);
    }
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] = checked_product(data_[i], value);
    }
    return *this;
}

matrix& matrix::operator()(double value)
{
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Matrix increment must be finite");
    }

    const double integral = std::trunc(value);
    if (integral < std::numeric_limits<int>::min()
        || integral > std::numeric_limits<int>::max()) {
        throw std::overflow_error("Matrix increment is out of range");
    }

    const int increment = static_cast<int>(integral);
    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        (void)checked_sum(data_[i], increment);
    }
    for (std::size_t i = 0; i < count; ++i) {
        data_[i] += increment;
    }
    return *this;
}

/** @brief Compares sizes and every corresponding element for equality. */
bool matrix::operator==(const matrix& m) const
{
    if (size_ != m.size_) {
        return false;
    }

    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        if (data_[i] != m.data_[i]) {
            return false;
        }
    }
    return true;
}

/** @brief Reports true only if every element is strictly greater. */
bool matrix::operator>(const matrix& m) const
{
    if (size_ != m.size_) {
        return false;
    }

    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        if (data_[i] <= m.data_[i]) {
            return false;
        }
    }
    return true;
}

/** @brief Reports true only if every element is strictly less. */
bool matrix::operator<(const matrix& m) const
{
    if (size_ != m.size_) {
        return false;
    }

    const std::size_t count = element_count(size_);
    for (std::size_t i = 0; i < count; ++i) {
        if (data_[i] >= m.data_[i]) {
            return false;
        }
    }
    return true;
}

matrix operator+(int value, const matrix& m)
{
    return m + value;
}

matrix operator*(int value, const matrix& m)
{
    return m * value;
}

matrix operator-(int value, const matrix& m)
{
    matrix result(m.size_);
    const std::size_t count = element_count(m.size_);
    for (std::size_t i = 0; i < count; ++i) {
        result.data_[i] = checked_int(static_cast<long long>(value) - m.data_[i]);
    }
    return result;
}

std::ostream& operator<<(std::ostream& output, const matrix& m)
{
    const std::size_t count = element_count(m.size_);
    std::size_t width = 1;
    for (std::size_t i = 0; i < count; ++i) {
        const std::size_t value_width = std::to_string(m.data_[i]).size();
        if (value_width > width) {
            width = value_width;
        }
    }

    for (int row = 0; row < m.size_; ++row) {
        for (int column = 0; column < m.size_; ++column) {
            if (column != 0) {
                output << ' ';
            }
            output << std::setw(static_cast<int>(width))
                   << m.data_[static_cast<std::size_t>(row) * m.size_ + column];
        }
        if (row + 1 < m.size_) {
            output << '\n';
        }
    }
    return output;
}
