#include <algorithm>
#include <array>
#include <compare>
#include <concepts>
#include <cstdlib>
#include <format>
#include <functional>
#include <iostream>
#include <iterator>
#include <ranges>
#include <span>
#include <string>
#include <vector>

void sprawdz(bool warunek, const std::string& opis) {
    if (!warunek) {
        std::cerr << "Blad testu: " << opis << '\n';
        std::exit(1);
    }
}

// Wyniki z tabeli w lekcji 09.
void testFormat() {
    sprawdz(std::format("{} ma {} punktow", "Anna", 82) == "Anna ma 82 punktow", "wzorzec");
    sprawdz(std::format("{:.2f}", 3.14159) == "3.14", "miejsca po przecinku");
    sprawdz(std::format("{:8}", 42) == "      42", "szerokosc");
    sprawdz(std::format("{:<8}", 42) == "42      ", "do lewej");
    sprawdz(std::format("{:>8}", "abc") == "     abc", "do prawej");
    sprawdz(std::format("{:^8}", "abcd") == "  abcd  ", "na srodku");
    sprawdz(std::format("{:04}", 7) == "0007", "zera z przodu");
    sprawdz(std::format("{:x} {:b}", 255, 5) == "ff 101", "systemy liczbowe");
    sprawdz(std::format("{:.1f} i {}", 2.345, 2.345) == "2.3 i 2.345", "opis jednej wartosci");
    sprawdz(std::format("{{{}}}", 1) == "{1}", "klamry w tekscie");
}

int suma(std::span<const int> wartosci) {
    int wynik = 0;
    for (const int wartosc : wartosci) {
        wynik += wartosc;
    }
    return wynik;
}

void testSpan() {
    const int tablica[] = {1, 2, 3};
    const std::array<int, 3> stala{4, 5, 6};
    std::vector<int> wektor{7, 8, 9};

    sprawdz(suma(tablica) == 6, "span z tablicy");
    sprawdz(suma(stala) == 15, "span z std::array");
    sprawdz(suma(wektor) == 24, "span z wektora");
    sprawdz(suma({}) == 0, "pusty span");
    sprawdz(suma(std::span<const int>(wektor).subspan(1, 2)) == 17, "fragment");

    const std::span<int> widok = wektor;
    widok[0] = 100;
    sprawdz(wektor[0] == 100, "zapis przez span zmienia wektor");
}

struct Student {
    std::string imie;
    int punkty = 0;
};

void testRanges() {
    std::vector<Student> studenci{{"Maria", 91}, {"Jan", 47}, {"Anna", 82}, {"Piotr", 65}};

    std::ranges::sort(studenci, {}, &Student::punkty);
    sprawdz(studenci.front().imie == "Jan", "sortowanie rosnaco");
    std::ranges::sort(studenci, std::ranges::greater{}, &Student::punkty);
    sprawdz(studenci.front().imie == "Maria", "sortowanie malejaco");

    auto imiona = studenci
        | std::views::filter([](const Student& student) { return student.punkty >= 50; })
        | std::views::transform(&Student::imie)
        | std::views::take(2);
    std::vector<std::string> wynik;
    std::ranges::copy(imiona, std::back_inserter(wynik));
    sprawdz(wynik == std::vector<std::string>{"Maria", "Anna"}, "potok widokow");
}

struct Wersja {
    int glowna = 0;
    int dodatkowa = 0;

    auto operator<=>(const Wersja&) const = default;
};

void testPorownania() {
    sprawdz(Wersja{1, 4} < Wersja{1, 10}, "porownanie pol po kolei");
    sprawdz(Wersja{2, 0} > Wersja{1, 10}, "pierwsze pole decyduje");
    sprawdz(Wersja{1, 4} == Wersja{1, 4}, "rownosc");
    sprawdz((Wersja{1, 4} <=> Wersja{1, 10}) < 0, "wynik operatora");
}

template <typename T>
concept Liczba = std::integral<T> || std::floating_point<T>;

double polowa(Liczba auto wartosc) {
    return static_cast<double>(wartosc) / 2.0;
}

void testConcepts() {
    static_assert(Liczba<int>);
    static_assert(Liczba<double>);
    static_assert(!Liczba<std::string>);
    sprawdz(polowa(5) == 2.5, "funkcja z concept");
}

int main() {
    testFormat();
    testSpan();
    testRanges();
    testPorownania();
    testConcepts();

    std::cout << "Wszystkie testy C++20 przeszly\n";
    return 0;
}
