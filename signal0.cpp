#include <ncurses.h>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <unistd.h>

struct CPUStat {
    long user, nicev, system, idle, iowait, irq, softirq, steal;
};

CPUStat readCPU(int core) {
    std::ifstream file("/proc/stat");
    std::string line;
    CPUStat stat{0,0,0,0,0,0,0,0};

    int current = -1;
    while (std::getline(file, line)) {
        if (line.rfind("cpu", 0) == 0 && line[3] != ' ') {
            current++;
            if (current == core) {
                std::stringstream ss(line.substr(4));
                ss >> stat.user >> stat.nicev >> stat.system >> stat.idle 
                   >> stat.iowait >> stat.irq >> stat.softirq >> stat.steal;
                break;
            }
        }
    }
    return stat;
}

float computeCPUPercent(CPUStat old, CPUStat now) {
    long idleOld = old.idle + old.iowait;
    long idleNow = now.idle + now.iowait;

    long nonIdleOld = old.user + old.nicev + old.system + old.irq + old.softirq + old.steal;
    long nonIdleNow = now.user + now.nicev + now.system + now.irq + now.softirq + now.steal;

    long totalOld = idleOld + nonIdleOld;
    long totalNow = idleNow + nonIdleNow;

    long totalDiff = totalNow - totalOld;
    long idleDiff  = idleNow - idleOld;

    if (totalDiff == 0) return 0;
    return (100.0f * (totalDiff - idleDiff) / totalDiff);
}

int main() {
    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);

    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK); // high usage
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); // medium
    init_pair(3, COLOR_CYAN, COLOR_BLACK);   // low
    init_pair(4, COLOR_BLACK, COLOR_BLACK);  // background

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    // count CPU cores
    int cores = 0;
    {
        std::ifstream file("/proc/stat");
        std::string line;
        while (getline(file, line)) {
            if (line.rfind("cpu",0)==0 && line[3] != ' ')
                cores++;
        }
    }

    std::vector<CPUStat> prev(cores);
    std::vector<CPUStat> now(cores);

    for (int c=0; c<cores; c++)
        prev[c] = readCPU(c);

    std::vector<std::vector<int>> fade(rows, std::vector<int>(cols, 0));

    while (true) {
        if (getch() == 'q') break;

        // read CPU stats
        for (int c=0; c<cores; c++) {
            now[c] = readCPU(c);
        }

        // compute usage → column height
        std::vector<int> heights(cols, 0);
        for (int c=0; c<cols && c<cores; c++) {
            float usage = computeCPUPercent(prev[c], now[c]);
            heights[c] = (int)((usage / 100.0f) * rows);
        }

        prev = now;

        // draw
        for (int r=0; r<rows; r++) {
            for (int c=0; c<cols; c++) {

                int h = heights[c];
                int topRow = rows - h;

                if (r >= topRow) {
                    // usage bars
                    if (h > rows * 0.70) attron(COLOR_PAIR(1));     // high load
                    else if (h > rows * 0.35) attron(COLOR_PAIR(2)); // medium
                    else attron(COLOR_PAIR(3));                      // low

                    mvaddch(r, c, '|');
                    attroff(COLOR_PAIR(1));
                    attroff(COLOR_PAIR(2));
                    attroff(COLOR_PAIR(3));

                    fade[r][c] = 2; // refreshed
                }
                else if (fade[r][c] > 0) {
                    // fading trail history
                    attron(COLOR_PAIR(3));
                    mvaddch(r, c, '.');
                    attroff(COLOR_PAIR(3));
                    fade[r][c]--;
                }
                else {
                    mvaddch(r, c, ' ');
                }
            }
        }

        refresh();
        usleep(100000); // 100 ms refresh
    }

    endwin();
    return 0;
}
