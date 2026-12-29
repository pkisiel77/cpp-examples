# Przed projektami: `enum class`, liczby losowe i kolejki

## Cel lekcji

Celem lekcji jest zebranie w jednym miejscu narzędzi, których wymagają
projekty, a które w kursie pojawiają się późno albo wcale. Po lekcji będziesz
umieć zapisać stan gry jako `enum class`, losować liczby przez `<random>`
oraz wybrać `std::deque` albo `std::priority_queue`, gdy zwykły wektor
nie wystarcza.

Lekcja przydaje się szczególnie przed projektami:

- [Tetris](project-04-tetris.md), [Snake](project-05-snake.md),
  [Snake w oknie](project-15-snake-w-oknie.md) - `enum class`, losowanie,
  `std::deque`,
- [Pac-Man](project-06-pacman.md) - `enum class`, losowanie,
- [Kolejkowanie zamówień](project-02-kolejkowanie-zamowien.md) - `enum class`,
  `std::deque`,
- [Najkrótsza droga w labiryncie](project-13-labirynt.md) - `enum class`,
  `std::priority_queue`.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- instrukcję `switch`,
- struktury i klasy,
- `std::vector`, `std::queue` i `std::stack` z
  [segmentu o STL](../07-stl-struktury-danych/README.md).

## Krótka teoria

### `enum class`

`enum class` to typ, który ma tylko kilka nazwanych wartości. Dokładnie
opisuje go lekcja
[09-modern-cpp/04-enum-class-override-aliasy.md](../09-modern-cpp/04-enum-class-override-aliasy.md).
Do projektów wystarczy to:

```cpp
enum class Direction
{
    Up,
    Down,
    Left,
    Right
};

Direction direction = Direction::Right;

if (direction == Direction::Right)
{
    // ...
}
```

Wartości zawsze piszemy z nazwą typu. `enum class` dobrze pasuje do
kierunku ruchu, rodzaju pola planszy, typu klocka albo statusu zamówienia.
Jest czytelniejszy niż liczby `0`, `1`, `2` i kompilator nie pozwoli
pomylić go z liczbą.

### Liczby losowe: `<random>`

Do losowania używamy trzech elementów:

```cpp
#include <random>

std::random_device seed;                           // ziarno
std::mt19937 generator(seed());                    // generator
std::uniform_int_distribution<int> column(0, 9);   // zakres 0-9 włącznie

int x = column(generator);
```

- `std::random_device` daje ziarno, czyli wartość startową.
- `std::mt19937` to generator. Tworzymy go raz, na początku programu, a nie
  przy każdym losowaniu.
- `std::uniform_int_distribution<int>(a, b)` zamienia wynik generatora na
  liczbę z zakresu od `a` do `b`, obu włącznie.

W testach przydaje się stałe ziarno, np. `std::mt19937 generator(42);`.
Wtedy program losuje za każdym razem tę samą sekwencję, więc błąd łatwo
powtórzyć. Ta sama sekwencja z rozkładu może się jednak różnić między
kompilatorami, bo standard nie określa, jak dokładnie działa
`uniform_int_distribution`.

### `std::deque`

`std::deque` to kolejka dwustronna. Szybko dodaje i usuwa elementy z obu
końców: `push_front`, `push_back`, `pop_front`, `pop_back`. W przeciwieństwie
do `std::queue` pozwala też przejść po wszystkich elementach pętlą
zakresową i sięgnąć po element przez `[]`.

Przykład: wąż w grze Snake. W każdym kroku nowa głowa trafia na początek,
a ogon znika z końca:

```cpp
#include <deque>

std::deque<Position> snake = {{5, 5}, {4, 5}, {3, 5}};

snake.push_front({6, 5});  // nowa głowa
snake.pop_back();          // ogon znika
```

W `std::vector` dodanie na początek przesuwa wszystkie elementy, więc przy
długim wężu byłoby wolniejsze.

### `std::priority_queue`

`std::priority_queue` to kolejka, w której na górze zawsze jest największy
element, niezależnie od kolejności dodawania. Ma metody `push`, `top`, `pop`
i `empty`, tak jak `std::stack`.

Gdy potrzebny jest najmniejszy element na górze, np. najkrótsza odległość
w algorytmie Dijkstry, podajemy porównanie `std::greater`:

```cpp
#include <queue>
#include <vector>

std::priority_queue<int, std::vector<int>, std::greater<int>> distances;
distances.push(7);
distances.push(2);
distances.push(5);

std::cout << distances.top() << std::endl;  // 2
```

## Przykład referencyjny

Pełny przykład znajduje się w pliku
[examples/project_toolkit.cpp](examples/project_toolkit.cpp). Łączy
wszystkie cztery narzędzia: losuje kolumny, przesuwa węża w kierunku
z `enum class` i wybiera najmniejszą odległość z kolejki priorytetowej.

## Typowe błędy

- Tworzenie `std::mt19937` przy każdym losowaniu, np. w funkcji
  `losujPole()`. Generator trzeba utworzyć raz i przekazywać przez
  referencję albo trzymać jako pole klasy.
- Zakres `uniform_int_distribution<int>(0, 10)` dla tablicy 10 elementów.
  Obie granice są włącznie, więc poprawny zakres to `(0, 9)`.
- `std::rand() % 10` ze starszych materiałów. Działa, ale ma słabszą jakość
  i wymaga osobnego `std::srand`. W projektach używaj `<random>`.
- `std::queue` tam, gdzie trzeba przejść po wszystkich elementach.
  `std::queue` udostępnia tylko `front` i `back`. Wtedy wybierz `std::deque`.
- `top()` albo `pop()` na pustej `priority_queue`. Najpierw sprawdź
  `empty()`.

## Zadania do wykonania

1. Uruchom przykład kilka razy. Następnie zamień ziarno na `42` i sprawdź,
   że losowane kolumny się powtarzają.
2. Napisz funkcję, która losuje wolne pole na planszy 10 x 10, pomijając
   pola zajęte przez węża.
3. Dodaj do przykładu `enum class Tile { Empty, Wall, Food }` i planszę
   `std::vector<std::vector<Tile>>`. Wypisz ją znakami `.`, `#` i `*`.
4. Zmień `std::priority_queue` tak, żeby na górze była największa wartość.
   Co trzeba usunąć z deklaracji?

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- zdefiniować `enum class` i użyć go w `switch`,
- wylosować liczbę z podanego zakresu przez `<random>`,
- wyjaśnić, dlaczego generator tworzy się raz,
- dobrać `std::deque` albo `std::priority_queue` do problemu z projektu.
