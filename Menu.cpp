#include "Menu.hpp"
#include <ncurses.h>
#include <string>

Menu::Menu() {}

int Menu::show(GameConfig& config) {
    nodelay(stdscr, FALSE);
    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);

    const char* choices[] = {
        "Jogar Nivel 1",
        "Jogar Nivel 2",
        "Configuracoes",
        "Sair"
    };
    int n_choices = 4;
    int highlight = 0;

    while(true) {
        clear();
        int row, col;
        getmaxyx(stdscr, row, col);

        int box_w = 40;
        int box_h = 10;
        int start_x = (col - box_w) / 2;
        int start_y = (row - box_h) / 2;

        // Box
        for(int x = start_x; x <= start_x + box_w; x++) {
            mvaddch(start_y, x, ACS_HLINE);
            mvaddch(start_y + box_h, x, ACS_HLINE);
        }
        for(int y = start_y; y <= start_y + box_h; y++) {
            mvaddch(y, start_x, ACS_VLINE);
            mvaddch(y, start_x + box_w, ACS_VLINE);
        }
        mvaddch(start_y, start_x, ACS_ULCORNER);
        mvaddch(start_y, start_x + box_w, ACS_URCORNER);
        mvaddch(start_y + box_h, start_x, ACS_LLCORNER);
        mvaddch(start_y + box_h, start_x + box_w, ACS_LRCORNER);

        std::string title = "[ JOGO DA COBRINHA ]";
        mvprintw(start_y, (col - title.length())/2, "%s", title.c_str());

        for(int i = 0; i < n_choices; i++) {
            int x_pos = (col - 20) / 2; 
            int y_pos = start_y + 3 + i;
            
            if(i == highlight) {
                attron(A_REVERSE);
            }
            mvprintw(y_pos, x_pos, " %-18s ", choices[i]);
            if(i == highlight) {
                attroff(A_REVERSE);
            }
        }
        
        std::string footer = "Use as setas para mover e ENTER para selecionar";
        mvprintw(row - 2, (col - footer.length())/2, "%s", footer.c_str());

        refresh();

        int c = getch();
        switch(c) {
            case 119:
            case KEY_UP:
                if(highlight > 0)
                    highlight--;
                break;
            case 115:
            case KEY_DOWN:
                if(highlight < n_choices - 1)
                    highlight++;
                break;
            case 32:
            case 10: // Enter
                if (highlight == 0) return 1;
                if (highlight == 1) return 2;
                if (highlight == 2) {
                    showConfig(config);
                    // Force refresh next loop
                    clear();
                    break; 
                }
                if (highlight == 3) return -1;
                break;
            default:
                break;
        }
    }
}

void Menu::showConfig(GameConfig& config) {
    int highlight = 0;
    int n_options = 5; // Head char, Body char, Food char, Snake color, Food color
    const char* labels[] = {
        "Cabeca Cobra: ",
        "Corpo Cobra:  ",
        "Comida Char:  ",
        "Cor Cobra:    ",
        "Cor Comida:   "
    };
    
    // Lista de chars disponiveis para escolha
    const char availableChars[] = "O0@#ox*+$.§«»¤°ºŧŋħđłæøþĸµ";
    const int n_chars = 22;
    
    // Cores disponiveis (1..7)
    // 1:RED, 2:GREEN, 3:YELLOW, 4:BLUE, 5:MAGENTA, 6:CYAN, 7:WHITE
    // We map 1->RED, 2->GREEN, ... matching Ncurses standard logic usually
    // Standard NCURSES colors:
    // COLOR_BLACK   0
    // COLOR_RED     1
    // COLOR_GREEN   2
    // COLOR_YELLOW  3
    // COLOR_BLUE    4
    // COLOR_MAGENTA 5
    // COLOR_CYAN    6
    // COLOR_WHITE   7
    const char* colorNames[] = { "INVALID", "VERMELHO", "VERDE", "AMARELO", "AZUL", "MAGENTA", "CIANO", "BRANCO" };

    while (true) {
        clear();
        int row, col;
        getmaxyx(stdscr, row, col);
        
        int start_y = row / 2 - 5;
        
        // Draw box for config
        int box_w = 40;
        int box_h = 12; // A bit taller
        int box_start_x = (col - box_w)/2;
        int box_start_y = start_y - 2;
        
        for(int x = box_start_x; x <= box_start_x + box_w; x++) {
            mvaddch(box_start_y, x, ACS_HLINE);
            mvaddch(box_start_y + box_h, x, ACS_HLINE);
        }
        for(int y = box_start_y; y <= box_start_y + box_h; y++) {
            mvaddch(y, box_start_x, ACS_VLINE);
            mvaddch(y, box_start_x + box_w, ACS_VLINE);
        }
        mvaddch(box_start_y, box_start_x, ACS_ULCORNER);
        mvaddch(box_start_y, box_start_x + box_w, ACS_URCORNER);
        mvaddch(box_start_y + box_h, box_start_x, ACS_LLCORNER);
        mvaddch(box_start_y + box_h, box_start_x + box_w, ACS_LRCORNER);
        
        mvprintw(box_start_y, col/2 - 7, "[ CONFIGURACOES ]");
        
        for (int i = 0; i < n_options; i++) {
            int y = start_y + i * 2;
            int x = col/2 - 12;
            
            if (i == highlight) attron(A_REVERSE);
            mvprintw(y, x, "%s", labels[i]);
            
            // Draw current value
            if (i == 0) mvaddch(y, x + 15, config.snakeHeadChar);
            if (i == 1) mvaddch(y, x + 15, config.snakeBodyChar);
            if (i == 2) mvaddch(y, x + 15, config.foodChar);
            if (i == 3) printw("%s", colorNames[config.snakeColor]);
            if (i == 4) printw("%s", colorNames[config.foodColor]);
            
            if (i == highlight) attroff(A_REVERSE);
        }
        
        mvprintw(box_start_y + box_h - 1, col/2 - 18, "ESQ/DIR para alterar | ENTER salvar");
        
        refresh();
        
        int c = getch();
        if (c == 27 || c == 10) break; // ESC or Enter to return
        
        if (c == KEY_UP && highlight > 0) highlight--;
        if (c == KEY_DOWN && highlight < n_options - 1) highlight++;
        
        if (c == KEY_LEFT || c == KEY_RIGHT) {
            int dir = (c == KEY_RIGHT) ? 1 : -1;
            
            if (highlight == 0) { // Head char
                int curIdx = 0;
                for(int k=0; k<n_chars; k++) if(availableChars[k] == config.snakeHeadChar) curIdx = k;
                curIdx = (curIdx + dir + n_chars) % n_chars;
                config.snakeHeadChar = availableChars[curIdx];
            }
            else if (highlight == 1) { // Body char
                int curIdx = 0;
                for(int k=0; k<n_chars; k++) if(availableChars[k] == config.snakeBodyChar) curIdx = k;
                curIdx = (curIdx + dir + n_chars) % n_chars;
                config.snakeBodyChar = availableChars[curIdx];
            }
            else if (highlight == 2) { // Food char
                int curIdx = 0;
                for(int k=0; k<n_chars; k++) if(availableChars[k] == config.foodChar) curIdx = k;
                curIdx = (curIdx + dir + n_chars) % n_chars;
                config.foodChar = availableChars[curIdx];
            }
            else if (highlight == 3) { // Snake Color
                config.snakeColor = (config.snakeColor + dir - 1 + 7) % 7 + 1;
            }
            else if (highlight == 4) { // Food Color
                config.foodColor = (config.foodColor + dir - 1 + 7) % 7 + 1;
            }
        }
    }
}
