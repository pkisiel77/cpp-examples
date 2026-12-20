# 11 - Zakresy i widoki: `std::ranges`

## Cel lekcji

Celem lekcji jest poznanie algorytmów z przestrzeni `std::ranges` i widoków
`std::views` z C++20. Po lekcji będziesz umieć posortować strukturę po wybranym
polu bez lambdy oraz połączyć filtrowanie i przekształcanie w czytelny potok.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- `std::vector` i algorytmy STL,
- [lambdy](03-lambda-i-algorytmy.md),
- pętlę zakresową.

## Krótka teoria

### Algorytm przyjmuje cały kontener

Klasyczne algorytmy potrzebują pary iteratorów. Wersje z `std::ranges`
przyjmują kontener:

```cpp
std::sort(numbers.begin(), numbers.end());

std::ranges::sort(numbers);
```

Zapis jest krótszy i nie da się już pomylić iteratorów dwóch kontenerów.

### Projekcja: po czym porównywać

Sortowanie struktur wymagało dotąd lambdy:

```cpp
std::sort(students.begin(), students.end(),
          [](const Student& left, const Student& right) {
              return left.points < right.points;
          });
```

Algorytmy `std::ranges` przyjmują *projekcję*, czyli informację, które pole wziąć
pod uwagę:

```cpp
std::ranges::sort(students, {}, &Student::points);                   // rosnaco
std::ranges::sort(students, std::ranges::greater{}, &Student::points); // malejaco
```

Drugi argument to sposób porównania. Puste klamry `{}` oznaczają domyślny, czyli
rosnąco. Zapis `&Student::points` wskazuje pole.

Projekcja działa też w innych algorytmach:

```cpp
auto position = std::ranges::find(students, "Anna", &Student::name);
```

### Widoki i potoki

Widok przetwarza elementy dopiero wtedy, gdy są potrzebne, i nie tworzy nowego
kontenera. Widoki łączy się znakiem `|`, a dane płyną od lewej do prawej:

```cpp
auto names = students
    | std::views::filter([](const Student& student) { return student.points >= 50; })
    | std::views::transform(&Student::name);

for (const std::string& name : names) {
    std::cout << name << '\n';
}
```

Ten kod czyta się jak zdanie: weź studentów, zostaw tych z co najmniej 50
punktami, podaj ich imiona.

Najczęściej używane widoki:

| Widok | Działanie |
| --- | --- |
| `std::views::filter(warunek)` | zostawia elementy spełniające warunek |
| `std::views::transform(funkcja)` | zamienia każdy element |
| `std::views::take(n)` | bierze pierwsze `n` elementów |
| `std::views::drop(n)` | pomija pierwsze `n` elementów |
| `std::views::reverse` | odwraca kolejność |
| `std::views::iota(a, b)` | liczby od `a` do `b - 1` |

### Widok nie jest kopią

Widok pamięta, skąd brać dane. Jeśli potrzebujesz osobnego wektora, skopiuj
elementy:

```cpp
std::vector<std::string> passed;
std::ranges::copy(names, std::back_inserter(passed));
```

Oryginalny kontener musi istnieć tak długo, jak długo używasz widoku.

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/ranges_views.cpp`](examples/ranges_views.cpp).

Kompilacja:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
  examples/ranges_views.cpp -o ranges_views
./ranges_views
```

## Typowe błędy

- Brak `#include <ranges>` albo `#include <algorithm>`.
- Zapis `std::ranges::sort(students, &Student::points)`. Projekcja jest trzecim
  argumentem, więc przed nią potrzebne są `{}`.
- Próba sortowania widoku `filter`. Najpierw skopiuj elementy do wektora.
- Zwracanie z funkcji widoku na jej lokalny wektor.
- Bardzo długi potok w jednym wierszu. Każdy krok zapisz w osobnym.

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Posortuj studentów alfabetycznie za pomocą projekcji.
3. Wypisz trzech najlepszych studentów z użyciem `std::views::take`.
4. Wypisz kwadraty liczb od 1 do 10, korzystając z `iota` i `transform`.
5. Przepisz jedno z wcześniejszych zadań z `std::copy_if` na widok `filter`.
   Porównaj czytelność.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- wywołać algorytm `std::ranges` na całym kontenerze,
- posortować struktury z użyciem projekcji,
- połączyć `filter` i `transform` w potok,
- wyjaśnić, że widok nie kopiuje danych,
- zapisać wynik potoku do wektora.
