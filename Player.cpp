#include "Player.h"

void Player::TakeDamage(int damage) {
    health = health - damage;

    if (health < 0) {
        health = 0;
    }
}

void Player::EatFood() {
    if (food > 0) {
        food--;
        Heal(10);
    }
}

void Player::AddItem(string item) {
    inventory.push_back(item);
}

void Player::Heal(int amount) {
    health = health + amount;

    if (health > 100) {
        health = 100;
    }
}

bool Player::IsAlive() {
    return health > 0;
}
