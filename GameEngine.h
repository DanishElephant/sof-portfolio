#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include "Character.h"
#include <vector>

class GameEngine {
private:
    Character* player;
    std::vector<Monster> enemyDatabase;
    
    void initEnemies();
    void mainMenu();
    void adventureMenu();
    void combatLoop(Monster enemy);
    void captureMonster(Monster enemy);

public:
    GameEngine();
    ~GameEngine();
    void run();
};

#endif