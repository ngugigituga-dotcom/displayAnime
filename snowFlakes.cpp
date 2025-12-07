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

    // Head (white bright snowflake)
    init_pair(1, COLOR_WHITE, COLOR_BLACK);

    // Trail fading:
    init_pair(2, COLOR_WHITE, COLOR_BLACK); // bright
    init_pair(3, COLOR_CYAN, COLOR_BLACK);  // medium
    init_pair(4, COLOR_BLACK, COLOR_BLACK); // fade to black

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    // Falling columns
    std::vector<Column> colsData(cols);
    for (int c = 0; c < cols; c++) {
        colsData[c].y = std::rand() % rows;
        colsData[c].speed = 1 + std::rand() % 5; // ❄ randomized slow speeds
        colsData[c].counter = 0;
    }

    // Fade map (3 → 2 → 1 → 0)
    std::vector<std::vector<int>> fade(rows, std::vector<int>(cols, 0));

    while (true) {
        if (getch() == 'q') break;

        // --- Update columns ---
        for (int c = 0; c < cols; c++) {
            Column &col = colsData[c];
            col.counter++;

            if (col.counter >= col.speed) {
                col.counter = 0;

                if (col.y >= 0 && col.y < rows)
                    fade[col.y][c] = 3; // strongest fade start

                col.y++;

                if (col.y >= rows)
                    col.y = 0;
            }
        }

        // --- Draw everything ---
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {

                // ❄ Snowflake head
                if (colsData[c].y == r) {
                    attron(COLOR_PAIR(1) | A_BOLD);
                    mvaddch(r, c, '*');
                    attroff(COLOR_PAIR(1) | A_BOLD);
                }

                // ❄ Trail fade: white → cyan → black
                else if (fade[r][c] > 0) {
                    int lvl = fade[r][c];

                    if (lvl == 3) {
                        attron(COLOR_PAIR(2) | A_DIM);
                        mvaddch(r, c, '*');
                        attroff(COLOR_PAIR(2) | A_DIM);
                    }
                    else if (lvl == 2) {
                        attron(COLOR_PAIR(3));
                        mvaddch(r, c, '*');
                        attroff(COLOR_PAIR(3));
                    }
                    else if (lvl == 1) {
                        attron(COLOR_PAIR(4));
                        mvaddch(r, c, ' ');
                        attroff(COLOR_PAIR(4));
                    }

                    fade[r][c]--;
                }

                // Background
                else {
                    mvaddch(r, c, ' ');
                }
            }
        }

        refresh();
        napms(70); // slower snowfall feel
    }

    endwin();
    return 0;
}
