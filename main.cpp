#include <ncurses.h>
#include <cstdlib>
#include <ctime>
#include "Game.hpp"
#include "Menu.hpp"

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0); 
    keypad(stdscr, TRUE);
    
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_RED, COLOR_BLACK);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);
        init_pair(3, COLOR_YELLOW, COLOR_BLACK);
        init_pair(4, COLOR_BLUE, COLOR_BLACK);
        init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(6, COLOR_CYAN, COLOR_BLACK);
        init_pair(7, COLOR_WHITE, COLOR_BLACK);
    }

    srand(time(nullptr));

    GameConfig config;
    // Padrão: Snake verde, Comida vermelha
    config.snakeColor = 2; 
    config.foodColor = 1;

    while(true) {
        Menu menu;
        int choice = menu.show(config);

        if (choice == -1) break;

        nodelay(stdscr, TRUE);
        Game game(WIDTH, HEIGHT, choice, config);
        game.run();
        
        // Retorna modo de input para o menu
        nodelay(stdscr, FALSE);
    }

    endwin();
    return 0;
}
