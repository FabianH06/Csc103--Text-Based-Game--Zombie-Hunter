// Survival.h
// This holds the progress for one new game and the rooms come from Location.cpp

#ifndef SURVIVAL_H
#define SURVIVAL_H

#include "Location.h"
#include "Player.h"
#include "Zombie.h"

// This class is one whole playthrough
// We keep the player and the hospital and which rooms were searched or cleared all in one place
class Survival {
public:
    Player player;
    vector<Location> hospital;
    vector<bool> searched;
    vector<bool> cleared;
    int currentRoom = PATIENT_ROOM_1;
    int steps = 0;
    string message;   // the last thing that happened which we show under the room

    // These are everything the game can do while the player walks around
    Survival();
    void Move(int room);
    void Search();
    void Eat();
    void UseMedicine();
    bool CanRepairRadio();
    void UnlockExit();
    string GetStats();
    string GetEnding();
    Zombie* CreateZombie();
    string Attack(Zombie* zombie, bool shoot);
};

#endif
