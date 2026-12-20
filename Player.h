// Player.h
// This is the class for the person you play as

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

using namespace std;

// This keeps track of everything about the player that changes while they play
// We start them with full health and a few supplies so they have a fair shot
class Player {
public:
    int health = 100;
    int food = 3;
    int ammo = 6;
    int medicine = 1;

    // This is the list of special items they are carrying like the badge or the battery
    vector<string> inventory;

    // These are the things the player can do or have done to them
    void TakeDamage(int damage);
    void EatFood();
    void AddItem(string item);
    bool HasItem(string item);
    void Heal(int amount);
    bool IsAlive();
};

#endif
