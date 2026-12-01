# Klasa `matrix`

Projekt zawiera klasę kwadratowej macierzy liczb całkowitych w C++. Dane są przechowywane w dynamicznym buforze w układzie wierszowym, zarządzanym przez `std::unique_ptr<int[]>`.

## Struktura plików

- `include/matrix.h` — deklaracja klasy i jej publicznego interfejsu.
- `src/matrix.cpp` — implementacja metod i operatorów.
- `src/main.cpp` — przykładowe użycie klasy.

## Funkcje

Klasa udostępnia konstruktory, kopiowanie, alokowanie pamięci, odczyt i zapis elementów, transpozycję, losowanie oraz wypełnianie macierzy przekątnymi, trójkątami i wzorem szachownicy. Obsługuje również działania na macierzach i liczbach, operatory modyfikujące i porównujące oraz wypisywanie macierzy do strumienia.

Indeksy elementów liczone są od zera. Niepoprawne indeksy, argumenty i działania, których wynik przekracza zakres typu `int`, są zgłaszane wyjątkami standardowymi.

## Kompilacja i uruchomienie

Wymagany jest kompilator obsługujący C++17. Z głównego katalogu projektu uruchom:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/matrix.cpp src/main.cpp -o matrix_demo
./matrix_demo
```

Program prezentuje przykładowe operacje klasy i wypisuje ich wyniki w terminalu.
