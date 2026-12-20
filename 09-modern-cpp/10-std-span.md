# 10 - Widok na dane: `std::span`

## Cel lekcji

Celem lekcji jest poznanie `std::span` z C++20. Po lekcji będziesz umieć napisać
jedną funkcję, która przyjmuje zwykłą tablicę, `std::array` i `std::vector`,
bez kopiowania danych i bez osobnego parametru z rozmiarem.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- tablice i wskaźniki,
- `std::vector`,
- przekazywanie przez referencję,
- pętlę zakresową.

## Krótka teoria

### Problem: tablica gubi rozmiar

Tablica przekazana do funkcji zamienia się we wskaźnik. Rozmiar trzeba podać
osobno i łatwo się przy tym pomylić:

```cpp
int sum(const int* values, int size);

int numbers[3] = {1, 2, 3};
sum(numbers, 4); // kompiluje sie, ale czyta pamiec poza tablica
```

Parametr `const std::vector<int>&` rozwiązuje ten problem, ale nie przyjmie
zwykłej tablicy.

### `std::span` to adres i rozmiar razem

`std::span<T>` nie przechowuje danych. Pamięta tylko, gdzie się zaczynają i ile
ich jest:

```cpp
#include <span>

int sum(std::span<const int> values) {
    int result = 0;
    for (const int value : values) {
        result += value;
    }
    return result;
}
```

Tę samą funkcję można wywołać na trzy sposoby:

```cpp
int array[] = {1, 2, 3};
std::array<int, 3> fixed{1, 2, 3};
std::vector<int> dynamic{1, 2, 3};

sum(array);
sum(fixed);
sum(dynamic);
```

Rozmiar ustala kompilator albo kontener, więc nie da się go podać źle.

### Odczyt i zapis

- `std::span<const int>` pozwala tylko czytać,
- `std::span<int>` pozwala zmieniać oryginalne dane.

```cpp
void doubleAll(std::span<int> values) {
    for (int& value : values) {
        value *= 2;
    }
}
```

`std::span` przekazujemy przez wartość. Kopiuje się wtedy tylko adres i rozmiar,
a nie elementy.

### Fragment danych

Metody `first`, `last` i `subspan` zwracają widok na część danych. Nadal nic się
nie kopiuje:

```cpp
std::span<const int> view = dynamic;

view.first(2);      // dwa pierwsze elementy
view.last(2);       // dwa ostatnie elementy
view.subspan(1, 2); // dwa elementy od indeksu 1
```

Program musi sam sprawdzić, czy fragment mieści się w danych.

### Widok nie przedłuża życia danych

`std::span` zachowuje się pod tym względem jak wskaźnik. Gdy dane znikną albo
`std::vector` przeniesie je w inne miejsce, widok staje się nieważny:

```cpp
std::vector<int> numbers{1, 2, 3};
std::span<int> view = numbers;

numbers.push_back(4); // vector mogl przeniesc dane
// uzycie view w tym miejscu to blad
```

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/span_views.cpp`](examples/span_views.cpp).

Kompilacja:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
  examples/span_views.cpp -o span_views
./span_views
```

## Typowe błędy

- Zwracanie z funkcji `std::span` na jej lokalny wektor.
- Używanie widoku po `push_back` na wektorze.
- Parametr `std::span<int>` w funkcji, która tylko czyta. Nie przyjmie ona
  danych `const`. Użyj `std::span<const int>`.
- Wyjście poza zakres. `view[10]` nie sprawdza granic, tak samo jak w tablicy.

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Napisz funkcję `maxValue`, która przyjmuje `std::span<const int>`. Ustal, co
   ma zrobić dla pustych danych.
3. Wywołaj ją dla tablicy, `std::array` i `std::vector`.
4. Policz sumę pierwszej i drugiej połowy wektora bez kopiowania.
5. Napisz funkcję, która zeruje wszystkie elementy.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- wyjaśnić, co przechowuje `std::span`,
- napisać funkcję działającą dla tablicy i wektora,
- wybrać między `std::span<int>` a `std::span<const int>`,
- wskazać sytuację, w której widok staje się nieważny.
