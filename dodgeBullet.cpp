#include <ncurses.h>
#include <vector>
#include <cstdlib>
#include <ctime>

struct Drop {
    int row;
    int col;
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
    keypad(stdscr, TRUE);

    start_color();
    init_pair(1, COLOR_CYAN, COLOR_BLACK);  // rain drops
    init_pair(2, COLOR_GREEN, COLOR_BLACK); // player
    init_pair(3, COLOR_RED, COLOR_BLACK);   // game over
    init_pair(4, COLOR_WHITE, COLOR_BLACK); // score

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    // Player starting position
    int playerRow = rows - 2;
    int playerCol = cols / 2;

    std::vector<Drop> drops;
    int frame = 0;
    int spawnRate = 20;    // Lower = more droplets
    int score = 0;
    int speedUpTimer = 0;

    while (true) {
        frame++;
        clear();

        // --- Score ---
        attron(COLOR_PAIR(4));
        mvprintw(0, 1, "Score: %d", score);
        attroff(COLOR_PAIR(4));

        // --- Input handling ---
        int ch = getch();
        if (ch == 'q') break;  // quit

        if (ch == KEY_LEFT && playerCol > 0)
            playerCol--;
        else if (ch == KEY_RIGHT && playerCol < cols - 1)
            playerCol++;

        // --- Spawn drops ---
        if (frame % spawnRate == 0) {
            Drop d;
            d.row = 1;
            d.col = std::rand() % cols;
            d.speed = 1 + std::rand() % 3;
            d.counter = 0;
            d.active = true;
            drops.push_back(d);
        }

        // --- Update drops ---
        for (auto &d : drops) {
            if (!d.active) continue;

            d.counter++;
            if (d.counter >= d.speed) {
                d.row++;
                d.counter = 0;
            }

            // Collision with player → GAME OVER
            if (d.row == playerRow && d.col == playerCol) {
                clear();
                attron(COLOR_PAIR(3));
                mvprintw(rows / 2, (cols / 2) - 5, "GAME OVER");
                attroff(COLOR_PAIR(3));

                mvprintw(rows / 2 + 2, (cols / 2) - 8,
                         "Final Score: %d", score);

                refresh();
                nodelay(stdscr, FALSE);
                getch();
                endwin();
                return 0;
            }

            // Remove off-screen drops
            if (d.row >= rows)
                d.active = false;
        }

        // --- Draw drops ---
        attron(COLOR_PAIR(1));
        for (auto &d : drops)
            if (d.active && d.row < rows)
                mvaddch(d.row, d.col, '|');
        attroff(COLOR_PAIR(1));

        // --- Draw player ---
        attron(COLOR_PAIR(2));
        mvaddch(playerRow, playerCol, 'A');  // player shape
        attroff(COLOR_PAIR(2));

        // --- Increase score & difficulty ---
        score++;
        speedUpTimer++;

        if (speedUpTimer % 200 == 0 && spawnRate > 5)
            spawnRate--;  // increase difficulty

        refresh();
        napms(40);
    }

    endwin();
    clear();
    return 0;
}
