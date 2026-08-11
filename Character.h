#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <vector>
#include "Monster.h"

class Character {
    private:
        std::string name;
        std::vector<Monster> team;

    public:
        Character(std::string name);

        std::string getName() const;
        void addMonster(Monster m);
        void replaceMonster(int idx, Monster m);
        bool hasAliveMonsters() const;
        Monster& getActiveMonster();
        void eraseActiveMonster();
        void printTeam() const;
        int getTeamSize() const;
};

#endif