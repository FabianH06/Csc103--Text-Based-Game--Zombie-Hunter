// Survival.cpp
// This has the code for the functions we declared in Survival.h
// It keeps track of everything that changes while the player goes through the hospital

#include "Survival.h"
#include <cstdlib>

// This sets up a brand new game
// We build the hospital and mark every room as not searched and not cleared and the player starts with a knife
Survival::Survival() {
    hospital = CreateHospital();
    searched = vector<bool>(ROOM_COUNT, false);
    cleared = vector<bool>(ROOM_COUNT, false);
    player.AddItem("Pocket knife");
    message = "Find a way out before the hospital overwhelms you.";
}

// This moves the player into another room
// If that room is locked we show its locked message and they stay where they are
void Survival::Move(int room) {
    if (hospital[room].locked) {
        message = hospital[room].lockedMessage;
        return;
    }

    // We count every move and clear out the old message
    currentRoom = room;
    steps++;
    message = "";

    // Every 5 moves the player eats a ration on their own
    // If they have no food left they lose health instead
    if (steps % 5 == 0) {
        if (player.food > 0) {
            player.food--;
            message = "You ate a ration while walking.";
        } else {
            player.TakeDamage(6);
            message = "You are exhausted. Lost 6 health.";
        }
    }
}

// This searches the room the player is in and gives them whatever is hidden there
// Each room can only be searched once so we mark it right away
void Survival::Search() {
    if (searched[currentRoom]) {
        message = "You already searched this room.";
        return;
    }
    searched[currentRoom] = true;

    // Every room has its own loot
    // The badge and the battery and the instructions are the 3 parts we need for the radio
    if (currentRoom == PATIENT_ROOM_1) {
        player.food += 2;
        message = "Found two emergency rations in your bedside drawer.";
    } else if (currentRoom == PATIENT_ROOM_2) {
        player.medicine++;
        message = "Found a sealed first aid kit under the mattress frame.";
    } else if (currentRoom == PATIENT_ROOM_3) {
        player.ammo += 3;
        message = "Found three rounds in an abandoned guard's bag.";
    } else if (currentRoom == PATIENT_ROOM_4) {
        player.AddItem("Staff badge");
        message = "A staff badge is clipped to the wheelchair.";
    } else if (currentRoom == PATIENT_ROOM_5) {
        player.AddItem("Survivor rescued");
        message = "A nurse hides behind the chairs. She joins you.";
    } else if (currentRoom == PATIENT_ROOM_6) {
        player.medicine++;
        message = "Found a first aid kit beside the window.";
    } else if (currentRoom == PATIENT_ROOM_7) {
        player.ammo += 4;
        message = "Found four rounds in a fallen security pouch.";
    } else if (currentRoom == PATIENT_ROOM_8) {
        player.food += 3;
        message = "Found three sealed meals on the food tray.";
    } else if (currentRoom == PATIENT_ROOM_9) {
        player.medicine++;
        message = "Found a medkit beside the monitor.";
    } else if (currentRoom == PATIENT_ROOM_10) {
        player.AddItem("Patient records");
        message = "Found patient records that may help explain the outbreak.";
    } else if (currentRoom == OPERATION_ROOM_1) {
        player.medicine += 2;
        message = "Took two first aid kits from a supply cabinet.";
    } else if (currentRoom == OPERATION_ROOM_2) {
        player.ammo += 3;
        message = "Found three rounds near the abandoned equipment.";
    } else if (currentRoom == OPERATION_ROOM_3) {
        player.AddItem("Battery");
        message = "Recovered a working backup battery from the monitor.";
    } else if (currentRoom == OPERATION_ROOM_4) {
        player.AddItem("Protective vest");
        message = "Found a protective vest. Zombie damage is reduced.";
    } else if (currentRoom == DOCTORS_OFFICE) {
        player.AddItem("Override instructions");
        message = "The doctor's note explains the emergency radio override.";
    } else if (currentRoom == BATHROOM_1 || currentRoom == BATHROOM_2) {
        player.medicine++;
        message = "Found a first aid kit in the cabinet.";
    } else if (currentRoom == KITCHEN) {
        player.food += 5;
        message = "Found five sealed cans in the pantry.";
    } else if (currentRoom == CAFETERIA) {
        player.food += 4;
        message = "Found four unopened meals.";
    } else if (currentRoom == SECURITY_ROOM) {
        player.ammo += 6;
        message = "Found six rounds. The radio needs a badge, battery and instructions.";
    }
}

// This lets the player eat one food to get some health back
// We only let them eat if they have food and are not already at full health
void Survival::Eat() {
    if (player.food > 0 && player.health < 100) {
        player.EatFood();
        message = "You ate a ration and recovered up to 10 health.";
    } else {
        message = "No food available, or your health is already full.";
    }
}

