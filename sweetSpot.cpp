// draw_c.cpp
#include <iostream>

int main() {
    // ANSI escape sequences:
    const char* red_bold = "\033[1m\033[31m"; // bold + red
    const char* reset     = "\033[0m";

    // ASCII-art for a large lowercase 'c' with surrounding margins (spaces + blank lines)
    const char* art = R"(
        
        
          #######  
        ##       ##
       ##         
      ##          
      ##          
      ##          
       ##         
        ##       ##
          #######  
        
        
)";

    std::cout << red_bold << art << reset << '\n';
    return 0;
}
