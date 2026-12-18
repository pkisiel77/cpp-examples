# 05 - Move semantics

## Cel lekcji

Celem lekcji jest zrozumienie podstaw semantyki przenoszenia. Po lekcji będziesz
umieć rozpoznać sytuację, w której obiekt jest kopiowany, oraz sytuację, w
której zasoby mogą zostać przeniesione.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- klasy i konstruktory,
- konstruktor kopiujący,
- `std::vector`,
- referencje,
- podstawy zarządzania zasobami.

## Krótka teoria

### Problem kopiowania

Kopiowanie obiektu oznacza utworzenie drugiego, niezależnego obiektu z taką samą
zawartością.

```cpp
Report copy = original;
```

Dla małych obiektów koszt jest niewielki. Dla obiektów przechowujących duże
wektory, napisy albo uchwyty do zasobów kopiowanie może być kosztowne.

### Przenoszenie

Przenoszenie pozwala przejąć zasoby z obiektu tymczasowego albo obiektu, którego
już nie potrzebujemy.

```cpp
Report moved = std::move(original);
```

Po `std::move(original)` obiekt `original` nadal istnieje i jest w stanie
poprawnym, ale nieokreślonym (*valid but unspecified*). Możesz go zniszczyć albo
przypisać mu nową wartość, ale nie zakładaj, że zachował dawną zawartość.

## Przykład kodu: `std::move`

`std::move` niczego samo nie przenosi. Ono tylko zamienia wyrażenie na takie,
które może zostać obsłużone przez konstruktor przenoszący albo operator
przenoszący.

Do `std::move` potrzebny jest nagłówek:

```cpp
#include <utility>
```

### Konstruktor przenoszący

Konstruktor przenoszący przyjmuje referencję rvalue:

```cpp
Report(Report&& other) noexcept;
```

W praktyce często nie trzeba pisać go ręcznie, bo typy z biblioteki standardowej
same dobrze obsługują przenoszenie. Własny konstruktor w przykładzie służy
pokazaniu, kiedy przeniesienie następuje.

### Kiedy używać przenoszenia

Przenoszenie jest przydatne, gdy:

- obiekt posiada duży zasób,
- obiekt tymczasowy ma trafić do kontenera,
- funkcja zwraca duży obiekt (tu kompilator działa sam, patrz niżej),
- nie potrzebujemy już starej zawartości obiektu.

Nie należy używać `std::move` mechanicznie. Jeśli obiekt ma być dalej używany z
oczekiwaną zawartością, przenoszenie będzie błędem projektowym.

### Zwracanie obiektu z funkcji

Gdy funkcja zwraca obiekt tymczasowy, np. `return Report{...};`, C++17
gwarantuje pominięcie kopii (*guaranteed copy elision*). Obiekt powstaje od razu
w miejscu docelowym, więc nie działa ani konstruktor kopiujący, ani
przenoszący. Dlatego w przykładzie dla `createReport()` zobaczysz tylko
`Construct report`, bez `Move report`.

Gdy funkcja zwraca nazwaną zmienną lokalną, kompilator zwykle też pomija kopię
(NRVO, *named return value optimization*), ale nie musi. Jeśli jej nie pominie,
użyje przeniesienia. Nie pisz więc `return std::move(local);`, bo to utrudnia
kompilatorowi NRVO.

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/move_semantics.cpp`](examples/move_semantics.cpp).

Kompilacja:

```sh
c++ -std=c++17 -Wall -Wextra -pedantic \
  examples/move_semantics.cpp -o move_semantics
./move_semantics
```

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Usuń `std::move` i sprawdź, czy uruchamia się kopiowanie czy przenoszenie.
3. Dodaj operator przypisania przenoszącego.
4. Dodaj metodę `size`, która zwraca liczbę elementów raportu.
5. Po przeniesieniu obiektu wypisz jego rozmiar i porównaj z nowym obiektem.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- wyjaśnić różnicę między kopiowaniem i przenoszeniem,
- użyć `std::move`,
- wyjaśnić, że `std::move` samo nie przenosi danych,
- rozpoznać konstruktor przenoszący,
- zachować ostrożność przy używaniu obiektu po przeniesieniu,
- skompilować przykład w standardzie C++17.