// This uses up one medkit and heals a lot more than food does
// It works the same way as eating so it does nothing at full health
void Survival::UseMedicine() {
    if (player.medicine > 0 && player.health < 100) {
        player.medicine--;
        player.Heal(35);
        message = "You used a medkit and recovered up to 35 health.";
    } else {
        message = "No medkits available, or your health is already full.";
    }
}

// This checks if the player has all 3 parts needed to fix the radio
bool Survival::CanRepairRadio() {
    return player.HasItem("Staff badge") && player.HasItem("Battery")
        && player.HasItem("Override instructions");
}

// This runs once the radio is fixed
// We give the player the exit key and unlock the doors to the safe zone
void Survival::UnlockExit() {
    if (CanRepairRadio()) {
        player.AddItem("Exit key");
        hospital[SAFE_ZONE].locked = false;
        hospital[MAIN_EXIT].description = "You have the key to the chains. An infected guards the exit.";
        message = "Radio online! A guard tells you where the exit key is hidden.";
    }
}

// This builds the stats line we show at the top of every screen
// It has health and food and ammo and medkits plus the number of moves and if the radio is on
string Survival::GetStats() {
    string stats = "HP: " + to_string(player.health) + "/100"
        + "   FOOD: " + to_string(player.food)
        + "   AMMO: " + to_string(player.ammo)
        + "   MEDKITS: " + to_string(player.medicine);
    return stats + "\nMoves: " + to_string(steps)
        + "   Radio: " + (player.HasItem("Exit key") ? "ONLINE" : "OFFLINE");
}

// This picks which ending the player gets
// If they died it is game over and if they escaped we add extra lines for the nurse and the records
string Survival::GetEnding() {
    if (!player.IsAlive()) {
        return "GAME OVER\nThe infection claimed another survivor.";
    }
    string ending = "YOU ESCAPED!\nThe rescue team meets you outside the hospital.";
    if (player.HasItem("Survivor rescued")) {
        ending += "\nThe nurse makes it out with you.";
    }
    if (player.HasItem("Patient records")) {
        ending += "\nThe records give the doctors a lead on the outbreak.";
    }
    return ending;
}

// This makes the zombie for the room the player is in
// We make it with new so fight can delete it when it is over and rooms with no zombie just give back nullptr
Zombie* Survival::CreateZombie() {
    if (cleared[currentRoom]) {
        return nullptr;
    }
    Zombie* zombie = nullptr;

    // Walkers are the weakest and Runners hit harder
    // Brutes are the toughest and they guard the security room and the main exit
    if (currentRoom == PATIENT_ROOM_3 || currentRoom == PATIENT_ROOM_5
        || currentRoom == PATIENT_ROOM_7 || currentRoom == CAFETERIA) {
        zombie = new Zombie;
        zombie->name = "Walker";
        zombie->health = 35;
        zombie->damage = 8;
    } else if (currentRoom == OPERATION_ROOM_2 || currentRoom == OPERATION_ROOM_3
        || currentRoom == PATIENT_ROOM_10) {
        zombie = new Zombie;
        zombie->name = "Runner";
        zombie->health = 40;
        zombie->damage = 12;
    } else if (currentRoom == SECURITY_ROOM || currentRoom == MAIN_EXIT) {
        zombie = new Zombie;
        zombie->name = "Brute";
        zombie->health = 65;
        zombie->damage = 15;
    }

    // The vest makes every zombie hit a little softer
    if (zombie != nullptr && player.HasItem("Protective vest")) {
        zombie->damage -= 4;
    }
    return zombie;
}

// This is one turn of a fight
// Shooting hits harder and more often but it uses up ammo while the knife is free
string Survival::Attack(Zombie* zombie, bool shoot) {
    if (shoot && player.ammo == 0) {
        return "No ammunition left. Try your knife.";
    }
    int chance = 75;
    int damage = 18;
    if (shoot) {
        player.ammo--;
        chance = 85;
        damage = 35;
    }

    // We use rand to decide if the attack lands
    string result;
    if (rand() % 100 < chance) {
        zombie->TakeDamage(damage);
        result = "You hit the infected for " + to_string(damage) + " damage.";
    } else {
        result = "Your attack missed.";
    }

    // If the zombie is still standing it hits back
    // If it is dead we mark the room as cleared so it does not come back
    if (zombie->IsAlive()) {
        zombie->Attack(&player);
        result += "\nYou lost " + to_string(zombie->damage) + " health.";
    } else {
        cleared[currentRoom] = true;
        result += "\nThe infected is defeated.";
    }
    return result;
}
