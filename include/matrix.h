#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>

class matrix {
public:
    matrix();
    explicit matrix(int n);
    matrix(int n, int* t);
    matrix(const matrix& m);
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
    matrix& kolumna(int x, int* t);
    matrix& wiersz(int y, int* t);
    matrix& przekatna();
    matrix& pod_przekatna();
    matrix& nad_przekatna();
    matrix& szachownica();

    matrix operator+(const matrix& m) const;
    matrix operator*(const matrix& m) const;
    matrix operator+(int value) const;
    matrix operator*(int value) const;
    matrix operator-(int value) const;
    matrix operator++(int);
    matrix operator--(int);
    matrix& operator+=(int value);
    matrix& operator-=(int value);
    matrix& operator*=(int value);
    bool operator==(const matrix& m) const;
    bool operator>(const matrix& m) const;
    bool operator<(const matrix& m) const;
    matrix& operator()(double value);

    friend matrix operator+(int value, const matrix& m);
    friend matrix operator*(int value, const matrix& m);
    friend matrix operator-(int value, const matrix& m);
    friend std::ostream& operator<<(std::ostream& output, const matrix& m);

private:
    int size_;
    std::unique_ptr<int[]> data_;

    std::size_t index(int x, int y) const;
};
