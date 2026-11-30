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

matrix::~matrix() = default;
