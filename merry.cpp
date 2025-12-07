// center_merry_christmas.cpp
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include <string>

int main() {
    // Determine terminal width
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    int width = w.ws_col;

    std::string text = "MERRY CHRISTMAS";

    // ANSI escape sequences
    const char* red_bold = "\033[1m\033[31m";
    const char* reset    = "\033[0m";

    // Compute left padding for centering
    int padding = (width - text.size()) / 2;
    if (padding < 0) padding = 0;

    // Print blank lines (vertical margin)
    std::cout << "\n\n";

    // Print centered text
    std::cout << red_bold;
    std::cout << std::string(padding, ' ') << text << "\n";
    std::cout << reset;

    // More bottom spacing
    std::cout << "\n\n";

    return 0;
}
