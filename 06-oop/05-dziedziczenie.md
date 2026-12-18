# 05 - Dziedziczenie

## Cel lekcji

Celem lekcji jest zrozumienie podstaw dziedziczenia: czym jest klasa bazowa, czym jest klasa pochodna i jak klasa pochodna może ponownie wykorzystać kod klasy bazowej. Druga część lekcji pokazuje metody wirtualne i polimorfizm, czyli wywoływanie właściwej metody klasy pochodnej przez interfejs klasy bazowej.

## Wymagania wstępne

Warto znać:

- klasy i obiekty z lekcji [01-klasy-i-obiekty.md](01-klasy-i-obiekty.md),
- konstruktory i enkapsulację z lekcji [02-konstruktory-i-enkapsulacja.md](02-konstruktory-i-enkapsulacja.md),
- metody `const` z lekcji [03-metody-const-i-this.md](03-metody-const-i-this.md).

## Krótka teoria

### Klasa bazowa i klasa pochodna

Dziedziczenie pozwala opisać relację typu „jest rodzajem”.

Przykłady:

- `Menedzer` jest rodzajem `Pracownika`,
- `SportowySamochod` jest rodzajem `Samochodu`,
- `KontoOszczednosciowe` jest rodzajem `Konta`.

Klasa bazowa zawiera wspólne pola i metody.

```cpp
class Pracownik
{
public:
    Pracownik(std::string imie, int pensja)
    {
        this->imie = imie;
        this->pensja = pensja;
    }

private:
    std::string imie;
    int pensja;
};
```

Klasa pochodna rozszerza klasę bazową.

```cpp
class Menedzer : public Pracownik
{
public:
    Menedzer(std::string imie, int pensja, int liczbaOsob)
        : Pracownik(imie, pensja)
    {
        this->liczbaOsob = liczbaOsob;
    }

private:
    int liczbaOsob;
};
```

Pełny przykład znajduje się w pliku [examples/basic_inheritance.cpp](examples/basic_inheritance.cpp).

### Dziedziczenie `public`

Najczęściej na początku używamy dziedziczenia publicznego:

```cpp
class Menedzer : public Pracownik
{
};
```

Oznacza to, że publiczne metody klasy bazowej pozostają publiczne w klasie pochodnej.

Jeśli `Pracownik` ma publiczną metodę `opis()`, to obiekt klasy `Menedzer` też może jej użyć.

## Przykład kodu: konstruktor klasy bazowej

Klasa pochodna musi zbudować część bazową obiektu.

Robimy to na liście inicjalizacyjnej konstruktora (znasz ją z lekcji 02):

```cpp
Menedzer(std::string imie, int pensja, int liczbaOsob)
    : Pracownik(imie, pensja)
{
    this->liczbaOsob = liczbaOsob;
}
```

Fragment:

```cpp
: Pracownik(imie, pensja)
```

wywołuje konstruktor klasy bazowej.

### `protected`

Pola `private` klasy bazowej nie są dostępne bezpośrednio w klasie pochodnej.

```cpp
class Pracownik
{
private:
    int pensja;
};
```

Klasa `Menedzer` nie może bezpośrednio użyć pola `pensja`, jeśli jest ono `private`.

Można użyć `protected`, aby pole było dostępne w klasie bazowej i pochodnych.

```cpp
class Pracownik
{
protected:
    int pensja;
};
```

Na początku warto jednak nadal preferować `private` i publiczne metody dostępowe. `protected` jest przydatne, ale łatwo przez nie osłabić enkapsulację.

## Przykład kodu: rozszerzanie zachowania

Klasa pochodna może dodać własne pola i metody.

```cpp
class SportowySamochod : public Samochod
{
public:
    void turbo(int wzrost)
    {
        if (wzrost > 0)
        {
            maksymalnaPredkosc += wzrost;
        }
    }

private:
    int maksymalnaPredkosc = 0;
};
```

Pole `maksymalnaPredkosc` ma wartość początkową `0`. Bez niej pole typu `int`
miałoby wartość nieokreśloną, a jego zwiększenie w `turbo` byłoby
niezdefiniowanym zachowaniem.

Pełny przykład znajduje się w pliku [examples/car_inheritance.cpp](examples/car_inheritance.cpp).

### Kiedy dziedziczenie ma sens

Dziedziczenie ma sens, gdy relacja naprawdę oznacza „jest rodzajem”.

Dobrze:

- `Menedzer` jest rodzajem `Pracownika`,
- `SportowySamochod` jest rodzajem `Samochodu`.

Podejrzane:

- `Samochod` dziedziczy po `Silnik`,
- `Zamowienie` dziedziczy po `Produkt`.

W takich przypadkach lepiej użyć pola w klasie.

```cpp
class Samochod
{
private:
    Silnik silnik;
};
```

To oznacza relację „ma”.

## Metody wirtualne i polimorfizm

### Metoda wirtualna i `override`

Do obiektu klasy pochodnej można odwołać się przez referencję albo wskaźnik do
klasy bazowej. Jeśli metoda w klasie bazowej jest oznaczona słowem `virtual`,
wywołanie trafi do wersji z klasy pochodnej. Takie zachowanie nazywamy
polimorfizmem.

```cpp
class Zwierze
{
public:
    virtual ~Zwierze() = default;

    virtual std::string glos() const = 0;
};

class Pies : public Zwierze
{
public:
    std::string glos() const override
    {
        return "Hau";
    }
};

class Kot : public Zwierze
{
public:
    std::string glos() const override
    {
        return "Miau";
    }
};
```

