#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include "Commons.hpp"
#include "Snake.hpp"

class Game {
private:
    Snake snake;
    Point food;
    std::vector<Point> obstacles;
    std::vector<Point> foods;
    int score;
    int level;
    bool gameOver;
    int width;
    int height;
    GameConfig config;

    void setup();
    void processInput();
    void update();
    void render();
    void spawnFood();
    void createObstacles();

public:
    Game(int w, int h, int lvl, GameConfig cfg);
    void run();
};

#endif
