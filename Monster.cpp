#include "Monster.h"


Monster::Monster(std::string name, int hp, int strength) : name(name), hp(hp), fullHp(hp), strength(strength) {}


std::string Monster::getName() const {
    return name;
}

int Monster::getHp() const {
    return hp;
}

int Monster::getFullHp() const {
    return fullHp;
}

int Monster::getStrength() const {
    return strength;
}


bool Monster::isAlive() const {
    return hp > 0;
}

void Monster::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) {
        hp = 0;
    }
}

void Monster::restoreHp() {
    hp = fullHp;
}