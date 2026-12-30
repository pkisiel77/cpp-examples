# 07 - Moduły i podział kodu

## Cel lekcji

Celem lekcji jest rozróżnienie dwóch pojęć: klasycznego podziału programu na
pliki `.h` i `.cpp` oraz modułów C++20. Po lekcji będziesz rozumieć, że w tym
kursie stabilną podstawą pozostaje podział na nagłówki i pliki źródłowe, a
moduły C++20 są tematem rozszerzającym.

## Wymagania wstępne

Przed rozpoczęciem lekcji warto znać:

- pliki nagłówkowe,
- implementacje w plikach `.cpp`,
- guardy,
- kompilację wielu plików,
- przestrzenie nazw.

## Krótka teoria

### Klasyczny podział na pliki

W typowym projekcie C++ interfejs umieszczamy w pliku `.h`, a implementację w
pliku `.cpp`.

```text
message.h
message.cpp
main.cpp
```

Plik nagłówkowy mówi, co można wywołać:

```cpp
std::string formatMessage(const Message& message);
```

Plik `.cpp` mówi, jak to działa:

```cpp
std::string formatMessage(const Message& message) {
    return message.author + ": " + message.text;
}
```

To jest podstawowy i nadal bardzo powszechny sposób organizacji kodu C++.

### „Moduł” jako część programu

W rozmowach o projekcie słowo „moduł” często oznacza logiczną część programu,
np. moduł wiadomości, moduł użytkowników albo moduł raportów.

Taki moduł może być zwykłą parą plików:

```text
message.h
message.cpp
```

Nie jest to jeszcze moduł C++20. To tylko organizacja kodu.

### Moduły C++20

C++20 wprowadził językową funkcję `module`.

Przykładowy plik modułu `messages.cppm`:

```cpp
module;

#include <string>

export module messages;

export struct Message {
    std::string author;
    std::string text;
};

export std::string formatMessage(const Message& message) {
    return message.author + ": " + message.text;
}
```

Linia `module;` otwiera część, w której wolno jeszcze dołączać zwykłe nagłówki.
Słowo `export` oznacza, co moduł udostępnia na zewnątrz. Plik, który chce użyć
modułu, pisze `import messages;` zamiast `#include`.

Ten kod wymaga C++20 i kompilatora z obsługą modułów, a sposób kompilacji
zależy od narzędzia. Samo `-std=c++20` nie wystarczy: Clang zgłosi przy
linii `module;` błąd „a type specifier is required for all declarations”,
a GCC „'module' does not name a type”. Potrzebne są dodatkowe opcje
kompilatora.

Jeśli chcesz to sprawdzić, zapisz plik używający modułu jako `main.cpp`:

```cpp
#include <iostream>
import messages;

int main()
{
    Message message{"Anna", "Kompilacja zakonczona"};
    std::cout << formatMessage(message) << std::endl;
    return 0;
}
```

Komendy dla trzech kompilatorów:

```sh
# GCC (plik skompilowanego modułu trafia do katalogu gcm.cache/)
g++ -std=c++20 -fmodules -x c++ messages.cppm -x none main.cpp -o app

# Clang: najpierw moduł, potem program
clang++ -std=c++20 --precompile messages.cppm -o messages.pcm
clang++ -std=c++20 -fmodule-file=messages=messages.pcm main.cpp messages.pcm -o app

# Apple clang (domyślne c++ na macOS): jak Clang, z flagą -fcxx-modules
c++ -std=c++20 -fcxx-modules --precompile messages.cppm -o messages.pcm
c++ -std=c++20 -fcxx-modules -fmodule-file=messages=messages.pcm main.cpp messages.pcm -o app
```

Program wypisze `Anna: Kompilacja zakonczona`. Komendy sprawdziliśmy na
macOS z GCC 16, Clang 23 i Apple clang 21. Starsze wersje, Visual Studio
i CMake mają własne sposoby budowania modułów.

Moduły C++20 mają rozwiązywać część problemów nagłówków, np. wielokrotne
dołączanie i koszt preprocesora. W praktyce ich obsługa zależy od kompilatora,
wersji narzędzi i systemu build.

Dlatego w tym kursie przykłady kompilowalne trzymamy przy klasycznym
podziale na `.h` i `.cpp`.

### Co wybrać w tym kursie

Na tym etapie wybieraj:

- `.h` dla deklaracji i interfejsu,
- `.cpp` dla implementacji,
- `namespace` dla uporządkowania nazw,
- `examples/` dla małych programów demonstracyjnych.

Moduły C++20 warto znać jako kierunek rozwoju języka, ale nie są wymagane do
zrozumienia większości projektów C++.

## Przykład referencyjny

Przykład znajduje się w katalogu
[`examples/code-organization`](examples/code-organization).

Kompilacja:

```sh
c++ -std=c++20 -Wall -Wextra -pedantic \
  examples/code-organization/main.cpp \
  examples/code-organization/message.cpp \
  -o code_organization
./code_organization
```

## Zadania do wykonania

1. Skompiluj i uruchom przykład.
2. Dodaj do `Message` pole `priority`.
3. Rozszerz `formatMessage`, aby wypisywała priorytet.
4. Dodaj drugi logiczny moduł `users.h` i `users.cpp`.
5. Napisz w komentarzu, czym różni się taki moduł logiczny od modułu C++20.

## Kryteria zaliczenia

Student zalicza lekcję, jeśli potrafi:

- rozdzielić interfejs od implementacji,
- wskazać rolę pliku `.h` i `.cpp`,
- skompilować program złożony z kilku plików,
- wyjaśnić, że „moduł” może oznaczać logiczną część programu,
- odróżnić klasyczny podział kodu od modułów C++20,
- wskazać, dlaczego moduły C++20 zależą od narzędzi build i kompilatora.
