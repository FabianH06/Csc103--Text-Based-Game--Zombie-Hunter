// Player.cpp
// This has the code for the functions we declared in Player.h

#include "Player.h"

// This takes health away when the player gets hit
// We stop it at 0 so the health never shows a negative number
void Player::TakeDamage(int damage) {
    health = health - damage;

    if (health < 0) {
        health = 0;
    }
}

// This uses up one food and gives back 10 health
// It only works if there is food left
void Player::EatFood() {
    if (food > 0) {
        food--;
        Heal(10);
    }
}

// This puts a new item in the inventory
// We check first so the same item never shows up twice
void Player::AddItem(string item) {
    if (!HasItem(item)) {
        inventory.push_back(item);
    }
}

// This gives the player health back
// It caps at 100 so they can never go over full health
void Player::Heal(int amount) {
    health = health + amount;

    if (health > 100) {
        health = 100;
    }
}

// This tells us if the player still has any health left
bool Player::IsAlive() {
    return health > 0;
}

// This goes through the inventory one item at a time
// It sends back true as soon as it finds the item we are looking for
bool Player::HasItem(string item) {
    for (int i = 0; i < (int)inventory.size(); i++) {
        if (inventory[i] == item) {
            return true;
        }
    }
    return false;
}
