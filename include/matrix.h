#pragma once

#include <memory>

class matrix {
public:
    matrix();
    explicit matrix(int n);
    matrix(int n, int* t);
    matrix(matrix& m);
    ~matrix();

    void alokuj(int n);

private:
    int size_;
    std::unique_ptr<int[]> data_;
};
