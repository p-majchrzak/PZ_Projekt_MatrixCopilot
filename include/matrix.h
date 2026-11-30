#pragma once

#include <cstddef>
#include <memory>

class matrix {
public:
    matrix();
    explicit matrix(int n);
    matrix(int n, int* t);
    matrix(matrix& m);
    ~matrix();

    void alokuj(int n);
    void wstaw(int x, int y, int wartosc);
    void pokaz(int x, int y);
    void dowroc();
    void losuj();
    void losuj(int x);

private:
    int size_;
    std::unique_ptr<int[]> data_;

    std::size_t index(int x, int y) const;
};
