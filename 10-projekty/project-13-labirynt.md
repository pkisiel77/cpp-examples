# Projekt 13 - Najkrótsza droga w labiryncie

## Cel projektu

Celem projektu jest przygotowanie programu, który wczytuje labirynt z pliku,
znajduje drogę do wyjścia i pokazuje w terminalu, jak algorytm jej szuka.
Projekt ma pokazać, czym jest graf, jak działają algorytmy BFS i Dijkstry oraz
po co w bibliotece standardowej są `std::queue` i `std::priority_queue`.

To dobry wybór, jeśli znasz już kontenery STL i klasy, a chcesz napisać
pierwszy algorytm, którego działanie widać na ekranie.

## Zakres funkcjonalny

Program powinien umożliwiać:

- wczytanie labiryntu z pliku tekstowego,
- sprawdzenie, czy plik opisuje poprawny labirynt,
- wyświetlenie labiryntu w terminalu,
- znalezienie drogi o najmniejszej liczbie kroków (BFS),
- znalezienie drogi o najmniejszym koszcie (Dijkstra),
- pokazanie odwiedzonych pól i znalezionej drogi,
- porównanie obu algorytmów,
- czytelną informację, że do wyjścia nie ma drogi.

Labirynt jest zwykłym plikiem tekstowym:

```text
#####################
#S........~~~~.....E#
#.#######.~~~~.####.#
#.#.......~~~~....#.#
#.#.#####.~~~~.##.#.#
#...#.....####....#.#
#.###.###......####.#
#.........###.......#
#####################
```

| Znak | Znaczenie | Koszt wejścia |
| --- | --- | ---: |
| `#` | ściana | nie można wejść |
| `.` | podłoga | 1 |
| `~` | błoto | 5 |
| `S` | start | 1 |
| `E` | wyjście (ang. *exit*) | 1 |

## Labirynt jako graf

Graf składa się z wierzchołków i połączeń między nimi. W labiryncie:

- wierzchołkiem jest każde pole, na które można wejść,
- połączenie istnieje między polami, które stykają się bokiem,
- koszt połączenia to koszt wejścia na następne pole.

Nie musisz tworzyć osobnej klasy grafu. Wystarczy funkcja, która dla podanego
pola zwraca sąsiednie pola bez ścian.

### BFS: najmniej kroków

BFS (ang. *breadth-first search*, przeszukiwanie wszerz) rozchodzi się od
startu jak fala na wodzie. Najpierw odwiedza pola odległe o 1 krok, potem
o 2 kroki i tak dalej.

Dla takiego labiryntu:

```text
S..#
.#..
...E
```

liczba kroków od startu do każdego pola wynosi:

```text
0 1 2 #
1 # 3 4
2 3 4 5
```

Wyjście jest odległe o 5 kroków. Pola czekające na odwiedzenie trzyma
`std::queue`: pierwsze dodane pole jest też pierwsze odwiedzone. Dlatego BFS
zawsze dociera do wyjścia najkrótszą drogą.

1. Włóż start do kolejki i oznacz go jako odkryty.
2. Wyjmij pole z początku kolejki.
3. Jeśli to wyjście, zakończ szukanie.
4. Każdego nieodkrytego sąsiada oznacz, zapamiętaj jego poprzednika i włóż do
   kolejki.
5. Wróć do punktu 2. Jeśli kolejka jest pusta, drogi nie ma.

### Dijkstra: najmniejszy koszt

BFS liczy kroki i nie zwraca uwagi na błoto. W tym labiryncie:

```text
S~~E
....
```

| Algorytm | Droga | Kroki | Koszt |
| --- | --- | ---: | ---: |
| BFS | prosto przez błoto | 3 | 5 + 5 + 1 = 11 |
| Dijkstra | dołem, po podłodze | 5 | 1 + 1 + 1 + 1 + 1 = 5 |

Algorytm Dijkstry jako następne wybiera zawsze pole o najmniejszym koszcie
dojścia. Potrzebuje więc `std::priority_queue`. Domyślnie na jej górze jest
element największy, dlatego kolejność trzeba odwrócić przez `std::greater`:

```cpp
using Entry = std::pair<int, int>;  // koszt dojścia, numer pola

std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> toVisit;
```

### Odtworzenie drogi

Algorytm nie przechowuje całych dróg. Dla każdego pola zapamiętuje tylko
poprzednika, czyli pole, z którego przyszedł. Gdy dotrze do wyjścia, idzie po
poprzednikach z powrotem do startu i odwraca wynik przez `std::reverse`.

## Wymagania techniczne

Projekt powinien:

- być napisany w C++20,
- używać klasy `Maze` do przechowywania labiryntu,
- używać `enum class` do rodzaju pola,
- używać `std::queue` w BFS i `std::priority_queue` w algorytmie Dijkstry,
- oddzielać algorytmy od wyświetlania: funkcja szukająca drogi niczego nie
  wypisuje,
- zgłaszać błędy w pliku z labiryntem wyjątkiem,
- rozdzielać deklaracje i implementacje na pliki `.h` i `.cpp`,
- kompilować się z flagami `-Wall -Wextra -pedantic`.

