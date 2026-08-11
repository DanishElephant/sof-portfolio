#include "GameEngine.h"
#include <iostream>
#include <cstdlib>
#include <ctime>


GameEngine::GameEngine() {
    player = nullptr;
    srand(time(0)); // Seed til tilfældig start
    initEnemies();
}

GameEngine::~GameEngine() {
    if (player != nullptr) delete player;
}


void GameEngine::initEnemies() {
    enemyPool = {
        Monster("Horse", 4, 1),
        Monster("Weak Goblin", 4, 2),
        Monster("Strong Goblin", 8, 3),
        Monster("Stronger Goblin", 10, 4),
        Monster("Strongest Goblin", 15, 5),
        Monster("Monkey King", 30, 5),
        Monster("Unicorn", 50, 8),
        Monster("Dragon", 100, 10)
    };
}

void GameEngine::run() {
    mainMenu();
}

void GameEngine::mainMenu() {
    int choice = 0;
    while (choice != 2) {
        std::cout << "\n--- MAIN MENU ---\n";
        std::cout << "1. Create new character\n";
        std::cout << "2. Exit game\n";
        if (player != nullptr) {
            std::cout << "3. Go on adventure!\n";
        }
        
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::string name;
            std::cout << "Name your character: ";
            std::cin >> name;
            
            if (player != nullptr) delete player;
            player = new Character(name);
            player->addMonster(Monster("Horse", 4, 1));
            player->addMonster(Monster("Horse", 4, 1));
            
            std::cout << "Character '" << name << "' created!\n";
        } 
        else if (choice == 3 && player != nullptr) {
            adventureMenu();
        }
    }
}

void GameEngine::adventureMenu() {
    std::cout << "\n--- ADVENTURE ---\n";
    while (player->hasAliveMonsters()) {
        std::cout << "Choose an enemy to fight against:\n";
        for (int i = 0; i < enemyPool.size(); ++i) {
            std::cout << i + 1 << ". " << enemyPool[i].getName() 
                      << " (HP: " << enemyPool[i].getHp() 
                      << ", Strength: " << enemyPool[i].getStrength() << ")\n";
        }
        std::cout << "0. Exit to Main Menu\n";
    
        int choice;
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 0) break;
        if (choice > 0 && choice <= enemyPool.size()) {
            combatLoop(enemyPool[choice - 1]);
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
    
    if (!player->hasAliveMonsters()) {
        std::cout << "Your team has been defeated - returning to Main Menu...\n";
    }
}

void GameEngine::combatLoop(Monster enemy) {
    std::cout << "\nFight against " << enemy.getName() << " (HP: " << enemy.getHp() << ", Strength: " << enemy.getStrength() << ") begins!\n";
    
    bool isPlayerTurn = (rand() % 2 == 0); // Tilfældig start
    if (isPlayerTurn) std::cout << "Your turn!\n";
    else std::cout << "Enemy's turn!\n";

    while (enemy.isAlive() && player->hasAliveMonsters()) {
        Monster& activeMonster = player->getActiveMonster();
        
        if (isPlayerTurn) {
            std::cout << activeMonster.getName() << " attacks and deals " << activeMonster.getStrength() << " damage!\n";
            enemy.takeDamage(activeMonster.getStrength());
            std::cout << enemy.getName() << " HP is now " << enemy.getHp() << "/" << enemy.getFullHp() << "\n";

            if (!enemy.isAlive()) {
                std::cout << "You defeated " << enemy.getName() << "!\n";
                captureMonster(enemy);
            }
        } else {
            std::cout << enemy.getName() << " attacks your " << activeMonster.getName() << " and deals " << enemy.getStrength() << " damage!\n";
            activeMonster.takeDamage(enemy.getStrength());
            std::cout << activeMonster.getName() << " HP is now " << activeMonster.getHp() << "/" << activeMonster.getFullHp() << "\n";

            if (!activeMonster.isAlive()) {
                std::cout << "Your monster " << activeMonster.getName() << " was defeated!\n";
                player->eraseActiveMonster();
                if (player->hasAliveMonsters()) {
                    std::cout << "You send " << player->getActiveMonster().getName() << " in!\n";
                }
            }
        }
        isPlayerTurn = !isPlayerTurn; // Skift tur
    }
}

void GameEngine::captureMonster(Monster enemy) {
    char choice;
    std::cout << "Do you want to add " << enemy.getName() << " to your team? (Y/N): ";
    std::cin >> choice;
    
    if (choice == 'Y' || choice == 'y') {
        enemy.restoreHp();
        if (player->getTeamSize() < 4) {
            player->addMonster(enemy);
            std::cout << enemy.getName() << " was added to your team!\n";
        } else {
            std::cout << "Your team is full! Pick a monster to replace:\n";
            player->printTeam();

            int swapChoice;
            std::cout << "Swap (0 to cancel): ";
            std::cin >> swapChoice;

            if (swapChoice > 0 && swapChoice <= 4) {
                player->replaceMonster(swapChoice - 1, enemy);
                std::cout << "Monster swapped.\n";
            }
        }
    }
}