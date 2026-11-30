#include "matrix.h"

#include <algorithm>
#include <cstddef>
#include <stdexcept>

namespace {

std::size_t element_count(int n)
{
    if (n < 0) {
        throw std::invalid_argument("Matrix size cannot be negative");
    }

    return static_cast<std::size_t>(n) * static_cast<std::size_t>(n);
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
