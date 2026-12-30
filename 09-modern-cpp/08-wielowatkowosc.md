# 08 - Wielowątkowość

## Cel lekcji

Celem lekcji jest pierwsze, praktyczne użycie `std::thread`. Po lekcji będziesz
umieć uruchomić funkcję w osobnym wątku, poczekać na zakończenie przez `join`
oraz rozumieć, dlaczego wspólne dane trzeba chronić.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- funkcje,
- lambdy,
- referencje,
- podstawy klas i obiektów,
- kompilację programu C++20.

## Krótka teoria

### Czym jest wątek

Wątek to osobny tor wykonania w ramach jednego programu. Dzięki wątkom program
może wykonywać kilka zadań pozornie równolegle, a na procesorach wielordzeniowych
część pracy może faktycznie wykonywać się równolegle.

Do podstawowej obsługi wątków potrzebny jest nagłówek:

```cpp
#include <thread>
```

## Przykład kodu: uruchomienie wątku

Najprostszy przykład:

```cpp
void work() {
    std::cout << "Working\n";
}

std::thread worker{work};
worker.join();
```

`join` oznacza: poczekaj, aż wątek zakończy pracę.

### Dlaczego `join` jest ważny

Jeśli obiekt `std::thread` zostanie zniszczony, zanim wywołasz na nim `join`
albo `detach`, jego destruktor wywoła `std::terminate()`. Program kończy się
wtedy natychmiast, bez normalnego sprzątania. Na tym etapie używamy `join`, bo
jest łatwiejszy do zrozumienia i bezpieczniejszy.

## Przykład kodu: wspólne dane

Jeśli kilka wątków modyfikuje tę samą zmienną bez synchronizacji, dochodzi do
wyścigu danych (*data race*). W C++ wyścig danych to niezdefiniowane zachowanie
(UB). Wynik może być błędny, różny przy każdym uruchomieniu, a czasem nawet
poprawny, co utrudnia znalezienie błędu.

Do ochrony wspólnych danych używamy `std::mutex`:

```cpp
std::mutex mutex;
```

oraz `std::lock_guard`:

```cpp
{
    std::lock_guard<std::mutex> lock{mutex};
    sharedValue += 1;
}
```

`lock_guard` blokuje mutex przy utworzeniu i automatycznie odblokowuje go przy
wyjściu z zakresu.

### Przekazywanie danych do wątku

Do wątku można przekazać funkcję, lambdę albo obiekt funkcyjny.

```cpp
std::thread worker{[&counter]() {
    counter.add(10);
}};
```

Jeśli lambda przechwytuje referencje, trzeba pilnować, aby obiekty istniały tak
długo, jak działa wątek.

### Wypisywanie z kilku wątków

`std::cout` też jest wspólnym zasobem. Sam strumień nie ulegnie uszkodzeniu, ale
każde `<<` to osobna operacja. Zapis:

```cpp
std::cout << name << " finished\n";
```

to dwie operacje, a między nimi drugi wątek może wypisać swój tekst. Wynik
wygląda wtedy np. tak:

```text
first threadsecond thread finished
 finished
```

Kolejność całych linii i tak może się zmieniać przy każdym uruchomieniu. Żeby
linie się nie mieszały, wypisywanie chroni się osobnym mutexem, tak jak
w przykładzie referencyjnym:

```cpp
std::lock_guard<std::mutex> lock{outputMutex};
std::cout << name << " finished\n";
```

## Przykład referencyjny

Przykład znajduje się w pliku
[`examples/thread_basics.cpp`](examples/thread_basics.cpp).

Kompilacja:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic -pthread \
  examples/thread_basics.cpp -o thread_basics
./thread_basics
```

Flaga `-pthread` włącza obsługę wątków. Na Linuksie z GCC bywa konieczna, a na
innych systemach zwykle nie przeszkadza, więc warto ją dodawać zawsze.

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Zmień liczbę iteracji w każdym wątku.
3. Dodaj trzeci wątek pracujący na tym samym liczniku.
4. Usuń tymczasowo `lock_guard` z metody `add`, zwiększ liczbę iteracji do
   `1000000` i uruchom program kilka razy. Przy `1000` iteracji wątki często
   kończą pracę, zanim zaczną sobie przeszkadzać, więc błąd się nie pokazuje.
   Pamiętaj, że to UB: wynik może, ale nie musi być zły. Następnie przywróć
   ochronę.
5. Jako zadanie rozszerzające zaprojektuj szkic rozwiązania problemu pięciu
   filozofów z użyciem `std::thread` i `std::mutex`.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- utworzyć `std::thread`,
- wywołać `join`,
- wyjaśnić, czym jest wyścig danych,
- użyć `std::mutex`,
- użyć `std::lock_guard`,
- ostrożnie przekazać dane do lambdy uruchamianej w wątku.
