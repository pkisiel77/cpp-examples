# 08 - Ćwiczenie: figury, dziedziczenie i polimorfizm

## Cel ćwiczenia

Celem ćwiczenia jest napisanie programu, który pokazuje działanie klasy
abstrakcyjnej, dziedziczenia i polimorfizmu na przykładzie figur
geometrycznych.

Ćwiczenie utrwala klasy abstrakcyjne, metody wirtualne, enkapsulację,
dziedziczenie oraz wywoływanie metod przez interfejs klasy bazowej.

## Wymagania wstępne

Przed wykonaniem ćwiczenia warto znać:

- klasy i obiekty,
- pola prywatne,
- konstruktory,
- metody `const`,
- dziedziczenie, metody wirtualne, klasy abstrakcyjne i `std::unique_ptr`
  z lekcji [05-dziedziczenie.md](05-dziedziczenie.md).

## Opis zadania

Napisz program, który:

- definiuje abstrakcyjną klasę bazową `Figura`,
- definiuje klasy pochodne `Kwadrat` i `Kolo`,
- oblicza pole każdej figury,
- zwraca opis każdej figury,
- przechowuje różne figury przez wskaźniki do klasy bazowej,
- iteruje po kolekcji figur i wywołuje metody polimorficznie.

Minimalna wersja programu ma działać w konsoli i nie wymaga żadnych bibliotek
zewnętrznych.

## Wymagania techniczne

Program powinien:

- być napisany w C++20,
- używać metod czysto wirtualnych,
- używać destruktora wirtualnego w klasie bazowej,
- ukrywać dane figur w sekcji `private`,
- oznaczać metody niezmieniające obiektu jako `const`,
- używać `override` w klasach pochodnych,
- używać `std::vector` do przechowywania figur,
- kompilować się z flagami `-Wall -Wextra -pedantic`.

## Proponowany model klas

Klasa bazowa:

```cpp
class Figura
{
public:
    virtual ~Figura() = default;

    virtual double pole() const = 0;
    virtual std::string opis() const = 0;
};
```

Klasy pochodne:

```cpp
class Kwadrat : public Figura
{
public:
    explicit Kwadrat(double bok);

    double pole() const override;
    std::string opis() const override;

private:
    double bok_;
};

class Kolo : public Figura
{
public:
    explicit Kolo(double promien);

    double pole() const override;
    std::string opis() const override;

private:
    double promien_;
};
```

Podkreślnik na końcu nazwy pola (`bok_`, `promien_`) to popularna
konwencja oznaczania pól prywatnych. Dzięki niej parametr konstruktora `bok`
nie zasłania pola `bok_`, więc nie potrzebujesz `this->`.

Słowo `explicit` przy konstruktorze z jednym parametrem blokuje niejawną
konwersję. Bez niego zapis `Kwadrat k = 2.0;` skompilowałby się i po cichu
utworzył kwadrat.

W funkcji `main` możesz użyć `std::unique_ptr<Figura>`, aby bezpiecznie
przechowywać obiekty różnych klas w jednej kolekcji:

```cpp
#include <memory>
#include <vector>

std::vector<std::unique_ptr<Figura>> figury;
figury.push_back(std::make_unique<Kwadrat>(2.0));
figury.push_back(std::make_unique<Kolo>(1.0));
```

Kompilowalny punkt startowy znajduje się w
[examples/figures_polymorphism.cpp](examples/figures_polymorphism.cpp).

## Wariant podstawowy

Minimalna wersja ćwiczenia powinna zawierać:

1. Klasę abstrakcyjną `Figura`.
2. Metodę czysto wirtualną `pole`.
3. Metodę czysto wirtualną `opis`.
4. Wirtualny destruktor w klasie bazowej.
5. Klasę `Kwadrat` z prywatnym polem `bok_`.
6. Klasę `Kolo` z prywatnym polem `promien_`.
7. Implementację metod `pole` i `opis` w obu klasach pochodnych.
8. Kolekcję przechowującą co najmniej jeden kwadrat i jedno koło.
9. Pętlę, która wyświetla opis i pole każdej figury.
10. Krótką instrukcję kompilacji i uruchomienia.

## Proponowany podział pracy

1. Napisz klasę abstrakcyjną `Figura`.
2. Dodaj klasę `Kwadrat` i sprawdź obliczanie pola.
3. Dodaj klasę `Kolo` i stałą dla liczby pi.
4. Dodaj metodę `opis` w każdej klasie.
5. Utwórz kolekcję figur przez wskaźniki do klasy bazowej.
6. Przejdź po kolekcji i wywołaj `opis()` oraz `pole()`.
7. Dodaj walidację wymiarów figur.

## Zadania dodatkowe

Po wykonaniu wariantu podstawowego możesz dodać:

- klasę `Prostokat`,
- klasę `Trojkat`,
- metodę `obwod`,
- sortowanie figur po polu,
- sumę pól wszystkich figur,
- testy automatyczne metod `pole`,
- zapis listy figur do pliku.

## Rozszerzenie SFML

Wizualizacja w SFML może być dodatkiem, ale nie jest wymagana w minimalnej
wersji ćwiczenia.

Jeśli chcesz użyć SFML, potraktuj to jako osobny etap po działającej wersji
konsolowej.

Wariant z SFML może zawierać:

- okno aplikacji,
- narysowanie kwadratu i koła,
- podpisy figur,
- skalowanie figur do rozmiaru okna,
- zamknięcie programu po naciśnięciu przycisku zamknięcia okna.

Kod OOP powinien pozostać oddzielony od kodu odpowiedzialnego za rysowanie.
Klasy `Figura`, `Kwadrat` i `Kolo` nie powinny zależeć bezpośrednio od SFML
w minimalnej wersji.

## Pytania kontrolne

1. Dlaczego klasa `Figura` powinna mieć wirtualny destruktor?
2. Po czym poznać, że klasa jest abstrakcyjna?
3. Dlaczego pola `bok_` i `promien_` powinny być prywatne?
4. Co daje wywołanie `pole()` przez wskaźnik do klasy bazowej?
5. Dlaczego kod rysowania w SFML nie powinien być wymagany w wariancie minimum?

## Scenariusze sprawdzenia

1. Utwórz kwadrat o boku `4` i sprawdź, czy pole wynosi `16`.
2. Utwórz koło o promieniu `2` i sprawdź, czy pole jest bliskie `12.566`.
3. Umieść kwadrat i koło w jednej kolekcji typu bazowego.
4. Przejdź pętlą po kolekcji i wyświetl wynik `opis()` oraz `pole()`.
5. Sprawdź, czy usunięcie obiektów przez wskaźnik do klasy bazowej jest
   bezpieczne dzięki wirtualnemu destruktorowi.

## Kryteria zaliczenia

Ćwiczenie jest zaliczone, jeśli:

- program kompiluje się bez błędów i ostrzeżeń,
- klasa `Figura` jest abstrakcyjna,
- `pole` i `opis` są metodami wirtualnymi,
- klasy `Kwadrat` i `Kolo` dziedziczą po `Figura`,
- metody w klasach pochodnych używają `override`,
- dane figur są prywatne,
- program przechowuje figury przez wskaźnik albo referencję do klasy bazowej,
- wywołanie metod działa polimorficznie,
- wyniki pól są poprawne,
- kod jest czytelnie sformatowany.

## Źródło

Ćwiczenie powstało na podstawie starszego zadania z
[zadań pomocniczych TNT](../10-projekty/tnt-tasks/sfml-t1.md).
