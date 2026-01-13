#ifndef COMMONS_HPP
#define COMMONS_HPP

const int WIDTH = 40;
const int HEIGHT = 20;

enum Direction { STOP, LEFT, RIGHT, UP, DOWN };

struct Point {
    int x, y;
};

struct GameConfig {
    char snakeHeadChar;
    char snakeBodyChar;
    char foodChar;
    int snakeColor; // 1 to 7 (ncurses colors)
    int foodColor;  // 1 to 7
};

#endif
