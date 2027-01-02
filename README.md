# C++ examples

Repozytorium jest uporządkowane jako kurs C++ podzielony na segmenty nauki. Każdy segment ma własny katalog i `README.md` z proponowaną kolejnością pracy.

Wolisz czytać jako książkę? Kurs jest też dostępny jako [ebook](#ebook) (PDF i EPUB, z rozwiązaniami projektów).

## Jak korzystać z repozytorium

Dla studenta:

1. Zacznij od [00-start](00-start/README.md).
2. Przechodź przez segmenty w kolejności z sekcji [Ścieżka nauki](#ścieżka-nauki).
3. W każdym segmencie czytaj najpierw `README.md`, potem lekcje i przykłady.
4. Po lekcjach wykonuj zadania oraz większe ćwiczenia pomostowe.
5. Przy większej pracy przejdź do [10-projekty](10-projekty/README.md) i wybierz wariant minimum projektu.

Dla prowadzącego:

- plan zajęć jest w [docs/plan-semestru.md](docs/plan-semestru.md),
- model oceniania jest w [docs/postepy-i-ocenianie.md](docs/postepy-i-ocenianie.md),
- walidacja repozytorium jest opisana w [docs/walidacja-repo.md](docs/walidacja-repo.md),
- audyt przykładów jest w [docs/przyklady-do-uzupelnienia.md](docs/przyklady-do-uzupelnienia.md).
- gotowe scenariusze jednostek lekcyjnych, klucz do zadań i kartkówki są w płatnym [przewodniku dla nauczyciela](#przewodnik-dla-nauczyciela).

## Ebook

Na podstawie tego kursu powstał ebook „Kurs C++: Od podstaw do własnego
projektu” dla osób uczących się samodzielnie. Ma te same lekcje co
repozytorium, a do tego:

- diagramy i kolorowe ramki z celami, typowymi błędami i pytaniami kontrolnymi,
- pełne rozwiązania wybranych projektów (m.in. Tetris w terminalu) z kodem i testami,
- PDF, EPUB i archiwum kodu przykładów,
- wersję angielską.

Ebook jest w sklepie Payhip w modelu „zapłać, ile chcesz”. Na stronie
produktu jest bezpłatna próbka PDF.

- [Kurs C++ (PL)](https://payhip.com/b/RNo9K), od 7,99 €
- [C++ Course (EN)](https://payhip.com/b/cB2Hi), od 9,99 €

Kurs w tym repozytorium pozostaje bezpłatny.

## Przewodnik dla nauczyciela

Dla osób, które prowadzą zajęcia z tego kursu, jest osobna książka „Kurs C++.
Przewodnik dla nauczyciela”:

- plan 108 jednostek lekcyjnych po 45 minut, z przebiegiem każdej jednostki,
- typowe nieporozumienia uczniów i sposoby ich wyjaśniania,
- klucz do wszystkich zadań, mini-sprawdziany z kryteriami oceny i kartkówki
  w grupach A i B,
- plan okresu projektowego z kartą oceny,
- 290 rozwiązań i 13 projektów w ZIP, sprawdzonych kompilatorami Clang i GCC.

Przewodnik ma licencję nauczyciela i licencję szkolną:

- [Przewodnik dla nauczyciela (PL)](https://payhip.com/b/GvgPK)
- [Teacher's Guide (EN)](https://payhip.com/b/gU81E), do angielskiego ebooka

## Ścieżka nauki

1. [00-start](00-start/README.md) - środowisko, kompilator, Git, CMake.
2. [01-podstawy](01-podstawy/README.md) - pierwszy program, wejście/wyjście, typy, zmienne, proste obliczenia.
3. [02-sterowanie-i-petle](02-sterowanie-i-petle/README.md) - instrukcje warunkowe, pętle, proste algorytmy.
4. [03-funkcje-tablice-napisy](03-funkcje-tablice-napisy/README.md) - funkcje, tablice, napisy, rozbijanie programu na części.
5. [04-wskazniki-referencje-pamiec](04-wskazniki-referencje-pamiec/README.md) - adresy, wskaźniki, referencje, podstawy pamięci.
6. [05-pliki-wyjatki](05-pliki-wyjatki/README.md) - pliki tekstowe, obsługa błędów, wyjątki.
7. [06-oop](06-oop/README.md) - klasy, obiekty, konstruktory, dziedziczenie, przeciążanie operatorów.
8. [07-stl-struktury-danych](07-stl-struktury-danych/README.md) - kontenery STL i podstawowe struktury danych.
9. [08-projekt-build-testy](08-projekt-build-testy/README.md) - organizacja projektu, preprocesor, build, testy, CI/CD.
10. [09-modern-cpp](09-modern-cpp/README.md) - elementy modern C++, wielowątkowość, moduły, nowości C++20.
11. [10-projekty](10-projekty/README.md) - zadania projektowe i tematy zaliczeniowe.

## Konwencja segmentu

W każdym segmencie materiały są uporządkowane według schematu:

- `README.md` - cel segmentu i sugerowana kolejność.
- pliki lekcyjne - cel lekcji, wymagania wstępne, teoria, przykłady, zadania i kryteria zaliczenia.
- plik zadań segmentu - zestaw ćwiczeń od podstawowych do projektowych.
- `examples/` - kompilowalne przykłady `.cpp`, jeśli segment ich używa.
- `tests/` - proste testy automatyczne bez zewnętrznego frameworka, jeśli segment ich używa.
- `archive/` - pierwotne wersje materiałów zachowane do wglądu.

## Materiały pomocnicze

- [docs/prowadzacy.md](docs/prowadzacy.md) - przewodnik organizacyjny dla prowadzącego.
- [docs/plan-semestru.md](docs/plan-semestru.md) - przykładowy 15-tygodniowy rozkład zajęć.
- [docs/postepy-i-ocenianie.md](docs/postepy-i-ocenianie.md) - punkty kontrolne, poziomy osiągnięć i model oceniania.
- [docs/student.md](docs/student.md) - instrukcja pracy z repozytorium dla studenta.
- [docs/co-po-segmencie.md](docs/co-po-segmencie.md) - co wybrać po segmencie: mini-sprawdzian, ćwiczenie pomostowe albo projekt.
- [docs/checklista-oddania.md](docs/checklista-oddania.md) - lista kontrolna przed oddaniem i odbiorem pracy.
- [docs/walidacja-repo.md](docs/walidacja-repo.md) - lokalne sprawdzanie przykładów, testów i CI.
- [docs/przyklady-do-uzupelnienia.md](docs/przyklady-do-uzupelnienia.md) - audyt przykładów `.cpp` i priorytety uzupełnień.
- [docs/status-porzadkowania.md](docs/status-porzadkowania.md) - status zamknięcia bieżącego etapu porządkowania.
- [10-projekty/checklista-projektu.md](10-projekty/checklista-projektu.md) - lista kontroli projektu zaliczeniowego.
- [templates](templates) - szablony oddawania krótkich zadań i projektów.
- [_assets](./_assets) - media i pliki pomocnicze.
- [_archive](./_archive) - luźne notatki, linki i stare materiały, które nie są częścią głównej ścieżki.

## Ćwiczenia pomostowe

Po wybranych segmentach dostępne są większe ćwiczenia, które łączą kilka lekcji
i przygotowują do pracy projektowej:

- [minimum, maksimum i średnia](02-sterowanie-i-petle/07-cwiczenie-min-max-srednia.md) - pętle, walidacja i wynik częściowy,
- [szyfr GADERYPOLUKI](03-funkcje-tablice-napisy/07-cwiczenie-szyfr-gaderypoluki.md) - funkcje i przetwarzanie napisów,
- [figury i polimorfizm](06-oop/08-cwiczenie-figury-polimorfizm.md) - dziedziczenie, klasa abstrakcyjna i polimorfizm,
- [kalkulator RPN](08-projekt-build-testy/09-cwiczenie-kalkulator-rpn.md) - projekt wieloplikowy, build i testy.

## Sprawdzanie przykładów

Przykłady z głównej ścieżki można skompilować zbiorczo:

```sh
sh tools/check-examples.sh
```

Skrypt używa domyślnie `c++`, standardu C++20 i katalogu
`/tmp/cpp-examples-build`. Można to zmienić zmiennymi środowiskowymi `CXX`,
`STD` i `BUILD_DIR`. Skrypt kompiluje przykłady, uruchamia testy segmentów oraz
wykonuje smoke check wybranych przykładów startowych.

Od wersji z C++20 kurs wymaga nowszego kompilatora (patrz
[kompilator](00-start/kompilator.md)). Poprzednia wersja, w standardzie C++17, jest
dostępna pod tagiem [`cpp17`](https://github.com/pkisiel77/cpp-examples/tree/cpp17).

Ten sam skrypt jest uruchamiany w GitHub Actions po `push` i `pull_request`.
Szczegóły użycia i interpretacji wyników są opisane w
[docs/walidacja-repo.md](docs/walidacja-repo.md).
Indeks wszystkich lokalnych skryptów jest w [tools/README.md](tools/README.md).

## Status porządkowania

Główna ścieżka `00`-`10` została ujednolicona do wspólnego formatu. Materiały
źródłowe głównej ścieżki pozostają po polsku. Zadania TNT mają już mapę docelowego użycia: część została
przeniesiona do ćwiczeń pomostowych, a symulator bankomatu trafił do głównej
listy projektów. Aktualny status zamknięcia prac jest opisany w
[docs/status-porzadkowania.md](docs/status-porzadkowania.md).