Słowo `override` w klasie pochodnej mówi kompilatorowi: ta metoda nadpisuje
metodę wirtualną z klasy bazowej. Jeśli pomylisz nazwę, typ parametru albo
zapomnisz o `const`, kompilator zgłosi błąd zamiast po cichu utworzyć nową,
niezwiązaną metodę.

Funkcja przyjmująca referencję do klasy bazowej działa dla każdej klasy
pochodnej:

```cpp
void przedstaw(const Zwierze& zwierze)
{
    std::cout << zwierze.glos() << std::endl;
}

Pies pies;
przedstaw(pies); // wypisze: Hau
```

### Metoda czysto wirtualna i klasa abstrakcyjna

Zapis `= 0` oznacza metodę czysto wirtualną. Klasa bazowa deklaruje, że każde
zwierzę ma `glos()`, ale nie podaje treści tej metody. Klasa, która ma choć
jedną metodę czysto wirtualną, jest klasą abstrakcyjną. Nie można utworzyć jej
obiektu:

```cpp
Zwierze zwierze; // błąd kompilacji: klasa abstrakcyjna
```

Klasa pochodna musi nadpisać wszystkie metody czysto wirtualne. Dopiero wtedy
można tworzyć jej obiekty.

### Wirtualny destruktor

Klasa bazowa używana polimorficznie powinna mieć wirtualny destruktor:

```cpp
virtual ~Zwierze() = default;
```

Jeśli obiekt klasy pochodnej jest usuwany przez wskaźnik do klasy bazowej, a
destruktor bazowy nie jest wirtualny, zachowanie programu jest niezdefiniowane.
W praktyce destruktor klasy pochodnej może się w ogóle nie wykonać.

### Kolekcja obiektów różnych klas

Obiektów różnych klas nie da się zapisać bezpośrednio w jednej kolekcji typu
`Zwierze`, bo klasa jest abstrakcyjna, a obiekty mają różne rozmiary. Kolekcja
przechowuje więc wskaźniki do klasy bazowej. Najbezpieczniej użyć
`std::unique_ptr` z nagłówka `<memory>`: taki wskaźnik sam usuwa obiekt, gdy
przestaje być potrzebny, więc nie trzeba pisać `delete`.

```cpp
#include <memory>
#include <vector>

std::vector<std::unique_ptr<Zwierze>> zwierzeta;
zwierzeta.push_back(std::make_unique<Pies>());
zwierzeta.push_back(std::make_unique<Kot>());

for (const std::unique_ptr<Zwierze>& zwierze : zwierzeta)
{
    std::cout << zwierze->glos() << std::endl;
}
```

`std::make_unique<Pies>()` tworzy nowy obiekt `Pies` i zwraca wskaźnik, który
nim zarządza. Operator `->` wywołuje metodę obiektu wskazywanego przez wskaźnik.
`std::vector` dokładniej omawia segment 07. Tutaj wystarczą `push_back`
i pętla zakresowa.

## Typowe błędy

### Dziedziczenie zamiast pola

Jeśli obiekt coś posiada, nie powinien po tym dziedziczyć.

Samochód ma silnik, ale nie jest silnikiem.

### Bezpośredni dostęp do zbyt wielu pól

Nadużywanie `protected` może sprawić, że klasy pochodne zbyt mocno zależą od szczegółów klasy bazowej.

### Brak wirtualnego destruktora

Jeśli klasa ma metody wirtualne i obiekty pochodne są usuwane przez wskaźnik do
klasy bazowej, destruktor bazowy musi być wirtualny.

### Brak `override`

Bez `override` literówka w nazwie metody albo brak `const` tworzy nową metodę
zamiast nadpisać metodę bazową. Polimorfizm wtedy po cichu nie działa.

### Brak wywołania konstruktora bazowego

Jeśli klasa bazowa nie ma konstruktora domyślnego, klasa pochodna musi jawnie wywołać konstruktor bazowy na liście inicjalizacyjnej.

## Zadania do wykonania

1. Utwórz klasę `Pracownik` z polami `imie` i `pensja` oraz metodą `opis`.
2. Utwórz klasę `Menedzer`, która dziedziczy publicznie po `Pracownik` i dodaje pole `liczbaOsob`.
3. Dodaj do klasy `Menedzer` metodę `opisZespolu`.
4. Utwórz klasę `Samochod` oraz klasę `SportowySamochod`, która po niej dziedziczy.
5. W klasie `SportowySamochod` dodaj metodę `turbo`, która zwiększa maksymalną prędkość tylko dla dodatniej wartości.
6. Utwórz abstrakcyjną klasę `Zwierze` z metodą czysto wirtualną `glos` oraz dwie klasy pochodne.
7. Zapisz kilka zwierząt w `std::vector<std::unique_ptr<Zwierze>>` i wypisz ich głosy w pętli.

## Kryteria zaliczenia

Program powinien:

- poprawnie definiować klasę bazową,
- poprawnie definiować klasę pochodną,
- używać dziedziczenia `public`,
- wywoływać konstruktor klasy bazowej,
- odróżniać relację „jest” od relacji „ma”,
- używać `virtual`, `override` i wirtualnego destruktora w klasie bazowej używanej polimorficznie,
- kompilować się bez błędów.

## Pytania kontrolne

1. Czym jest klasa bazowa?
2. Czym jest klasa pochodna?
3. Co oznacza zapis `class Menedzer : public Pracownik`?
4. Po co klasa pochodna wywołuje konstruktor klasy bazowej?
5. Kiedy lepiej użyć pola zamiast dziedziczenia?
6. Co oznacza zapis `= 0` przy metodzie?
7. Dlaczego klasa bazowa używana polimorficznie potrzebuje wirtualnego destruktora?
8. Co daje słowo `override`?
