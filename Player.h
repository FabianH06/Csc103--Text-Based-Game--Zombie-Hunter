#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

using namespace std;

class Player {
public:
    int health = 100;
    int food = 3;
    int ammo = 6;

    vector<string> inventory;

    void TakeDamage(int damage);
    void EatFood();
    void AddItem(string item);
    void Heal(int amount);
    bool IsAlive();
};

#endif
