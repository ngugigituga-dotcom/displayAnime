#include <ncurses.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

void drawArray(const std::vector<int>& arr, int highlightA = -1, int highlightB = -1) {
    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    int maxVal = arr.size();
    clear();

    for (int c = 0; c < (int)arr.size(); c++) {
        int h = arr[c];
        int height = (h * (rows - 2)) / maxVal; // scale to terminal

        for (int r = rows - 2; r > rows - 2 - height; r--) {
            if (c == highlightA || c == highlightB)
                attron(COLOR_PAIR(2));  // highlight comparisons/swaps
            else
                attron(COLOR_PAIR(1));  // normal bar

            mvaddch(r, c, '#');

            if (c == highlightA || c == highlightB)
                attroff(COLOR_PAIR(2));
            else
                attroff(COLOR_PAIR(1));
        }
    }

    attron(COLOR_PAIR(3));
    mvprintw(0, 0, "Sorting Visualization - Bubble Sort");
    attroff(COLOR_PAIR(3));

    refresh();
}

int main() {
    std::srand(std::time(nullptr));

    initscr();
    noecho();
    curs_set(0);
    start_color();

    init_pair(1, COLOR_CYAN, COLOR_BLACK);   // normal bar
    init_pair(2, COLOR_RED, COLOR_BLACK);    // comparing
    init_pair(3, COLOR_WHITE, COLOR_BLACK);  // text

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    int n = cols - 2; // one bar per column
    std::vector<int> arr(n);

    // random values
    for (int i = 0; i < n; i++)
        arr[i] = std::rand() % n;

    drawArray(arr);

    // --- Bubble Sort Visualization Loop ---
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            // Highlight comparison
            drawArray(arr, j, j + 1);
            usleep(15000);

            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);

                // Highlight swap
                drawArray(arr, j, j + 1);
                usleep(15000);
            }
        }
    }

    drawArray(arr);

    attron(COLOR_PAIR(3));
    mvprintw(1, 0, "Sorting Complete! Press any key...");
    attroff(COLOR_PAIR(3));
    refresh();

    getch();
    endwin();
    return 0;
}
    