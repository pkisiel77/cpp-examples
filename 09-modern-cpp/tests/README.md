# Testy - 09 Modern C++

Ten katalog zawiera małe testy automatyczne do segmentu modern C++. Testy są
pisane bez zewnętrznego frameworka, aby można je było kompilować tym samym
kompilatorem co przykłady lekcyjne.

## Uruchomienie

Z katalogu głównego repozytorium:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
    09-modern-cpp/tests/test_modern_cpp.cpp \
    -o /tmp/test_modern_cpp

/tmp/test_modern_cpp

c++ -std=c++20 -Wall -Wextra -pedantic \
    09-modern-cpp/tests/test_cpp20.cpp \
    -o /tmp/test_cpp20

/tmp/test_cpp20
```

Można też uruchomić pełny zestaw kontroli:

```sh
sh tools/check-examples.sh
```

## Zakres testu

- wyszukiwanie najlepszego elementu z użyciem pętli zakresowej i `nullptr`,
- użycie `enum class` i aliasów typów,
- filtrowanie oraz liczenie elementów z lambdami,
- przenoszenie danych przez konstruktor z `std::move`,
- elementy C++20: `std::format`, `std::span`, `std::ranges`, operator `<=>` i concepts.
