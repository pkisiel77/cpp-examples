# 09 - Formatowanie tekstu: `std::format`

## Cel lekcji

Celem lekcji jest poznanie `std::format` z C++20. Po lekcji będziesz umieć
wstawić wartości do tekstu, ustawić szerokość kolumny i liczbę miejsc po
przecinku oraz wybrać między `std::format` a manipulatorami `std::cout`.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- `std::string`,
- wypisywanie przez `std::cout`,
- podstawy `<iomanip>`, np. `std::setw` i `std::setprecision`,
- kompilator z obsługą C++20 (patrz [kompilator](../00-start/kompilator.md)).

## Krótka teoria

### Wzorzec z miejscami na wartości

`std::format` przyjmuje wzorzec i wartości. Każda para `{}` zostaje zastąpiona
kolejną wartością, a wynikiem jest `std::string`:

```cpp
#include <format>

std::string text = std::format("{} ma {} punktow", "Anna", 82);
// Anna ma 82 punktow
```

Cały układ tekstu widać w jednym miejscu. W wersji z `<<` jest on pocięty na
kawałki:

```cpp
std::cout << "Anna" << " ma " << 82 << " punktow\n";
```

### Opis formatu

Po dwukropku w klamrach można podać, jak wyświetlić wartość:

| Zapis | Znaczenie | Przykład | Wynik |
| --- | --- | --- | --- |
| `{:.2f}` | dwa miejsca po przecinku | `3.14159` | `3.14` |
| `{:8}` | szerokość 8 znaków | `42` | `______42` |
| `{:<8}` | do lewej | `42` | `42______` |
| `{:>8}` | do prawej | `"abc"` | `_____abc` |
| `{:^8}` | na środku | `"abcd"` | `__abcd__` |
| `{:04}` | zera z przodu | `7` | `0007` |
| `{:x}` | szesnastkowo | `255` | `ff` |

W tabeli znak `_` oznacza spację. Bez znaku `<`, `>` albo `^` liczby są
wyrównane do prawej, a teksty do lewej.

### Opis działa tylko dla jednej wartości

Manipulatory strumienia, np. `std::fixed` i `std::setprecision`, zostają
włączone dla wszystkich następnych liczb. W `std::format` opis dotyczy tylko
swojej wartości, więc niczego nie trzeba przywracać:

```cpp
std::format("{:.1f} i {}", 2.345, 2.345); // 2.3 i 2.345
```

### Błędy wykrywa kompilator

Wzorzec jest sprawdzany w czasie kompilacji. Brakująca wartość albo zły opis
nie pozwoli zbudować programu:

```cpp
std::format("{} {}", 1);        // blad kompilacji: brakuje wartosci
std::format("{:.2f}", "tekst"); // blad kompilacji: tekst to nie liczba
```

## Przykład kodu: tabela

```cpp
for (const Product& product : products) {
    std::cout << std::format("{:<10}{:>8.2f}{:>6}\n",
                             product.name, product.price, product.count);
}
```

Wynik:

```text
Klawiatura  149.90     3
Mysz         59.00    12
Monitor     899.50     1
```

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/format_report.cpp`](examples/format_report.cpp).

Kompilacja:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
  examples/format_report.cpp -o format_report
./format_report
```

## Typowe błędy

- Brak `#include <format>`.
- Kompilacja bez `-std=c++20` albo starym kompilatorem. W GCC potrzebna jest
  wersja 13 lub nowsza.
- Oczekiwanie, że `std::format` coś wypisze. Funkcja tylko zwraca tekst.
- Zapis pojedynczej klamry w tekście. Aby wyświetlić `{`, wpisz `{{`.

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Dodaj do tabeli wiersz nagłówka o tych samych szerokościach kolumn.
3. Wypisz godzinę w formacie `07:05` na podstawie dwóch liczb `int`.
4. Wypisz liczbę 255 w systemie dziesiętnym, szesnastkowym (`{:x}`)
   i dwójkowym (`{:b}`).
5. Usuń jedną z wartości i przeczytaj komunikat kompilatora.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- wstawić wartości do wzorca,
- ustawić szerokość, wyrównanie i liczbę miejsc po przecinku,
- przygotować wyrównaną tabelę,
- wyjaśnić, dlaczego opis formatu nie wpływa na następne wartości.
