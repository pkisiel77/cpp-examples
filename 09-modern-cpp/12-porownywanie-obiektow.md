# 12 - Porównywanie obiektów: operator `<=>`

## Cel lekcji

Celem lekcji jest poznanie operatora `<=>` z C++20. Po lekcji będziesz umieć
jedną linią dodać do struktury wszystkie porównania oraz napisać własną
kolejność, gdy domyślna nie pasuje.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- struktury i klasy,
- [przeciążanie operatorów](../06-oop/06-przeciazanie-operatorow.md),
- sortowanie kontenerów.

## Krótka teoria

### Sześć operatorów w jednej linii

Aby porównywać własny typ, trzeba było dotąd napisać do sześciu operatorów:
`==`, `!=`, `<`, `<=`, `>`, `>=`. W C++20 kompilator zrobi to sam:

```cpp
#include <compare>

struct Version {
    int major = 0;
    int minor = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;
};
```

Teraz działają wszystkie porównania:

```cpp
Version installed{1, 4, 0};
Version required{1, 10, 0};

installed < required;  // true
installed == required; // false
```

Działa też sortowanie oraz użycie typu jako klucza w `std::map`.

### Kolejność pól ma znaczenie

Domyślne porównanie sprawdza pola po kolei, od góry. Pierwsza różnica decyduje.
Dla wersji `1.4.0` i `1.10.0`:

1. `major`: 1 i 1, równe, sprawdzamy dalej,
2. `minor`: 4 i 10, pierwsze jest mniejsze, koniec.

Gdyby w strukturze pierwsze było pole `patch`, wynik byłby inny. Ustaw więc pola
od najważniejszego.

### Co zwraca `<=>`

Operator nazywany jest potocznie *spaceship* (statek kosmiczny). Odpowiada na
pytanie „mniejszy, równy czy większy?” za jednym razem:

```cpp
const auto result = installed <=> required;

if (result < 0) {
    std::cout << "za stara wersja\n";
} else if (result == 0) {
    std::cout << "ta sama wersja\n";
} else {
    std::cout << "nowsza wersja\n";
}
```

Wynik porównuje się tylko z zerem. W zwykłym kodzie nadal pisz `<` i `==`, bo
są czytelniejsze.

### Własna kolejność

Czasem domyślna kolejność nie pasuje. Zadania chcemy ustawić od najwyższego
priorytetu, a przy równym priorytecie według nazwy:

```cpp
struct Task {
    std::string name;
    int priority = 0;

    std::strong_ordering operator<=>(const Task& other) const {
        if (const auto result = other.priority <=> priority; result != 0) {
            return result;
        }
        return name <=> other.name;
    }

    bool operator==(const Task&) const = default;
};
```

Są tu dwa ważne szczegóły:

- priorytety są porównane odwrotnie (`other` po lewej), więc większy jest
  pierwszy,
- własny `<=>` nie tworzy operatora `==`, dlatego trzeba go dodać osobno.

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/spaceship_compare.cpp`](examples/spaceship_compare.cpp).

Kompilacja:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
  examples/spaceship_compare.cpp -o spaceship_compare
./spaceship_compare
```

## Typowe błędy

- Brak `#include <compare>`.
- Pola w przypadkowej kolejności przy `= default`.
- Własny `<=>` bez `operator==`. Wyrażenie `left == right` się nie skompiluje.
- Porównywanie wyniku `<=>` z liczbą inną niż 0.

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Utwórz strukturę `Date` z polami `year`, `month`, `day` i domyślnym
   porównaniem. Posortuj kilka dat.
3. Przestaw pole `day` na początek i sprawdź, jak zmieni się wynik.
4. Utwórz strukturę `Player`, która ustawia graczy od najwyższego wyniku.
5. Użyj `Version` jako klucza w `std::map`.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- dodać domyślne porównania do struktury,
- wyjaśnić, jak kolejność pól wpływa na wynik,
- napisać własny operator `<=>`,
- powiedzieć, kiedy trzeba osobno dodać `operator==`.
