# Projekt 16 - Wykresy wydatków w oknie

## Cel projektu

Celem projektu jest program, który wczytuje wydatki z pliku CSV i pokazuje je
na wykresach w oknie graficznym: słupki kategorii, linię miesięcy i podpowiedź
po najechaniu myszą. Projekt ma pokazać, jak oddzielić obliczenia geometrii od
rysowania, jak dobrać czytelną skalę osi i jak obsłużyć mysz.

To połączenie dwóch wcześniejszych projektów. Dane i ich format pochodzą
z [projektu 14](project-14-menedzer-wydatkow.md), a okno i bibliotekę raylib
znasz z [projektu 15](project-15-snake-w-oknie.md). Możesz użyć kodu z obu.

## Zakres funkcjonalny

Program powinien umożliwiać:

- wczytanie pliku CSV podanego w wierszu poleceń,
- wykres słupkowy: suma wydatków w każdej kategorii,
- wykres liniowy: suma wydatków w każdym miesiącu,
- przełączanie wykresów klawiszami `1` i `2`,
- oś pionową z okrągłymi wartościami, np. `0`, `500`, `1000`, `1500`,
- podpowiedź z dokładną kwotą po najechaniu myszą na słupek albo punkt,
- wybór miesiąca dla wykresu kategorii klawiszami strzałek,
- zmianę rozmiaru okna, po której wykres sam się dopasowuje,
- polskie litery w nazwach kategorii,
- czytelny komunikat, gdy pliku nie ma albo jest w nim błąd.

Przykład wywołania:

```sh
./build/wykresy data/wydatki.csv
```

## Format pliku

Taki sam jak w projekcie 14: nagłówek, średnik między kolumnami, data
`RRRR-MM-DD` i kwota z przecinkiem.

```text
data;kategoria;kwota;opis
2026-12-02;mieszkanie;1450,00;czynsz
2026-12-05;jedzenie;341,80;zakupy
2026-12-09;książki;59,90;podręcznik C++
```

Kwoty przechowuj w groszach, w `long long`. Na `float` zamieniaj je dopiero
przy liczeniu pikseli.

## Najpierw geometria, potem rysowanie

Kod, który rysuje, trudno przetestować: trzeba otworzyć okno i oglądać wynik.
Dlatego program dzieli pracę na dwie warstwy:

1. **Układ wykresu** dostaje dane i rozmiar obszaru, a zwraca prostokąty
   słupków, punkty linii i podziałkę osi. Nie zna rayliba.
2. **Widok** dostaje gotowy układ i tylko go rysuje.

Dzięki temu test może sprawdzić, że najwyższy słupek ma wysokość całego
obszaru, a słupek o połowę mniejszej kwoty jest o połowę niższy. Okno nie jest
do tego potrzebne.

## Czytelna skala osi

Jeśli największy wydatek to `1450,00`, oś nie powinna mieć podziałki co
`290,00`. Ludzie czytają łatwiej wartości `500`, `1000`, `1500`. Krok podziałki
wybiera się z liczb 1, 2 i 5 pomnożonych przez potęgę dziesięciu:

```cpp
// Najmniejszy krok 1, 2 albo 5 razy 10^k, nie mniejszy niż raw.
long long niceStep(long long raw)
{
    long long power = 1;
    while (power * 10 <= raw) {
        power *= 10;
    }
    for (long long factor : {1, 2, 5}) {
        if (factor * power >= raw) {
            return factor * power;
        }
    }
    return 10 * power;
}
```

Dla maksimum `145000` groszy i pięciu kresek surowy krok to `29000`. Funkcja
zwraca `50000`, czyli podziałkę co 500 zł.

## Polskie litery w oknie

Domyślna czcionka rayliba ma tylko znaki ASCII. Żeby wyświetlić „książki”,
trzeba wczytać czcionkę TTF i podać jej znaki, których potrzebujesz:

```cpp
int count = 0;
int* codepoints = LoadCodepoints(allLabels.c_str(), &count);
Font font = LoadFontEx(fontPath, 20, codepoints, count);
UnloadCodepoints(codepoints);
```

`allLabels` to wszystkie napisy programu w UTF-8 sklejone w jeden tekst.
Czcionkę możesz wziąć z systemu, np. `C:/Windows/Fonts/arial.ttf`,
`/System/Library/Fonts/Supplemental/Arial.ttf` albo
`/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf`. Jeśli żadnej nie ma,
program powinien użyć domyślnej czcionki zamiast się zamykać.

## Wymagania techniczne

Projekt powinien:

