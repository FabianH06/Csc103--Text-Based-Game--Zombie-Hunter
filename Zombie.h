// Zombie.h
// This is the class for the infected the player has to fight

#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <string>
#include <vector>
#include "Player.h"

using namespace std;

// Every zombie has a name and its own health and how hard it hits
// We make a new one on the heap for each fight and delete it after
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
