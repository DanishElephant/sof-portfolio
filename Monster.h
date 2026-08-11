#ifndef MONSTER_H
#define MONSTER_H

#include <string>

class Monster {
    private:
        std::string name;
        int hp;
        int fullHp;
        int strength;

    public:
        Monster(std::string name, int hp, int strength);

        std::string getName() const;
        int getHp() const;
        int getFullHp() const;
        int getStrength() const;

        bool isAlive() const;
        void takeDamage(int damage);
        void restoreHp();
};

#endif