- być napisany w C++20,
- budować się przez CMake,
- wczytywać dane do struktury `Expense` z kwotą w groszach,
- liczyć sumy w `std::map`,
- przekazywać dane do układu wykresu przez `std::span`,
- tworzyć napisy przez `std::format`,
- mieć układ wykresu bez żadnego kodu rayliba,
- dołączać `raylib.h` tylko w widoku i w `main.cpp`,
- mieć testy wczytywania, sum, skali osi i układu, które działają bez okna,
- kompilować się z flagami `-Wall -Wextra -pedantic`.

## Proponowana struktura plików

```text
charts/
  CMakeLists.txt
  include/charts/
    expenses.h
    scale.h
    layout.h
    window_view.h
  src/
    expenses.cpp
    scale.cpp
    layout.cpp
    window_view.cpp
    main.cpp
  tests/
    charts_tests.cpp
  data/
    wydatki.csv
```

Znaczenie elementów:

- `expenses` - wczytanie pliku CSV, kwoty w groszach, sumy,
- `scale` - krok i wartości podziałki osi,
- `layout` - prostokąty słupków, punkty linii, trafienie myszą,
- `window_view` - rysowanie osi, słupków, linii, podpisów i podpowiedzi,
- `main` - okno, klawiatura, mysz i pętla programu.

## Model danych

```cpp
struct Series {
    std::vector<std::string> labels;
    std::vector<long long> values;  // w groszach
};

struct Area {
    float x = 0;
    float y = 0;
    float width = 0;
    float height = 0;
};

struct Bar {
    Area box;
    std::string label;
    long long value = 0;
};

struct Axis {
    long long step = 0;
    std::vector<long long> ticks;  // od 0 do wartości >= maksimum
};

Axis makeAxis(long long maxValue, int wantedTicks);

std::vector<Bar> layoutBars(std::span<const std::string> labels,
                            std::span<const long long> values,
                            const Axis& axis,
                            Area area);

// Indeks słupka pod kursorem albo -1, gdy kursor jest poza słupkami.
int barAt(std::span<const Bar> bars, float mouseX, float mouseY);
```

## Minimalny wariant zaliczeniowy

Minimalna wersja projektu powinna zawierać:

1. Wczytanie pliku CSV z wiersza poleceń i komunikat o błędzie z numerem
   wiersza.
2. Okno z wykresem słupkowym sum w kategoriach.
3. Oś pionową z podziałką 1, 2 albo 5 razy potęga dziesięciu.
4. Podpisy kategorii i kwot.
5. Wykres liniowy miesięcy i przełączanie klawiszami `1` i `2`.
6. Podpowiedź z kwotą po najechaniu myszą na słupek.
7. Układ wykresu bez kodu graficznego.
8. Testy skali osi i układu słupków.
9. Instrukcję budowania przez CMake w `README.md` projektu.

## Rozszerzenia dla chętnych

Możliwe rozszerzenia:

- wykres kołowy udziału kategorii,
- animacja słupków przy zmianie miesiąca,
- kolor kategorii zapisany w pliku i stały między uruchomieniami,
- porównanie dwóch miesięcy obok siebie,
- linia budżetu i wyróżnienie przekroczonych miesięcy,
- zapis wykresu do pliku PNG klawiszem `S`,
- automatyczne odświeżenie po zmianie pliku CSV,
- wybór pliku przez przeciągnięcie go na okno.

## Kryteria oceny

Projekt jest zaliczony, jeśli:

- buduje się przez CMake według instrukcji,
- kompiluje się bez błędów i ostrzeżeń w twoim kodzie,
- wysokości słupków są proporcjonalne do kwot,
- podziałka osi ma okrągłe wartości i obejmuje największą kwotę,
- sumy zgadzają się co do grosza z danymi w pliku,
- podpowiedź pokazuje kwotę słupka, nad którym jest kursor,
- wykres dopasowuje się do nowego rozmiaru okna,
- polskie litery są widoczne albo program jasno informuje, że brak czcionki,
- układ wykresu jest oddzielony od rysowania,
- testy przechodzą.

## Scenariusze sprawdzenia

1. Uruchom program z przykładowym plikiem i porównaj sumy z wynikiem
   menedżera wydatków z projektu 14.
2. Uruchom program bez argumentu i z nazwą pliku, którego nie ma.
3. Zepsuj kwotę w jednym wierszu pliku i sprawdź numer wiersza w komunikacie.
4. Sprawdź podziałkę dla największych kwot `0,50`, `7,00`, `99,99`, `100,00`
   i `1450,00`.
5. Najedź myszą na każdy słupek, a potem między słupki.
6. Zmień rozmiar okna na bardzo wąskie i bardzo szerokie.
7. Wczytaj plik z jedną kategorią i plik bez żadnego wydatku.
8. Przełącz miesiące strzałkami do pierwszego i ostatniego miesiąca w pliku.

<!-- ebook:skip -->
## Rozwiązanie

Pełne rozwiązanie z omówieniem, kodem i testami jest w
[ebooku](../README.md#ebook).
<!-- /ebook:skip -->
