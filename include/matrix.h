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
    matrix& wstaw(int x, int y, int wartosc);
    int pokaz(int x, int y) const;
    matrix& dowroc();
    matrix& losuj();
    matrix& losuj(int x);
    matrix& diagonalna(int* t);
    matrix& diagonalna_k(int k, int* t);
    matrix& przekatna(int* t);
    matrix& pod_przekatna(int* t);
    matrix& nad_przekatna(int* t);
    matrix& szachownica();
    matrix& kolumna(int x, int* t);
    matrix& wiersz(int y, int* t);
    matrix& przekatna();
    matrix& pod_przekatna();
    matrix& nad_przekatna();
    matrix& szachownica();

private:
    int size_;
    std::unique_ptr<int[]> data_;

    std::size_t index(int x, int y) const;
};
