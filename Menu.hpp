#ifndef MENU_HPP
#define MENU_HPP

#include "Commons.hpp"

class Menu {
public:
    Menu();
    int show(GameConfig& config); 
private:
    void showConfig(GameConfig& config);
};

#endif
