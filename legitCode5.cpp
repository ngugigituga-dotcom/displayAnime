#include <ncurses.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>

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

    // Snow colors
    init_pair(1, COLOR_WHITE, COLOR_BLACK);  // head
    init_pair(2, COLOR_WHITE, COLOR_BLACK);  // bright trail
    init_pair(3, COLOR_CYAN,  COLOR_BLACK);  // medium
    init_pair(4, COLOR_BLACK, COLOR_BLACK);  // fade out

    // Text color
    init_pair(5, COLOR_RED, COLOR_BLACK);    // MERRY CHRISTMAS

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    // Centered message
    std::string message = "MERRY CHRISTMAS";
    int msg_row = rows / 2;
    int msg_col = (cols - message.size()) / 2;

    // Create falling columns
    std::vector<Column> colsData(cols);
    for (int c = 0; c < cols; c++) {
        colsData[c].y = std::rand() % rows;
        colsData[c].speed = 1 + std::rand() % 5;
        colsData[c].counter = 0;
    }

    // Fade grid
    std::vector<std::vector<int>> fade(rows, std::vector<int>(cols, 0));

    while (true) {
        if (getch() == 'q') break;

        // --- Update falling snow ---
        for (int c = 0; c < cols; c++) {
            Column &col = colsData[c];
            col.counter++;

            if (col.counter >= col.speed) {
                col.counter = 0;

                if (col.y >= 0 && col.y < rows)
                    fade[col.y][c] = 3;

                col.y++;
                if (col.y >= rows)
                    col.y = 0;
            }
        }

        // --- Draw Frame ---
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {

                bool isText =
                    (r == msg_row &&
                     c >= msg_col &&
                     c < msg_col + (int)message.size());

                // Draw text FIRST (background)
                if (isText) {
                    attron(COLOR_PAIR(5) | A_BOLD);
                    mvaddch(r, c, message[c - msg_col]);
                    attroff(COLOR_PAIR(5) | A_BOLD);
                }

                // Snow head
                if (colsData[c].y == r) {
                    attron(COLOR_PAIR(1) | A_BOLD);
                    mvaddch(r, c, '*');
                    attroff(COLOR_PAIR(1) | A_BOLD);
                }

                // Trail
                else if (fade[r][c] > 0) {
                    int lvl = fade[r][c];

                    if (lvl == 3) {
                        attron(COLOR_PAIR(2) | A_DIM);
                        mvaddch(r, c, '*');
                        attroff(COLOR_PAIR(2) | A_DIM);
                    } else if (lvl == 2) {
                        attron(COLOR_PAIR(3));
                        mvaddch(r, c, '*');
                        attroff(COLOR_PAIR(3));
                    } else if (lvl == 1) {
                        attron(COLOR_PAIR(4));
                        mvaddch(r, c, ' ');
                        attroff(COLOR_PAIR(4));
                    }

                    fade[r][c]--;
                }

                // Background (only if text not drawn there)
                else if (!isText) {
                    mvaddch(r, c, ' ');
                }
            }
        }

        refresh();
        napms(60);
    }

    endwin();
    return 0;
}
