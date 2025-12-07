#include <ncurses.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>

struct FallingLetter {
    int row;
    int col;
    char letter;
    int speed;
    int counter;
    bool active;
};

int main() {
    std::srand(std::time(nullptr));

    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);

    start_color();
    init_pair(1, COLOR_YELLOW, COLOR_BLACK); // falling letters
    init_pair(2, COLOR_RED, COLOR_BLACK);    // game over
    init_pair(3, COLOR_GREEN, COLOR_BLACK);  // score

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    // List of active falling letters
    std::vector<FallingLetter> letters;

    int spawnRate = 25;  // Smaller → more letters spawn
    int frame = 0;
    int score = 0;

    while (true) {
        frame++;
        clear();

        // --- Display score ---
        attron(COLOR_PAIR(3));
        mvprintw(0, 2, "Score: %d", score);
        attroff(COLOR_PAIR(3));

        // --- Get user input ---
        int ch = getch();
        if (ch == 'q') break; // quit manually

        if (ch != ERR) {
            char typed = std::tolower(ch);

            // Check if user typed a letter matching any falling letter
            for (auto &f : letters) {
                if (f.active && f.letter == typed) {
                    f.active = false;
                    score++;

                    // Increase difficulty as score increases
                    if (spawnRate > 5) spawnRate--;

                    break;
                }
            }
        }

        // --- Spawn new falling letters ---
        if (frame % spawnRate == 0) {
            FallingLetter f;
            f.row = 1;
            f.col = std::rand() % cols;
            f.letter = 'a' + (std::rand() % 26);
            f.speed = 1 + std::rand() % 5;
            f.counter = 0;
            f.active = true;
            letters.push_back(f);
        }

        // --- Update falling letters ---
        for (auto &f : letters) {
            if (!f.active) continue;

            f.counter++;
            if (f.counter >= f.speed) {
                f.row++;
                f.counter = 0;

                // Letter reaches bottom → GAME OVER
                if (f.row >= rows) {
                    clear();
                    attron(COLOR_PAIR(2));
                    mvprintw(rows / 2, (cols / 2) - 5, "GAME OVER");
                    attroff(COLOR_PAIR(2));

                    mvprintw(rows / 2 + 2, (cols / 2) - 8,
                             "Final Score: %d", score);

                    refresh();
                    nodelay(stdscr, FALSE);
                    getch();
                    endwin();
                    return 0;
                }
            }
        }

        // --- Draw letters ---
        for (auto &f : letters) {
            if (f.active && f.row > 0 && f.row < rows) {
                attron(COLOR_PAIR(1));
                mvaddch(f.row, f.col, f.letter);
                attroff(COLOR_PAIR(1));
            }
        }

        refresh();
        napms(40);
    }

    endwin();
    return 0;
}
