# Interaktywny terminal: ncurses

## Cel lekcji

Celem lekcji jest poznanie biblioteki ncurses, która pozwala pisać
w terminalu programy reagujące na pojedyncze klawisze: gry, edytory czy
podglądy danych na żywo. Po lekcji będziesz umieć odczytać klawisz bez
czekania na Enter, napisać pętlę, która działa także wtedy, gdy nikt nic nie
naciska, rysować tekst w dowolnym miejscu ekranu i bezpiecznie przywrócić
terminal po zakończeniu programu.

Lekcja przygotowuje do gier w terminalu:
[Tetris](project-04-tetris.md), [Snake](project-05-snake.md)
i [Pac-Man](project-06-pacman.md).

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- pętle i instrukcję `switch`,
- klasy, konstruktory i destruktory,
- RAII z segmentu
  [o wskaźnikach i pamięci](../04-wskazniki-referencje-pamiec/README.md),
- kompilację z dodatkową biblioteką (opcja `-l`).

## Krótka teoria

### Dlaczego `std::cin` nie wystarcza

`std::cin` czeka, aż użytkownik wpisze cały wiersz i naciśnie Enter. Do menu
czy kalkulatora to wystarczy, ale w grze wąż ma jechać dalej, gdy gracz nic
nie robi, a skręcić od razu po naciśnięciu strzałki. Do tego potrzebne są
trzy rzeczy, których standardowa biblioteka C++ nie daje:

- odczyt pojedynczego klawisza bez Entera,
- odczyt z limitem czasu: „poczekaj na klawisz najwyżej 100 ms”,
- pisanie w dowolnym miejscu ekranu, bez przewijania.

Daje je biblioteka **ncurses**. Działa na macOS i Linuksie. W Windows
używa się biblioteki **PDCurses** z tymi samymi funkcjami.

### Włączenie i wyłączenie trybu ncurses

Program przełącza terminal w tryb ncurses funkcją `initscr()`, a na końcu
przywraca go funkcją `endwin()`. Zaraz po `initscr()` zwykle ustawia się
tryb klawiatury:

```cpp
#include <curses.h>

initscr();             // przejmij ekran terminala
cbreak();              // klawisze od razu, bez czekania na Enter
noecho();              // nie wypisuj naciskanych klawiszy
keypad(stdscr, TRUE);  // strzałki jako KEY_UP, KEY_DOWN...
curs_set(0);           // ukryj kursor
// ...
endwin();              // przywróć zwykły terminal
```

Bez `keypad` strzałka dociera do programu jako kilka znaków, np. `ESC`, `[`,
`A`. Z `keypad` jest jednym kodem `KEY_UP`.

### Klawisz z limitem czasu

Funkcja `getch()` zwraca kod naciśniętego klawisza. Domyślnie czeka bez
końca. Po wywołaniu `timeout(100)` czeka najwyżej 100 ms, a gdy nikt nic nie
nacisnął, zwraca stałą `ERR`:

```cpp
timeout(100);
while (true) {
    const int key = getch();
    if (key == ERR) {
        // nic nie naciśnięto: tu można przesunąć węża o krok
        continue;
    }
    if (key == KEY_LEFT) {
        // reakcja na strzałkę w lewo
    }
}
```

Uwaga: każdy naciśnięty klawisz kończy czekanie wcześniej. Jeśli gra
przesuwa węża w każdym obiegu pętli, szybkie naciskanie klawiszy przyspiesza
grę. Ruch w grze trzeba więc odmierzać zegarem (`std::chrono::steady_clock`),
a nie liczbą obiegów.

### Rysowanie i odświeżanie ekranu

Funkcja `mvaddstr(wiersz, kolumna, tekst)` pisze tekst w podanym miejscu,
a `mvaddch` pojedynczy znak. Wiersze i kolumny liczy się od zera, od lewego
górnego rogu. Wymiary terminala są w zmiennych `LINES` i `COLS`.

Te funkcje nie piszą jednak od razu na ekran. Zmieniają **bufor ekranu**,
czyli kopię ekranu w pamięci programu. Dopiero `refresh()` porównuje bufor
z tym, co widać w terminalu, i wysyła tylko różnice.

Dzięki temu najprostszy sposób rysowania działa szybko i bez migotania:
w każdym obiegu pętli wyczyść bufor przez `erase()`, narysuj cały ekran od
nowa i wywołaj `refresh()`. Do terminala trafi tylko to, co się zmieniło.

### Kolory

Kolory ustawia się parami: kolor tekstu i kolor tła. Parę tworzy się raz,
a potem włącza przed pisaniem:

