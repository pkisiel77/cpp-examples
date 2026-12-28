// Interaktywny terminal z ncurses: znak @ porusza sie strzalkami.
// Kompilacja: c++ -std=c++20 ncurses_keys.cpp -lncurses -o ncurses_keys
#include <curses.h>

#include <algorithm>

// RAII: konstruktor wlacza tryb ncurses, destruktor zawsze go wylacza,
// takze gdy program konczy sie wyjatkiem.
class CursesSession {
public:
    CursesSession() {
        initscr();             // przejmij ekran terminala
        cbreak();              // klawisze od razu, bez czekania na Enter
        noecho();              // nie wypisuj naciskanych klawiszy
        keypad(stdscr, TRUE);  // strzalki jako KEY_UP, KEY_DOWN...
        curs_set(0);           // ukryj kursor
        if (has_colors()) {
            start_color();
            init_pair(1, COLOR_YELLOW, COLOR_BLACK);
        }
    }

    ~CursesSession() {
        endwin();  // przywroc zwykly terminal
    }

    CursesSession(const CursesSession&) = delete;
    CursesSession& operator=(const CursesSession&) = delete;
};

int main() {
    CursesSession session;
    timeout(100);  // getch() czeka najwyzej 100 ms, potem zwraca ERR

    int row = LINES / 2;
    int column = COLS / 2;
    int lastKey = ERR;
    int loops = 0;

    while (true) {
        erase();  // czysci bufor ekranu, nie sam terminal
        mvaddstr(0, 0, "Strzalki - ruch, q - koniec");
        mvprintw(1, 0, "Ostatni klawisz: %d, obiegi petli: %d", lastKey, loops);
        attron(COLOR_PAIR(1) | A_BOLD);
        mvaddch(row, column, '@');
        attroff(COLOR_PAIR(1) | A_BOLD);
        refresh();  // wyslij zmiany z bufora do terminala

        const int key = getch();
        ++loops;
        if (key == ERR) {
            continue;  // nic nie nacisnieto, petla dziala dalej
        }
        lastKey = key;
        switch (key) {
            case KEY_UP:
                row = std::max(row - 1, 2);
                break;
            case KEY_DOWN:
                row = std::min(row + 1, LINES - 1);
                break;
            case KEY_LEFT:
                column = std::max(column - 1, 0);
                break;
            case KEY_RIGHT:
                column = std::min(column + 1, COLS - 1);
                break;
            case 'q':
                return 0;
            default:
                break;
        }
    }
}
