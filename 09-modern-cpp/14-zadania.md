# 14 - Zadania

## Cel zestawu zadań

Ten rozdział zbiera zadania do segmentu [09 - Modern C++](README.md). Zadania
sprawdzają konstrukcje od C++11 do C++20, lambdy, silniejsze typy, semantykę
przenoszenia, przestrzenie nazw, organizację kodu oraz podstawy
wielowątkowości.

## Zasady wykonania

Każde zadanie powinno być zapisane w osobnym pliku `.cpp` albo osobnym katalogu,
jeśli wymaga kilku plików. Program powinien kompilować się bez błędów i
ostrzeżeń.

Przykład kompilacji:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic nazwa_pliku.cpp -o program
./program
```

Dla zadań z wątkami użyj dodatkowo `-pthread`, jeśli wymaga tego system.

## Wymagania jakościowe

W zadaniach z tego segmentu zwracaj uwagę na:

- kompilację z flagami `-std=c++20 -Wall -Wextra -pedantic`,
- używanie `auto` tylko wtedy, gdy nie ukrywa znaczenia kodu,
- `enum class` zamiast luźnych liczb lub napisów opisujących stan,
- lambdy krótkie i czytelne, a dłuższą logikę przeniesioną do funkcji,
- wywołanie `join` dla każdego uruchomionego wątku,
- brak współdzielonych danych bez ochrony, jeśli używasz kilku wątków.

## Poziom 1 - Podstawy modern C++

### Zadanie 1. Inicjalizacja klamrowa

Utwórz zmienne typu `int`, `double`, `std::string` oraz `std::vector<int>` z
użyciem inicjalizacji klamrowej. Wypisz ich wartości.

Wymagania:

- dołącz potrzebne nagłówki,
- pokaż inicjalizację pustego i niepustego wektora,
- w komentarzu zapisz, dlaczego inicjalizacja klamrowa jest czytelna.

### Zadanie 2. `auto` w praktyce

Utwórz wektor napisów i przejdź po nim pętlą zakresową z `const auto&`.
Następnie zapisz iterator z `begin()` do zmiennej z `auto`.

Wymagania:

- użyj `const auto&` przy wypisywaniu napisów,
- nie używaj `auto`, jeśli typ prosty jest bardziej czytelny, np. przy `int licznik`.

### Zadanie 3. `nullptr`

Utwórz strukturę `Student` oraz funkcję zwracającą wskaźnik do najlepszego
studenta albo `nullptr`, jeśli lista jest pusta.

Dodaj drugą funkcję, która szuka studenta po imieniu i zwraca wskaźnik do
niego albo `nullptr`, jeśli takiego studenta nie ma.

Scenariusze sprawdzenia:

- pusta lista zwraca `nullptr`,
- lista z kilkoma studentami zwraca studenta z najwyższą liczbą punktów,
- szukanie nieznanego imienia zwraca `nullptr`, a program wypisuje czytelny
  komunikat zamiast odwoływać się do pustego wskaźnika.

### Zadanie 4. Pętla zakresowa

Przepisz program z klasyczną pętlą indeksową na pętlę zakresową. Zapisz w
komentarzu, która wersja jest czytelniejsza i dlaczego.

```cpp
#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::vector<std::string> cities = {"Krakow", "Gdansk", "Wroclaw"};
    std::vector<int> temperatures = {3, -1, 5};

    for (std::size_t i = 0; i < cities.size(); i++)
    {
        std::cout << cities[i] << std::endl;
    }

    int sum = 0;
    for (std::size_t i = 0; i < temperatures.size(); i++)
    {
        sum += temperatures[i];
    }
    std::cout << "Suma temperatur: " << sum << std::endl;

    for (std::size_t i = 0; i < cities.size(); i++)
    {
        std::cout << i + 1 << ". " << cities[i] << ": " << temperatures[i] << std::endl;
    }

    return 0;
}
```

Zastanów się, czy wszystkie trzy pętle warto przepisać. Trzecia korzysta
z indeksu w dwóch wektorach naraz.

Nie używaj pętli zakresowej, jeśli potrzebujesz modyfikować indeks. W komentarzu
opisz tę różnicę.

### Zadanie 5. Structured bindings

Utwórz `std::pair<std::string, int>` z nazwą i wynikiem. Rozpakuj parę przez
structured bindings i wypisz wynik.

Przykład wyniku:

```text
Anna: 82
```

## Poziom 2 - Lambdy i algorytmy

### Zadanie 6. Sortowanie przez lambdę

Utwórz wektor struktur `Product` z polami `name` i `price`. Posortuj produkty
rosnąco według ceny za pomocą `std::sort` i lambdy.

Wymagania:

- lambda powinna przyjmować argumenty przez `const Product&`,
- po sortowaniu wypisz produkty, aby pokazać kolejność.

### Zadanie 7. Filtrowanie z progiem

Utwórz zmienną `minimumPrice` i skopiuj do nowego wektora tylko produkty droższe
lub równe tej wartości. Użyj `std::copy_if` i przechwycenia przez wartość.

Scenariusz sprawdzenia:

```text
minimumPrice = 100
Produkty: 80, 100, 150
Wynik: 100, 150
```

### Zadanie 8. Liczenie elementów

Policz produkty tańsze niż `100` za pomocą `std::count_if`.

Wynik wypisz jako pełne zdanie. Dla produktów z zadania 7 (80, 100, 150)
program powinien wypisać `Produkty tansze niz 100: 1`.

### Zadanie 9. `find_if`

Znajdź pierwszy produkt o podanej nazwie. Pamiętaj o sprawdzeniu wyniku przed
dereferencją iteratora.

Sprawdź przypadek znaleziony i nieznaleziony.

### Zadanie 10. Lambda czy funkcja

Przepisz jeden warunek z lambdy na osobną funkcję. Porównaj czytelność obu wersji
w komentarzu.

Jeśli warunek ma więcej niż jedną instrukcję albo jest używany w kilku miejscach,
preferuj osobną funkcję.

## Poziom 3 - Silniejsze typy i API

### Zadanie 11. `enum class`

Utwórz `enum class OrderStatus` z wartościami:

- `New`,
- `Paid`,
- `Sent`,
- `Cancelled`.

Dodaj funkcję `statusToText`.

Wymagania:

- w `switch` obsłuż wszystkie wartości `OrderStatus`,
- nie używaj gołych liczb do reprezentowania statusu.

### Zadanie 12. Aliasy typów

Dodaj aliasy:

```cpp
using OrderId = std::string;
using Money = double;
```

Użyj ich w strukturze `Order`.

W komentarzu zapisz, czy alias zwiększył czytelność pól struktury.

### Zadanie 13. `override`

Utwórz klasę bazową `Printer` z metodą wirtualną `print`. Następnie utwórz
klasy `ConsolePrinter` i `SilentPrinter`, które nadpisują tę metodę z użyciem
`override`.

Wymagania:

- destruktor klasy bazowej powinien być wirtualny,
- pokaż wywołanie przez referencję albo wskaźnik do klasy bazowej.

### Zadanie 14. `= delete`

Utwórz klasę `Logger`, której nie da się kopiować. Użyj `= delete` dla
konstruktora kopiującego i operatora przypisania.

W komentarzu pokaż przykład linii, która nie powinna się kompilować, ale nie
zostawiaj jej aktywnej w kodzie.

### Zadanie 15. `= default`

Dodaj do klasy `Config` jawny konstruktor domyślny przez `= default`. Zapisz w
komentarzu, po co taki zapis może być czytelny.

Dodaj co najmniej jedno pole z wartością domyślną.

## Poziom 4 - Przenoszenie i organizacja kodu

### Zadanie 16. Kopiowanie i przenoszenie

Utwórz klasę `Buffer`, która przechowuje `std::vector<int>`. Dodaj konstruktor
kopiujący i przenoszący, które wypisują odpowiedni komunikat.

Wymagania:

- konstruktor przenoszący powinien używać `std::move`,
- dołącz `<utility>`.

### Zadanie 17. `std::move`

Utwórz obiekt `Buffer`, skopiuj go do drugiego obiektu, a następnie przenieś do
trzeciego przez `std::move`.

Wynik programu powinien pokazać komunikat dla kopiowania i komunikat dla
przenoszenia.

### Zadanie 18. Stan po przeniesieniu

Po przeniesieniu wypisz rozmiar obiektu źródłowego i docelowego. Zapisz w
komentarzu, dlaczego nie należy zakładać konkretnej zawartości obiektu po
przeniesieniu.

Wymaganie: obiekt po przeniesieniu jest w stanie poprawnym, ale nieokreślonym
(*valid but unspecified*). Możesz go zniszczyć albo przypisać mu nową wartość,
ale nie pisz kodu zależnego od jego konkretnej zawartości.

### Zadanie 19. Przestrzeń nazw

Utwórz przestrzenie nazw `school::grades` i `school::attendance`. W każdej
umieść funkcję `printReport` o tej samej nazwie: jedna wypisuje średnią ocen,
druga liczbę nieobecności. Wywołaj obie przez operator `::`.

Następnie w osobnej funkcji użyj deklaracji `using` dla jednej z nich
i wywołaj ją bez kwalifikacji. W komentarzu wyjaśnij, dlaczego
`using namespace` dla obu przestrzeni naraz sprawiłoby kłopot.

### Zadanie 20. Podział na pliki

Utwórz mały moduł logiczny `tasks` z plikami:

- `task.h`,
- `task.cpp`,
- `main.cpp`.

Moduł ma strukturę `Task` z tytułem i informacją, czy zadanie jest wykonane,
oraz funkcję, która zwraca opis zadania, np. `[x] Napisac testy` albo
`[ ] Poprawic README`. Umieść je w przestrzeni nazw `app::tasks`.

W komentarzu wyjaśnij różnicę między takim modułem logicznym a modułem C++20.

Wymagania:

- `task.h` ma zawierać deklaracje i ochronę przed wielokrotnym dołączeniem,
- `task.cpp` ma zawierać implementację,
- `main.cpp` ma korzystać z interfejsu z nagłówka.

## Poziom 5 - Wątki i mini-projekty

### Zadanie 21. Pierwszy wątek

Utwórz funkcję `work`, która wypisuje komunikat. Uruchom ją w `std::thread` i
zakończ program przez `join`.

Wymagania:

- dołącz `<thread>`,
- wywołaj `join` dokładnie raz dla uruchomionego wątku.

### Zadanie 22. Dwa wątki

Uruchom dwa wątki, które wykonują tę samą funkcję z różnymi nazwami zadań.
Zaobserwuj, że kolejność komunikatów może się zmieniać.

W komentarzu zapisz, dlaczego nie należy zakładać stałej kolejności wypisywania.

### Zadanie 23. Bezpieczny licznik

Utwórz klasę `SafeStats` z `std::mutex`, która zbiera liczby dodawane
z kilku wątków. Metoda `add(int value)` zwiększa jednocześnie liczbę
dodanych wartości i ich sumę. Metody `getCount` i `getSum` zwracają wyniki.
Uruchom trzy wątki, z których każdy dodaje liczby od 1 do 100.

Wymagania:

- użyj `std::lock_guard<std::mutex>`,
- obie zmiany w `add` mają być chronione tym samym zamknięciem mutexu,
- wszystkie wątki muszą zostać zakończone przez `join`,
- wynik końcowy: 300 wartości o sumie 15150.

W komentarzu wyjaśnij, czym ta klasa różni się od licznika `SafeCounter`
z przykładu `thread_basics.cpp` i dlaczego dwa pola wymagają jednego
wspólnego zamknięcia.

### Zadanie 24. Mini-projekt: monitor zadań

Przygotuj mini-projekt `task-monitor`, który:

- przechowuje listę zadań,
- używa `enum class` dla statusu zadania,
- sortuje zadania lambdą,
- ma przestrzeń nazw `app::tasks`,
- uruchamia dwa wątki zwiększające licznik wykonanych operacji,
- kompiluje się przez prostą komendę albo skrypt `build.sh`.

## Poziom 6 - Nowości C++20

### Zadanie 25. Paragon

Utwórz wektor struktur `Item` z polami `name`, `price` i `count`. Wypisz paragon
za pomocą `std::format`.

Przykład wyniku:

```text
Chleb          5.50 x  2     11.00
Kawa          34.90 x  1     34.90
Razem                        45.90
```

Wymagania:

- ceny mają dwa miejsca po przecinku,
- kolumny są wyrównane,
- nie używaj `std::setw` ani `std::setprecision`.

### Zadanie 26. Statystyki dla dowolnych danych

Napisz funkcje `minValue`, `maxValue` i `average`, które przyjmują
`std::span<const int>`. Wywołaj je dla tablicy i dla wektora.

Wymagania:

- ustal i opisz zachowanie dla pustych danych,
- policz też średnią trzech pierwszych elementów bez kopiowania.

### Zadanie 27. Potok na produktach

Dla wektora produktów z zadania 6 wypisz nazwy trzech najtańszych produktów,
które kosztują co najmniej 50.

Wymagania:

- sortowanie przez `std::ranges::sort` z projekcją,
- filtrowanie, ograniczenie liczby elementów i wybór nazwy w jednym potoku.

Scenariusz sprawdzenia:

```text
Ceny: 30, 50, 80, 100, 150
Wynik: produkty o cenach 50, 80, 100
```

### Zadanie 28. Daty

Utwórz strukturę `Date` z domyślnym operatorem `<=>`. Posortuj kilka dat
i znajdź najwcześniejszą.

Scenariusz sprawdzenia: `2026-02-10` jest wcześniejsza niż `2026-11-01`,
a późniejsza niż `2025-12-31`.

### Zadanie 29. Tabela wyników

Utwórz strukturę `Score` z polami `player`, `points` i `seconds` (czas
gry w sekundach). Napisz operator `<=>`, który ustawia wyniki według trzech
reguł:

1. więcej punktów jest wyżej,
2. przy tej samej liczbie punktów wyżej jest krótszy czas,
3. przy pełnym remisie gracze stoją alfabetycznie.

Wymagania:

- dodaj też `operator==`,
- użyj `std::ranges::sort` bez lambdy,
- dane sprawdzające mają zawierać dwa wyniki z tą samą liczbą punktów
  i różnym czasem oraz dwa wyniki z tymi samymi punktami i czasem.

W komentarzu wyjaśnij, dlaczego przy punktach kolejność porównania jest
odwrócona, a przy czasie nie.

### Zadanie 30. Suma tylko dla liczb

Napisz szablon `sum`, który przyjmuje wektor dowolnych liczb, ale nie przyjmuje
wektora tekstów ani wektora `bool` i `char`. Typy `bool` i `char` są dla
kompilatora typami całkowitymi, ale suma wartości logicznych albo znaków
rzadko ma sens.

Wymagania:

- napisz własny concept, który łączy gotowe concepty z nagłówka `<concepts>`,
- dodaj `static_assert` pokazujące, że `int` i `double` spełniają wymaganie,
  a `std::string`, `bool` i `char` nie,
- w komentarzu zapisz komunikat kompilatora dla wywołania z wektorem `bool`.

### Zadanie 31. Mini-projekt: ranking

Przygotuj program `ranking`, który:

- przechowuje wyniki graczy z zadania 29,
- wypisuje trzech najlepszych graczy w tabeli z `std::format`,
- wypisuje nazwy graczy z wynikiem powyżej średniej,
- liczy średnią w funkcji przyjmującej `std::span<const int>`.

Podpowiedź: `std::span` pokazuje ciągły blok elementów jednego typu. Punkty
leżą w strukturach `Score` obok nazw graczy, więc nie da się utworzyć z nich
`std::span<const int>` bezpośrednio. Najpierw skopiuj punkty do
`std::vector<int>`, np. przez `std::ranges::copy` z widokiem
`std::views::transform` i `std::back_inserter` (lekcja
[11-ranges-i-widoki.md](11-ranges-i-widoki.md)).

<!-- ebook:skip -->
Rozwiązania zadań 25-31 z omówieniem są w [ebooku](../README.md#ebook).
<!-- /ebook:skip -->

## Wariant minimum

Do zaliczenia segmentu wykonaj co najmniej:

1. Zadanie 1 albo 2.
2. Zadanie 3 albo 5.
3. Zadanie 6 albo 7.
4. Zadanie 11 albo 13.
5. Zadanie 16 albo 17.
6. Zadanie 19 albo 20.
7. Zadanie 21 albo 23.
8. Zadanie 25 albo 27.
9. Zadanie 28 albo 30.

Zadania 24 i 31 są mini-projektami rozszerzonymi. Możesz je robić po wykonaniu
wariantu minimum.

## Mini-sprawdzian segmentu

Napisz program `order-monitor`, który:

- używa `enum class OrderStatus`,
- przechowuje zamówienia w `std::vector`,
- filtruje zamówienia lambdą przez `std::copy_if`,
- sortuje zamówienia po wartości przez `std::sort`,
- używa aliasów `OrderId` i `Money`,
- ma przestrzeń nazw `app::orders`,
- uruchamia dwa wątki, z których każdy 1000 razy zwiększa bezpieczny licznik
  przetworzonych operacji (razem 2 × 1000 = 2000).

Dane do sprawdzenia (możesz je wpisać w `main`):

| Id | Wartość | Status |
|---|---|---|
| ORD-1 | 120 | Paid |
| ORD-2 | 80 | New |
| ORD-3 | 300 | Paid |
| ORD-4 | 150 | Sent |

Scenariusz sprawdzenia:

```text
Zamowienia o statusie Paid: 2
Najdrozsze zamowienie: ORD-3
Przetworzone operacje: 2000
```

## Kryteria zaliczenia segmentu

Student zalicza segment, jeśli potrafi samodzielnie:

- użyć `auto`, `nullptr` i inicjalizacji klamrowej,
- napisać lambdę i użyć jej z algorytmem STL,
- przechwycić zmienną w lambdzie,
- zdefiniować `enum class`,
- użyć aliasu typu przez `using`,
- zastosować `override`, `= default` i `= delete`,
- wyjaśnić różnicę między kopiowaniem i przenoszeniem,
- użyć `std::move`,
- zorganizować kod w przestrzeni nazw,
- rozdzielić mały moduł logiczny na `.h` i `.cpp`,
- utworzyć `std::thread`, wywołać `join` i ochronić wspólne dane przez `std::mutex`,
- sformatować tekst przez `std::format`,
- napisać funkcję przyjmującą `std::span`,
- użyć algorytmu `std::ranges` z projekcją i prostego potoku,
- dodać do struktury domyślne porównania,
- ograniczyć szablon za pomocą concept.

## Checklista oddania

Przed oddaniem rozwiązań sprawdź:

- [ ] Każde zadanie jest w osobnym pliku `.cpp` albo osobnym katalogu projektu.
- [ ] Programy kompilują się z `-Wall -Wextra -pedantic`.
- [ ] `auto` poprawia czytelność zamiast ją ukrywać.
- [ ] Lambdy są krótkie, a dłuższa logika jest w funkcjach.
- [ ] `enum class` zastępuje luźne liczby albo napisy statusów.
- [ ] Po `std::move` kod nie zakłada konkretnej zawartości obiektu źródłowego.
- [ ] Każdy uruchomiony wątek ma `join`.
- [ ] Wspólne dane używane przez wątki są chronione przez `std::mutex`.
- [ ] Widoki i `std::span` nie są używane po zniknięciu danych.

## Archiwum

Oryginalne materiały źródłowe tego segmentu są zachowane w katalogu [archive](archive).