```cpp
if (has_colors()) {
    start_color();
    init_pair(1, COLOR_YELLOW, COLOR_BLACK);  // para numer 1
}
attron(COLOR_PAIR(1));
mvaddch(5, 10, '@');
attroff(COLOR_PAIR(1));
```

Dostępne kolory to `COLOR_BLACK`, `COLOR_RED`, `COLOR_GREEN`,
`COLOR_YELLOW`, `COLOR_BLUE`, `COLOR_MAGENTA`, `COLOR_CYAN`
i `COLOR_WHITE`. Para numer 0 jest zarezerwowana na kolory domyślne.

### `endwin()` zawsze, czyli RAII

Jeśli program skończy się bez `endwin()`, na przykład przez wyjątek, terminal
zostaje w trybie ncurses: nie widać wpisywanego tekstu, a Enter nie działa
jak zwykle. Pomaga wtedy polecenie `reset` wpisane na ślepo.

Lepiej do tego nie dopuścić. Klasa, która włącza tryb w konstruktorze
i wyłącza go w destruktorze, gwarantuje `endwin()` przy każdym wyjściu
z programu:

```cpp
class CursesSession {
public:
    CursesSession() {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
    }
    ~CursesSession() {
        endwin();
    }
    CursesSession(const CursesSession&) = delete;
    CursesSession& operator=(const CursesSession&) = delete;
};
```

Kopiowanie jest zablokowane, bo dwie kopie wywołałyby `endwin()` dwa razy.

## Instalacja

- **macOS:** ncurses jest częścią systemu (narzędzia Xcode).
- **Ubuntu i Debian:** `sudo apt install libncurses-dev`.
- **Windows:** zainstaluj PDCurses, np. przez
  [vcpkg](https://vcpkg.io): `vcpkg install pdcurses`. W kodzie nic się nie
  zmienia, nagłówek to nadal `curses.h`. Możesz też pracować w WSL według
  instrukcji dla Ubuntu.

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/ncurses_keys.cpp`](examples/ncurses_keys.cpp). Znak `@` porusza
się strzałkami, a licznik obiegów pętli rośnie także wtedy, gdy nic nie
naciskasz. To widoczny efekt działania `timeout(100)`.

Kompilacja i uruchomienie (macOS, Linux):

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
  examples/ncurses_keys.cpp -lncurses -o ncurses_keys
./ncurses_keys
```

Opcja `-lncurses` dołącza bibliotekę i musi stać po nazwie pliku źródłowego.
Z PDCurses w Windows zamiast niej użyj biblioteki `pdcurses`.

## Typowe błędy

- Brak `-lncurses` przy kompilacji. Linker zgłasza wtedy brak funkcji
  `initscr`, `getch` i innych.
- Brak `refresh()`. Program działa, ale na ekranie nic się nie zmienia.
- Brak `keypad(stdscr, TRUE)`. Strzałki docierają jako kilka dziwnych
  znaków.
- Używanie `std::cout` w trybie ncurses. Tekst pojawia się w przypadkowych
  miejscach. Pisz przez `mvaddstr` i `mvprintw`.
- Brak `endwin()` przy wyjściu z programu, szczególnie przez wyjątek albo
  `return` w środku pętli.
- Krok gry w każdym obiegu pętli z `timeout`. Szybkie naciskanie klawiszy
  przyspiesza wtedy grę.

## Zadania do wykonania

1. Skompiluj i uruchom przykład. Sprawdź, co się dzieje z licznikiem
   obiegów, gdy trzymasz wciśniętą strzałkę.
2. Zmień `timeout(100)` na `timeout(-1)`. Co się dzieje z licznikiem, gdy
   nic nie naciskasz? Dlaczego?
3. Zablokuj wyjście `@` poza ramkę narysowaną znakami `#` wokół ekranu.
4. Dodaj klawisz `c`, który zmienia kolor `@` na następny z listy kolorów.
5. Niech `@` porusza się sam w ostatnio wybranym kierunku o jedno pole co
   200 ms. Odmierzaj czas przez `std::chrono::steady_clock`, a nie liczbą
   obiegów pętli. To początek gry Snake.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- skompilować program z biblioteką ncurses,
- odczytać klawisz bez Entera i rozpoznać strzałki,
- napisać pętlę z `timeout`, która działa bez naciskania klawiszy,
- wyjaśnić, po co jest `refresh()` i bufor ekranu,
- zapewnić wywołanie `endwin()` przez RAII.

## Co dalej

ncurses ma znacznie więcej możliwości: osobne okna i panele, menu,
formularze, obsługę myszy, polskie litery (wersja `ncursesw`) i reagowanie
na zmianę rozmiaru terminala. Te tematy wykraczają poza kurs. Na początek,
do gier w terminalu, wystarczy to, co jest w tej lekcji.
