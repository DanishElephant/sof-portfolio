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
    return !team.empty();
}

Monster& Character::getActiveMonster() {
    return team[0];
}

void Character::eraseActiveMonster() {
    if (!team.empty()) {
        team.erase(team.begin());
    }
}

void Character::printTeam() const {
    for (int i = 0; i < team.size(); ++i) {
        std::cout << i + 1 << ". " << team[i].getName() 
                  << " (HP: " << team[i].getHp() << "/" << team[i].getFullHp()
                  << ", Strength: " << team[i].getStrength() << ")" << std::endl;
    }
}

int Character::getTeamSize() const {
    return team.size();
}