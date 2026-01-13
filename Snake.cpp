#include "Snake.hpp"

Snake::Snake(int startX, int startY) {
    head = {startX, startY};
    head2 = {startX, startY+1};
    dir = STOP;
    tail.clear();
}

void Snake::setDirection(Direction d) {
    dir = d;
}

void Snake::move() {
    // Logic from original:
    // Point prev = head;
    // ... shift tail ...
    // switch(dir) ...
    
    prevHead = head;
    Point prev = head;
    Point prev2;

    if (!tail.empty()) {
        prev2 = tail[0];
        tail[0] = prev;

        for (size_t i = 1; i < tail.size(); i++) {
            Point tmp = tail[i];
            tail[i] = prev2;
            prev2 = tmp;
        }
    }

    switch (dir) {
        case LEFT:  head.x--; break;
        case RIGHT: head.x++; break;
        case UP:    head.y--; break;
        case DOWN:  head.y++; break;
        default: break;
    }
}

void Snake::grow() {
    tail.push_back(prevHead);
}

bool Snake::checkSelfCollision() {
    for (auto &t : tail) {
        if (t.x == head.x && t.y == head.y)
            return true;
    }
    return false;
}

bool Snake::checkBoundaryCollision(int width, int height) {
    // if (head.x < 0 || head.x >= width || head.y < 0 || head.y >= height)
    if (head.x < 0  || head.y < 0 || head.y >= height)
        return true;
    return false;
}
