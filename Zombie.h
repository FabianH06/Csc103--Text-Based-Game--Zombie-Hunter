#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <string>
#include <vector>
#include "Player.h"

using namespace std;

class Zombie {
public:
    string name;
    int health;
    int damage;

    void Attack(Player* player);
    void TakeDamage(int amount);
    bool IsAlive();
};

#endif
