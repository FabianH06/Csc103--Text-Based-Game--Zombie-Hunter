// Zombie.cpp
// This has the code for the functions we declared in Zombie.h

#include "Zombie.h"

// This makes the zombie hit the player
// We pass a pointer so it changes the real player and not a copy
void Zombie::Attack(Player* player) {
    player->TakeDamage(damage);
}

// This takes health away from the zombie when the player hits it
// It stops at 0 just like it does for the player
void Zombie::TakeDamage(int amount) {
    health = health - amount;

    if (health < 0) {
        health = 0;
    }
}

// This tells us if the zombie is still standing
bool Zombie::IsAlive() {
    return health > 0;
}
