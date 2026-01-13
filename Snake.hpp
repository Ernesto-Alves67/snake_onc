#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <vector>
#include <cstdlib>
#include "Commons.hpp"

class Snake {
private:
    Point prevTailPos; // To store position for growing if needed (actually simplified logic for modularity)
    Point prevHead;    // Needed for growth logic similar to original

public:
    Point head;
    Point head2;
    std::vector<Point> tail;
    Direction dir;

    Snake(int startX, int startY);
    void setDirection(Direction d);
    void move();
    void grow();
    bool checkSelfCollision();
    bool checkBoundaryCollision(int width, int height);
};

#endif