## Proponowana struktura plików

```text
maze/
  include/maze/
    maze.h
    path_finder.h
    console_view.h
  src/
    maze.cpp
    path_finder.cpp
    console_view.cpp
    main.cpp
  tests/
    maze_tests.cpp
  data/
    labirynt.txt
    bloto.txt
    bez-wyjscia.txt
  build.sh
```

Znaczenie elementów:

- `Maze` - pola, start, wyjście, sąsiedzi i koszt wejścia,
- `path_finder` - algorytmy BFS i Dijkstry,
- `console_view` - rysowanie labiryntu i animacja,
- `main` - menu i komunikacja z użytkownikiem.

## Model danych

```cpp
enum class Tile {
    Wall,
    Floor,
    Mud
};

struct Position {
    int row = 0;
    int column = 0;
};

struct SearchResult {
    bool found = false;
    std::vector<Position> path;     // od startu do wyjścia, razem z nimi
    std::vector<Position> visited;  // pola w kolejności odwiedzania
    int cost = 0;                   // suma kosztów wejścia na pola drogi

    int steps() const;
};

SearchResult findPathBfs(const Maze& maze);
SearchResult findPathDijkstra(const Maze& maze);
```

Najważniejszy jest tu `SearchResult`. Algorytm zapisuje w nim kolejność
odwiedzania pól, a widok odtwarza ją później jako animację. Dzięki temu
algorytm można testować bez terminala, a widok wymienić, np. na okno graficzne.

## Minimalny wariant zaliczeniowy

Minimalna wersja projektu powinna zawierać:

1. Wczytanie labiryntu z pliku.
2. Błąd, gdy brakuje pliku, startu albo wyjścia.
3. Wyświetlenie labiryntu.
4. Algorytm BFS.
5. Zaznaczenie znalezionej drogi znakiem `*`.
6. Liczbę kroków i liczbę odwiedzonych pól.
7. Komunikat, gdy drogi nie ma.
8. Co najmniej trzy labirynty testowe, w tym jeden bez drogi.
9. Instrukcję kompilacji i uruchomienia w `README.md` projektu.

## Rozszerzenia dla chętnych

Możliwe rozszerzenia:

- błoto i algorytm Dijkstry,
- menu i porównanie algorytmów,
- kolory ANSI,
- animacja krok po kroku,
- algorytm A*, który najpierw sprawdza pola bliżej wyjścia,
- losowe generowanie labiryntu,
- ruch na ukos,
- zapis rozwiązania do pliku,
- okno graficzne zamiast terminala.

## Przykładowy wynik

Tak wygląda wynik BFS i algorytmu Dijkstry dla labiryntu z błotem. Znak `o`
oznacza pole odwiedzone, a `*` znalezioną drogę:

```text
#####################        #####################
#S*****************E#        #S********oooo*****E#
#o#######oooooo####.#        #o#######*oooo*####.#
#o#oooooooooooooo.#.#        #o#oooooo*oooo*ooo#.#
#o#o#####oooooo##.#.#        #o#o#####*oooo*##o#o#
#ooo#ooooo####o...#.#        #ooo#oooo*####*ooo#o#
#o###o###ooooo.####.#        #o###o###******####o#
#ooooooooo###.......#        #ooooooooo###ooooooo#
#####################        #####################

BFS: kroki 18, koszt 34      Dijkstra: kroki 28, koszt 28
```

## Kryteria oceny

Projekt jest zaliczony, jeśli:

- kompiluje się bez błędów i ostrzeżeń,
- poprawnie wczytuje i wyświetla labirynt,
- odrzuca niepoprawny plik z czytelnym komunikatem,
- znajduje drogę o najmniejszej liczbie kroków,
- znaleziona droga nie przechodzi przez ściany,
- kończy działanie także wtedy, gdy drogi nie ma,
- algorytm jest oddzielony od wyświetlania,
- kod jest podzielony na moduły,
- zawiera instrukcję uruchomienia,
- zawiera testy albo opis ręcznych scenariuszy sprawdzenia.

## Scenariusze sprawdzenia

1. Wczytaj labirynt `3x4` z tego opisu i sprawdź, czy droga ma 5 kroków.
2. Wczytaj labirynt bez drogi do wyjścia i sprawdź komunikat.
3. Podaj nazwę pliku, który nie istnieje.
4. Usuń z pliku znak `S` i sprawdź komunikat o błędzie.
5. Skróć jeden wiersz labiryntu i sprawdź komunikat o błędzie.
6. Porównaj BFS i algorytm Dijkstry w labiryncie z błotem.
7. Zamień błoto na podłogę i sprawdź, czy oba algorytmy dają ten sam koszt.
8. Ustaw start tuż obok wyjścia i sprawdź, czy droga ma 1 krok.

<!-- ebook:skip -->
## Rozwiązanie

Pełne rozwiązanie z omówieniem, kodem i testami jest w
[ebooku](../README.md#ebook).
<!-- /ebook:skip -->
