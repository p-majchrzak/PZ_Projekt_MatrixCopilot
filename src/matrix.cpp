#include "matrix.h"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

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

std::mt19937& random_engine()
{
    static thread_local std::mt19937 engine(std::random_device{}());
    return engine;
}

} // namespace

matrix::matrix()
    : size_(0), data_(nullptr)
{
}

matrix::matrix(int n)
    : size_(n), data_(std::make_unique<int[]>(element_count(n)))
{
}

matrix::matrix(int n, int* t)
    : matrix(n)
{
    const std::size_t count = element_count(n);
    if (count != 0 && t == nullptr) {
        throw std::invalid_argument("Matrix data cannot be null");
    }

    if (count != 0) {
        std::copy_n(t, count, data_.get());
    }
}

matrix::matrix(matrix& m)
    : size_(m.size_), data_(std::make_unique<int[]>(element_count(m.size_)))
{
    const std::size_t count = element_count(m.size_);
    if (count != 0) {
        std::copy_n(m.data_.get(), count, data_.get());
    }
}

matrix::~matrix() = default;

void matrix::alokuj(int n)
{
    if (n <= 0) {
        throw std::invalid_argument("Matrix size must be positive");
    }

    if (n <= size_) {
        return;
    }

    auto new_data = std::make_unique<int[]>(element_count(n));
    for (int row = 0; row < size_; ++row) {
        std::copy_n(data_.get() + static_cast<std::size_t>(row) * size_,
                    size_,
                    new_data.get() + static_cast<std::size_t>(row) * n);
    }

    data_.swap(new_data);
    size_ = n;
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

    std::vector<std::size_t> positions(count);
    std::iota(positions.begin(), positions.end(), 0);
    std::shuffle(positions.begin(), positions.end(), random_engine());

    std::uniform_int_distribution<int> digit(0, 9);
    for (int i = 0; i < x; ++i) {
        data_[positions[static_cast<std::size_t>(i)]] = digit(random_engine());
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
    std::fill_n(data_.get(), count, 0);
    for (int i = 0; i < size_; ++i) {
        data_[static_cast<std::size_t>(i) * size_ + i] = t[i];
    }
    return *this;
}

matrix& matrix::diagonalna_k(int k, int* t)
{
    if (size_ == 0) {
        if (k != 0) {
            throw std::out_of_range("Diagonal offset is out of range");
        }
        return *this;
    }

    if (k < -(size_ - 1) || k > size_ - 1) {
        throw std::out_of_range("Diagonal offset is out of range");
    }

    const int distance = k < 0 ? -k : k;
    const int diagonal_size = size_ - distance;
    if (t == nullptr) {
        throw std::invalid_argument("Diagonal data cannot be null");
    }

    std::fill_n(data_.get(), element_count(size_), 0);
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

    std::fill_n(data_.get(), element_count(size_), 0);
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

    std::fill_n(data_.get(), element_count(size_), 0);
    std::size_t value_index = 0;
    for (int row = 0; row < size_; ++row) {
        for (int column = row + 1; column < size_; ++column) {
            data_[static_cast<std::size_t>(row) * size + column] = t[value_index++];
        }
    }
    return *this;
}

matrix& matrix::szachownica()
{
    for (int row = 0; row < size_; ++row) {
        for (int column = 0; column < size_; ++column) {
            data_[static_cast<std::size_t>(row) * size_ + column] =
                (row + column) % 2;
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

    std::copy_n(t, size_, data_.get() + static_cast<std::size_t>(y) * size_);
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
