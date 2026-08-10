#include "Character.h"
#include <iostream>


Character::Character(std::string name) : name(name) {}


std::string Character::getName() const { 
    return name; 
}

void Character::addMonster(Monster m) {
    if (team.size() < 4) {
        team.push_back(m);
    }
}

void Character::replaceMonster(int idx, Monster m) {
    if (idx >= 0 && idx < team.size()) {
        team[idx] = m;
    }
}

bool Character::hasAliveMonsters() const {
    for (const Monster& monster : team) {
        if (monster.isAlive()) {
            return true;
        }
    }
    return false;
}

Monster* Character::getActiveMonster() {
    for (Monster& monster : team) {
        if (monster.isAlive()) {
            return &monster;
        }
    }
    return nullptr;
}

void Character::printTeam() const {
    for (int i = 0; i < team.size(); ++i) {
        std::cout << i + 1 << ". " << team[i].getName() << " (HP: " << team[i].getHp() << ", Strength: " << team[i].getStrength() << ")" << std::endl;
    }
}

int Character::getTeamSize() const {
    return team.size();
}