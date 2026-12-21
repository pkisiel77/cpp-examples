# Projekt 14 - Menedżer wydatków

## Cel projektu

Celem projektu jest przygotowanie programu, który zapisuje wydatki w pliku CSV,
liczy sumy i rysuje w terminalu wykresy słupkowe. Projekt ma pokazać pracę
z plikami, walidację danych, grupowanie w `std::map` oraz testy.

To dobry wybór, jeśli chcesz napisać program, z którego naprawdę możesz
korzystać na co dzień.

## Zakres funkcjonalny

Program powinien umożliwiać:

- dodanie wydatku: data, kategoria, kwota i opis,
- wyświetlenie listy wydatków w tabeli,
- usunięcie wydatku,
- wybór miesiąca, który chcesz oglądać,
- sumę wydatków w każdej kategorii,
- sumę wydatków w każdym miesiącu,
- wykres słupkowy w terminalu,
- zapis do pliku i odczyt przy następnym uruchomieniu,
- obsługę błędnych danych bez zamykania programu.

Przykładowy wykres:

```text
mieszkanie  ######################################## 1450,00 (58%)
jedzenie    ############ 438,30 (18%)
prezenty    ########### 420,00 (17%)
transport   ### 119,00 (5%)
rozrywka    # 55,00 (2%)
```

## Format pliku

Plik CSV ma nagłówek, a kolumny rozdziela średnik. Dzięki temu kwota może
zawierać przecinek:

```text
data;kategoria;kwota;opis
2026-12-02;mieszkanie;1450,00;czynsz
2026-12-05;jedzenie;341,80;zakupy
2026-12-12;jedzenie;96,50;restauracja
```

Data w formacie `RRRR-MM-DD` ma praktyczną zaletę: daty porównane jak zwykłe
teksty są od razu w kolejności chronologicznej.

## Dlaczego nie `double`

Typ `double` nie potrafi dokładnie zapisać większości ułamków dziesiętnych:

```cpp
double suma = 0.1 + 0.2;
std::cout << (suma == 0.3); // 0, czyli false
```

Przy pieniądzach takie błędy są niedopuszczalne. Przechowuj kwoty w groszach,
jako liczby całkowite `long long`. Kwota `12,50` to `1250`. Na złote
zamieniasz ją dopiero przy wyświetlaniu.

## Od wydatków do wykresu

Wykres powstaje w trzech krokach:

1. Przejdź po wydatkach i dodaj każdą kwotę do sumy jej kategorii.
2. Znajdź największą sumę.
3. Dla każdej kategorii policz długość słupka:
   `suma * maksymalna_dlugosc / najwieksza_suma`.

Pierwszy krok to jedna linia w pętli, bo `std::map` sama tworzy brakującą
kategorię z wartością 0:

```cpp
std::map<std::string, long long> totals;
for (const Expense& expense : expenses) {
    totals[expense.category] += expense.amount;
}
```

## Wymagania techniczne

Projekt powinien:

- być napisany w C++20,
- używać struktury `Expense` do opisu wydatku,
- używać klasy `ExpenseBook` do przechowywania wydatków i liczenia sum,
- przechowywać kwoty w groszach, w liczbach całkowitych,
- używać `std::map` do grupowania,
- sprawdzać datę, kwotę i kategorię przed dodaniem,
- oddzielać obliczenia od wyświetlania,
- rozdzielać deklaracje i implementacje na pliki `.h` i `.cpp`,
- kompilować się z flagami `-Wall -Wextra -pedantic`.

## Proponowana struktura plików

```text
expenses/
  include/expenses/
    money.h
    expense_book.h
    csv_storage.h
    console_view.h
  src/
    money.cpp
    expense_book.cpp
    csv_storage.cpp
    console_view.cpp
    main.cpp
  tests/
    expenses_tests.cpp
  data/
    wydatki.csv
  build.sh
```

Znaczenie elementów:

- `money` - zamiana tekstu na grosze i z powrotem,
- `ExpenseBook` - lista wydatków, walidacja i sumy,
- `csv_storage` - odczyt i zapis pliku,
- `console_view` - tabela i wykres,
- `main` - menu i pytania do użytkownika.

## Model danych

```cpp
struct Expense {
    std::string date;  // RRRR-MM-DD
    std::string category;
    long long amount = 0;  // w groszach
    std::string description;
};

using Totals = std::map<std::string, long long>;

class ExpenseBook {
public:
    void add(const Expense& expense);
    bool remove(std::size_t index);
    const std::vector<Expense>& all() const;

    Totals totalsByCategory(const std::string& month = "") const;
    Totals totalsByMonth() const;

private:
    std::vector<Expense> expenses_;
};
```

## Minimalny wariant zaliczeniowy

Minimalna wersja projektu powinna zawierać:

1. Menu konsolowe.
2. Dodawanie wydatku z datą, kategorią, kwotą i opisem.
3. Listę wszystkich wydatków z sumą.
4. Odrzucanie niepoprawnej daty i kwoty.
5. Sumy w kategoriach.
6. Wykres słupkowy kategorii.
7. Zapis do pliku CSV i odczyt przy starcie.
8. Instrukcję kompilacji i uruchomienia w `README.md` projektu.

## Rozszerzenia dla chętnych

Możliwe rozszerzenia:

- wybór miesiąca i wykres miesięcy,
- usuwanie i edycja wydatków,
- kolory ANSI,
- miesięczny budżet i ostrzeżenie o jego przekroczeniu,
- wyszukiwanie w opisach,
- przychody i saldo,
- wydatki powtarzane co miesiąc,
- eksport podsumowania do pliku.

## Kryteria oceny

Projekt jest zaliczony, jeśli:

- kompiluje się bez błędów i ostrzeżeń,
- poprawnie dodaje i wyświetla wydatki,
- odrzuca niepoprawne dane z czytelnym komunikatem,
- poprawnie liczy sumy co do grosza,
- rysuje wykres proporcjonalny do kwot,
- zachowuje dane po ponownym uruchomieniu,
- nie używa typu `double` do przechowywania kwot,
- kod jest podzielony na moduły,
- zawiera instrukcję uruchomienia,
- zawiera testy albo opis ręcznych scenariuszy sprawdzenia.

## Scenariusze sprawdzenia

1. Dodaj wydatek, zamknij program i sprawdź, czy wydatek jest po ponownym
   uruchomieniu.
2. Podaj datę `2026-02-30` i sprawdź komunikat o błędzie.
3. Podaj kwoty `12,50`, `12.5` i `12`. Wszystkie są poprawne.
4. Podaj kwoty `0`, `-5`, `abc` i `1,234`. Wszystkie powinny zostać odrzucone.
5. Dodaj wydatki w złej kolejności dat i sprawdź listę.
6. Uruchom program bez pliku z danymi.
7. Usuń z pliku jedną kolumnę i sprawdź, czy komunikat podaje numer wiersza.
8. Dodaj kategorię z polskimi literami i sprawdź, czy tabela jest równa.

<!-- ebook:skip -->
## Rozwiązanie

Pełne rozwiązanie z omówieniem, kodem i testami jest w
[ebooku](../README.md#ebook).
<!-- /ebook:skip -->
