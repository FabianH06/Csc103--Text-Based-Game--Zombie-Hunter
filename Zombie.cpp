#include "Zombie.h"

void Zombie::Attack(Player* player) {
    player->TakeDamage(damage);
}

void Zombie::TakeDamage(int amount) {
    health = health - amount;

    if (health < 0) {
        health = 0;
    }
}

bool Zombie::IsAlive() {
    return health > 0;
}
