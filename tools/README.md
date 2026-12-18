# Narzędzia repozytorium

Ten katalog zawiera proste skrypty do lokalnej walidacji materiałów i przykładów. Wszystkie komendy uruchamiaj z katalogu głównego repozytorium.

## Walidacja przykładów

```sh
sh tools/check-examples.sh
```

Skrypt sprawdza linki Markdown, kompiluje przykłady z głównej ścieżki,
uruchamia testy segmentów oraz wybrane smoke checki. Domyślnie zapisuje pliki
wynikowe w `/tmp/cpp-examples-build`.

Przydatne zmienne:

- `CXX` - kompilator, domyślnie `c++`,
- `STD` - standard C++, domyślnie `-std=c++17`,
- `BUILD_DIR` - katalog wynikowy.

## Walidacja linków

```sh
python3 tools/check-links.py
```

Skrypt sprawdza lokalne linki Markdown w repozytorium.
