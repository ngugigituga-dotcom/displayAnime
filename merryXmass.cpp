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

// ---- BIG FLUFFY "Merry Christmas" TEXT ----
std::vector<std::string> BIG = {
"███   ███ ███████ ██████  ███   ██ ████████      ██████   ██   ██ ██  ███████ ████████  ████  ████",
" ███ ███  ██      ██   ██ ████  ██    ██        ██    ██  ██   ██ ██     ██      ██    ██  ██ ██",
"  ████    █████   ██████  ██ ██ ██    ██        ██    ██  ██   ██ ██     ██      ██    ██     ██",
" ███ ███  ██      ██   ██ ██  ████    ██        ██    ██  ██   ██ ██     ██      ██    ██     ██",
"███   ███ ███████ ██   ██ ██   ███    ██         ██████    █████  ██     ██      ██     ██   ██",
};

int main() {
    std::srand(std::time(nullptr));

    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);

    start_color();

    // Snow colors
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_CYAN,  COLOR_BLACK);
    init_pair(4, COLOR_BLACK, COLOR_BLACK);

    // Text color (RED)
    init_pair(5, COLOR_RED, COLOR_BLACK);

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    // Center text block
    int text_height = BIG.size();
    int text_width  = BIG[0].size();
    int text_row = rows / 2 - text_height / 2;
    int text_col = cols / 2 - text_width  / 2;

    // Snowfall columns
    std::vector<Column> colsData(cols);
    for (int c = 0; c < cols; c++) {
        colsData[c].y = std::rand() % rows;
        colsData[c].speed = 1 + std::rand() % 5;
        colsData[c].counter = 0;
    }

    // Fade matrix
    std::vector<std::vector<int>> fade(rows, std::vector<int>(cols, 0));

    while (true) {
        if (getch() == 'q') break;

        // Update snow
        for (int c = 0; c < cols; c++) {
            Column& col = colsData[c];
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

        // Draw everything
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {

                bool isBigLetter = false;

                // Big fluffy text
                if (r >= text_row && r < text_row + text_height &&
                    c >= text_col && c < text_col + text_width)
                {
                    char ch = BIG[r - text_row][c - text_col];
                    if (ch != ' ') {
                        isBigLetter = true;
                        attron(COLOR_PAIR(5) | A_BOLD);
                        mvaddch(r, c, ch);
                        attroff(COLOR_PAIR(5) | A_BOLD);
                    }
                }

                // Snow head
                if (colsData[c].y == r) {
                    attron(COLOR_PAIR(1) | A_BOLD);
                    mvaddch(r, c, '*');
                    attroff(COLOR_PAIR(1) | A_BOLD);
                }

                // Snow tail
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
                else if (!isBigLetter) {
                    mvaddch(r, c, ' ');
                }
            }
        }

        refresh();
        napms(55);
    }

    endwin();
    return 0;
}
