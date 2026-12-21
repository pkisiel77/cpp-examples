# 13 - Wymagania dla szablonów: concepts

## Cel lekcji

Celem lekcji jest poznanie *concepts* z C++20, czyli nazwanych wymagań dla typów.
Po lekcji będziesz umieć ograniczyć szablon do odpowiednich typów i przeczytać
komunikat o błędzie, gdy typ nie pasuje.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- funkcje i przeciążanie funkcji,
- `auto`,
- kontenery STL.

## Krótka teoria

### Szablon funkcji w skrócie

Szablon pozwala napisać funkcję raz dla wielu typów. Kompilator tworzy osobną
wersję dla każdego użytego typu `T`:

```cpp
template <typename T>
T larger(T left, T right) {
    return left < right ? right : left;
}

larger(3, 7);     // T to int
larger(2.5, 1.5); // T to double
```

Szablonami są też `std::vector<int>` i `std::sort`, więc używasz ich od dawna.

### Problem: szablon przyjmuje wszystko

Funkcja licząca średnią ma sens tylko dla liczb, ale zwykły szablon tego nie
mówi:

```cpp
template <typename T>
double average(const std::vector<T>& values);
```

Wywołanie dla `std::vector<std::string>` też zostanie przyjęte. Błąd pojawi się
dopiero w środku funkcji, a komunikat może być długi i niezrozumiały.

### Concept mówi, czego potrzebujemy

```cpp
#include <concepts>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
double average(const std::vector<T>& values);
```

Zapis `template <Number T>` znaczy: `T` musi być liczbą. Dla tekstów kompilator
od razu pokaże, że typ nie spełnia wymagania `Number`, i wskaże miejsce
wywołania.

Krótszy zapis z `auto` znaczy to samo:

```cpp
double half(Number auto value) {
    return static_cast<double>(value) / 2.0;
}
```

### Gotowe concepts

Wiele wymagań jest już w bibliotece standardowej:

| Concept | Wymaganie |
| --- | --- |
| `std::integral` | typ całkowity, np. `int`, `char`, `bool` |
| `std::floating_point` | `float`, `double` |
| `std::same_as<U>` | dokładnie typ `U` |
| `std::convertible_to<U>` | da się zamienić na `U` |
| `std::totally_ordered` | działają `==`, `<`, `>` i pozostałe porównania |

### Własne wymagania: `requires`

Można też opisać, jakie operacje ma obsługiwać typ:

```cpp
template <typename T>
concept Describable = requires(const T& object) {
    { object.describe() } -> std::convertible_to<std::string>;
};

void print(const Describable auto& object) {
    std::cout << object.describe() << '\n';
}
```

To wymaganie spełnia każdy typ z metodą `describe()`, która zwraca tekst. Klasy
nie muszą mieć wspólnej klasy bazowej.

### Concept czy klasa bazowa

- Klasa bazowa i `virtual`: typ obiektu poznajemy dopiero w trakcie działania,
  np. gdy różne figury leżą w jednym wektorze.
- Concept: typ jest znany podczas kompilacji, a chcemy napisać jedną funkcję dla
  wielu typów.

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/concepts_basics.cpp`](examples/concepts_basics.cpp).

Kompilacja:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
  examples/concepts_basics.cpp -o concepts_basics
./concepts_basics
```

## Typowe błędy

- Pisanie własnego wymagania, gdy istnieje gotowe w `<concepts>`.
- Zbyt szerokie wymaganie. `std::integral` przyjmuje też `bool` i `char`.
- Używanie szablonu tam, gdzie wystarczy zwykła funkcja dla jednego typu.

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Wywołaj `average` dla wektora tekstów i przeczytaj komunikat kompilatora.
   Potem usuń to wywołanie.
3. Napisz funkcję `isEven`, która przyjmuje tylko typy całkowite.
4. Ogranicz funkcję `larger` do typów spełniających `std::totally_ordered`.
5. Dodaj własną klasę z metodą `describe()` i przekaż ją do `print`.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- wyjaśnić, po co ograniczać szablon,
- użyć gotowego concept z biblioteki standardowej,
- napisać prosty własny concept,
- wskazać różnicę między concept a klasą bazową.
