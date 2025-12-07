#include <ncurses.h>
#include <vector>
#include <cstdlib>
#include <ctime>

struct Column {
    int y;
    int speed;
    int counter;
};

int main() {
    std::srand(std::time(nullptr));

    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);

    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK); // head
    init_pair(2, COLOR_GREEN, COLOR_BLACK); // trail
    init_pair(3, COLOR_BLACK, COLOR_BLACK); // blank

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    std::vector<Column> colsData(cols);
    for (int c = 0; c < cols; c++) {
        colsData[c].y = std::rand() % rows;
        colsData[c].speed = 1 + std::rand() % 3;
        colsData[c].counter = 0;
    }

    std::vector<std::vector<int>> fade(rows, std::vector<int>(cols, 0));

    while (true) {
        if (getch() == 'q') break;

        // --- Update falling columns ---
        for (int c = 0; c < cols; c++) {
            Column &col = colsData[c];
            col.counter++;

            if (col.counter >= col.speed) {
                col.counter = 0;

                // mark trail fade
                if (col.y >= 0 && col.y < rows)
                    fade[col.y][c] = 3;

                col.y++;

                // wrap around
                if (col.y >= rows) {
                    col.y = 0;
                }
            }
        }

        // --- Draw all pixels ---
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {

                // head
                if (colsData[c].y == r) {
                    attron(COLOR_PAIR(1));
                    mvaddch(r, c, (std::rand() % 2 ? '1' : '0'));
                    attroff(COLOR_PAIR(1));
                }
                // trail
                else if (fade[r][c] > 0) {
                    attron(COLOR_PAIR(2));
                    mvaddch(r, c, (std::rand() % 2 ? '1' : '0'));
                    attroff(COLOR_PAIR(2));
                    fade[r][c]--;
                }
                // blank
                else {
                    mvaddch(r, c, ' ');
                }
            }
        }

        refresh();
        napms(40);
    }

    endwin();
    clear();
    return 0;
}
