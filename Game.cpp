#include "Game.hpp"
#include <ncurses.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

Game::Game(int w, int h, int lvl, GameConfig cfg) 
    : snake(w/2, h/2), width(w), height(h), level(lvl), config(cfg) {
    setup();
}

void Game::setup() {
    gameOver = false;
    score = 0;
    snake.setDirection(STOP);
    
    createObstacles();
    spawnFood();
}

void Game::createObstacles() {
    obstacles.clear();
    if (level == 2) {
        for (int i = 10; i < 30; i++) {
            obstacles.push_back({i, 6});
            obstacles.push_back({i, 13});
        }
    }
}

void Game::spawnFood() {
    food = { rand() % (width - 2) + 1, rand() % (height - 2) + 1 };
    // foods.push_back(food);
}

void Game::processInput() {
    int ch = getch();
    if (ch == ERR) return;

    switch (ch) {
        case 'a': snake.setDirection(LEFT);  break;
        case 'd': snake.setDirection(RIGHT); break;
        case 'w': snake.setDirection(UP);    break;
        case 's': snake.setDirection(DOWN);  break;
        case 'q': gameOver = true; break;
    }
}

void Game::update() {
    snake.move();

    if (snake.checkBoundaryCollision(width, height) || snake.checkSelfCollision()) {
        gameOver = true;
    }

    // Check collision with obstacles
    for (auto &o : obstacles) {
        if (o.x == snake.head.x && o.y == snake.head.y) {
            gameOver = true;
        }
    }

    // Check collision with food
    if (snake.head.x == food.x && snake.head.y == food.y) {
        score += 10;
        spawnFood();

        snake.grow();
        spawnFood();
    }
    //condição para nivel 1
    if(snake.head.x > width + 1) snake.head.x = snake.head.x - width -1;
    if(snake.head.x < 0) snake.head.x = snake.head.x + width + 1;    
    // if(snake.head.y > height + 1) snake.head.y = snake.head.y - height -1;
    // if(snake.head.y < 0) snake.head.y = snake.head.y + height + 1;

}

void Game::render() {
    clear();

    // Bordas (Branco padrao ou cor especifica)
    attron(COLOR_PAIR(4)); // Branco
    for (int i = 0; i <= width * 2; i++)
        mvaddch(0, i, '#');
    for (int i = 0; i <= width * 2; i++)
        mvaddch(height + 1, i, '#');
        
    for (int y = 0; y < height; y++) {
        mvaddch(y + 1, 0, 'ł');
        mvaddch(y + 1, width * 2, ' ');
    }
    attroff(COLOR_PAIR(7));

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int drawX = x*2 + 1;
            int drawY = y + 1;

            if (x == snake.head.x && y == snake.head.y) {
                attron(COLOR_PAIR(config.snakeColor));
                mvaddch(drawY, drawX, config.snakeHeadChar);
                attroff(COLOR_PAIR(config.snakeColor));
            }
            else if (x == food.x && y == food.y) {
                attron(COLOR_PAIR(config.foodColor));
                mvaddch(drawY, drawX, config.foodChar);
                attroff(COLOR_PAIR(config.foodColor));
            }
            else {
                bool printed = false;

                for (auto &t : snake.tail)
                    if (t.x == x && t.y == y) {
                        attron(COLOR_PAIR(config.snakeColor));
                        mvaddch(drawY, drawX, config.snakeBodyChar);
                        attroff(COLOR_PAIR(config.snakeColor));
                        printed = true;
                        break;
                    }

                for (auto &o : obstacles)
                    if (o.x == x && o.y == y) {
                        attron(COLOR_PAIR(1)); // Obstaculos em vermelho
                        mvaddch(drawY, drawX, 'X');
                        attroff(COLOR_PAIR(1));
                        printed = true;
                        break;
                    }

                if (!printed)
                    mvaddch(drawY, drawX, ' ');
            }
        }
    }

    mvprintw(height + 3, 0, "Nivel: %d | Score: %d | WASD move | Q sai", level, score);
    refresh();
}

void Game::run() {
    int delay = (level == 1) ? 120000 : 80000;
    
    while (!gameOver) {
        render();
        processInput();
        update();
        usleep(delay);
    }
    
    clear();
    mvprintw(5, 5, "GAME OVER");
    mvprintw(6, 5, "Score final: %d", score);
    mvprintw(8, 5, "Pressione qualquer tecla...");
    nodelay(stdscr, FALSE);
    getch();
}
