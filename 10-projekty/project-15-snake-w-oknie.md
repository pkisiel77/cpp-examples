# Projekt 15 - Snake w oknie graficznym

## Cel projektu

Celem projektu jest przygotowanie gry Snake w prawdziwym oknie: z kolorami,
płynnym rysowaniem i sterowaniem z klawiatury. Projekt ma pokazać użycie
zewnętrznej biblioteki, budowanie programu przez CMake oraz pętlę gry.

To dalszy ciąg [projektu 05](project-05-snake.md). Jeśli logika gry była w nim
oddzielona od wyświetlania, możesz użyć jej ponownie i zmienić tylko widok.

## Zakres funkcjonalny

Gra powinna umożliwiać:

- otwarcie okna z planszą,
- sterowanie strzałkami albo klawiszami `W`, `A`, `S`, `D`,
- automatyczny ruch węża,
- zbieranie jedzenia, wzrost i naliczanie punktów,
- wyświetlanie wyniku i rekordu,
- pauzę,
- coraz szybszy ruch,
- koniec gry po uderzeniu w ścianę albo w siebie,
- rozpoczęcie nowej gry bez zamykania okna.

## Biblioteka raylib

C++ nie ma w bibliotece standardowej okien ani grafiki. Potrzebna jest
biblioteka zewnętrzna. W tym projekcie to [raylib](https://www.raylib.com):
mała, darmowa, działa w systemach Windows, macOS i Linux.

Najmniejszy program z oknem:

```cpp
#include <raylib.h>

int main() {
    InitWindow(640, 480, "Pierwsze okno");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(100, 100, 32, 32, GREEN);
        DrawText("Dziala!", 100, 150, 20, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
```

Nie musisz instalować biblioteki ręcznie. CMake pobierze ją przy pierwszym
budowaniu, jeśli dodasz do `CMakeLists.txt`:

```cmake
include(FetchContent)
FetchContent_Declare(raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz)
FetchContent_MakeAvailable(raylib)

target_link_libraries(snake PRIVATE raylib)
```

Na Linuksie mogą być potrzebne dodatkowe pakiety systemowe. W Ubuntu
i Debianie:

```sh
sudo apt install build-essential cmake libgl1-mesa-dev \
    libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

## Pętla gry

Program z oknem nie czeka na dane tak jak `std::cin`. Około 60 razy na sekundę
powtarza trzy czynności:

1. Sprawdza, które klawisze zostały naciśnięte.
2. Aktualizuje stan gry.
3. Rysuje całą klatkę od nowa.

Wąż nie może jednak ruszać się 60 razy na sekundę. Program sumuje więc czas
kolejnych klatek i wykonuje krok dopiero, gdy uzbiera się go dość:

```cpp
elapsed += GetFrameTime();
if (elapsed >= 0.15F) {
    elapsed = 0.0F;
    game.step();
}
```

Dzięki temu szybkość węża nie zależy od szybkości komputera.

## Wymagania techniczne

Projekt powinien:

- być napisany w C++20,
- budować się przez CMake,
- używać klasy `Game`, która nie korzysta z rayliba,
- używać `enum class` do kierunku i stanu gry,
- używać `std::deque` do segmentów węża,
- używać generatora liczb losowych z biblioteki standardowej
  (zob. lekcja [Przed projektami](przed-projektami.md)),
- mieć testy logiki, które działają bez otwierania okna,
- kompilować się z flagami `-Wall -Wextra -pedantic`.

## Proponowana struktura plików

```text
snake-window/
  CMakeLists.txt
  include/snake/
    game.h
    window_view.h
  src/
    game.cpp
    window_view.cpp
    main.cpp
  tests/
    game_tests.cpp
```

Znaczenie elementów:

- `Game` - reguły gry: ruch, kolizje, jedzenie, punkty,
- `window_view` - rysowanie planszy, węża i komunikatów,
- `main` - okno, klawiatura i pętla gry.

Nagłówek `raylib.h` powinien być dołączony tylko w `window_view.cpp`
i `main.cpp`.

## Model gry

```cpp
enum class Direction {
    Up,
    Down,
    Left,
    Right
};

enum class GameState {
    Running,
    Lost,
    Won
};

class Game {
public:
    Game(int rows, int columns, unsigned int seed);

    void changeDirection(Direction direction);
    void step();

    int score() const;
    GameState state() const;
    Position food() const;
    const std::deque<Position>& body() const;  // głowa jest pierwsza
};
```

## Minimalny wariant zaliczeniowy

Minimalna wersja projektu powinna zawierać:

1. Okno z planszą o wymiarach co najmniej `20x15` pól.
2. Sterowanie w czterech kierunkach.
3. Ruch węża niezależny od liczby klatek na sekundę.
4. Jedzenie na losowym wolnym polu.
5. Wzrost węża i punkty.
6. Koniec gry po kolizji i nową grę po naciśnięciu klawisza.
7. Klasę `Game` bez żadnego kodu graficznego.
8. Testy ruchu i kolizji.
9. Instrukcję budowania przez CMake w `README.md` projektu.

## Rozszerzenia dla chętnych

Możliwe rozszerzenia:

- pauza i rosnąca szybkość,
- zapis rekordu do pliku,
- dźwięki,
- przeszkody i kolejne poziomy,
- przechodzenie przez krawędzie planszy,
- płynny ruch między polami,
- gra dla dwóch osób,
- własne grafiki zamiast prostokątów.

## Kryteria oceny

Projekt jest zaliczony, jeśli:

- buduje się przez CMake według instrukcji,
- kompiluje się bez błędów i ostrzeżeń w twoim kodzie,
- okno się otwiera i poprawnie zamyka,
- wąż porusza się równo i reaguje na klawisze,
- nie można zawrócić w miejscu,
- jedzenie nie pojawia się na wężu,
- kolizje kończą grę,
- logika gry jest oddzielona od rysowania,
- testy logiki przechodzą,
- zawiera instrukcję uruchomienia.

## Scenariusze sprawdzenia

1. Uruchom grę i sprawdź ruch we wszystkich czterech kierunkach.
2. Gdy wąż jedzie w prawo, naciśnij strzałkę w lewo. Nic nie powinno się stać.
3. Gdy wąż jedzie w prawo, naciśnij bardzo szybko górę i lewo. Wąż nie może
   uderzyć sam w siebie.
4. Zbierz jedzenie i sprawdź długość węża oraz wynik.
5. Uderz w każdą z czterech ścian.
6. Zakończ grę i rozpocznij nową bez zamykania okna.
7. Zmień `SetTargetFPS(60)` na `30`. Wąż powinien poruszać się z prawie taką
   samą szybkością.

<!-- ebook:skip -->
## Rozwiązanie

Pełne rozwiązanie z omówieniem, kodem i testami jest w
[ebooku](../README.md#ebook).
<!-- /ebook:skip -->
