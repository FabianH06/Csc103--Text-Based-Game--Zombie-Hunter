// Game.cpp
// This runs the actual game once the player picks Play on the main menu
// It uses our chooseOption function so every screen looks the same as the main menu

#include "Game.h"
#include "Survival.h"
#include <cstdlib>

// This is the zombie we show during every fight
// We used a raw string again so the backslashes in the art stay the way we typed them
const string ZOMBIE_ART = R"ART(
       .------.
      / x    x \
     |    ^     |
     |  _---_   |
      \________/
         |  |
      /--|  |--\
         /  \
)ART";

// This is the fight screen where the player goes up against one zombie
// It sends back 1 if we win and 0 if we run away and a negative number if the player hits ESC or closes the window
int fight(Survival* game, Font font) {
    // We ask the game for a zombie and if this room has none or it was already cleared we just count it as a win
    Zombie* zombie = game->CreateZombie();
    if (zombie == nullptr) {
        return 1;
    }

    string result = "An infected blocks your way!";
    int outcome = 0;

    // This keeps the fight going until either the player or the zombie runs out of health
    // Every turn we redraw the stats and the zombie art with what happened last turn under it
    while (game->player.IsAlive() && zombie->IsAlive()) {
        string text = game->GetStats() + "\n\n" + ZOMBIE_ART
            + "\n" + zombie->name + " | HP: " + to_string(zombie->health)
            + "\n" + result;
        int choice = chooseOption(text, {"Shoot", "Knife attack", "Retreat"}, font);

        // If the player pressed ESC or closed the window we stop the fight right away
        if (choice < 0) {
            outcome = choice;
            break;
        }

        // Retreat ends the fight but the zombie stays in the room for next time
        if (choice == 2) {
            game->message = "You backed away. The infected is still there.";
            break;
        }

        // Choice 0 is the gun and choice 1 is the knife so we pass true only when they shoot
        // If that hit finishes the zombie off we save the result and mark it as a win
        result = game->Attack(zombie, choice == 0);
        if (!zombie->IsAlive()) {
            game->message = result;
            outcome = 1;
        }
    }

    // The zombie was made with new so we delete it here once the fight is over
    delete zombie;
    return outcome;
}

// This is our game within a game where the player tunes the radio
// They get 4 guesses for each of the 3 channels and the radio tells them if they are too high or too low
int repairRadio(Survival* game, Font font) {
    // If they already have the key there is nothing left to fix
    if (game->player.HasItem("Exit key")) {
        game->message = "The radio is already working.";
        return 1;
    }

    // The radio only works once they have all 3 parts so this tells them what is still missing
    if (!game->CanRepairRadio()) {
        game->message = "Need: staff badge (patient ward), battery (surgery),\n"
            "and override instructions (doctor's office).";
        return 0;
    }

    // This makes the buttons 1 through 9 plus a Cancel button at the end
    vector<string> frequencies;
    for (int i = 1; i <= 9; i++) {
        frequencies.push_back(to_string(i));
    }
    frequencies.push_back("Cancel");

    // We go through the 3 channels one at a time
    // Each one gets its own random number from rand so it is different every time you play
    for (int channel = 1; channel <= 3; channel++) {
        int secret = rand() % 9 + 1;
        int guesses = 4;
        bool tuned = false;
        string hint = "Choose a frequency between 1 and 9.";

        // This keeps asking for a guess until they get it right or run out of tries
        while (guesses > 0 && !tuned) {
            string text = "EMERGENCY RADIO OVERRIDE\n\nChannel "
                + to_string(channel) + " of 3\nAttempts: "
                + to_string(guesses) + "\n" + hint;
            int choice = chooseOption(text, frequencies, font);

            // ESC or closing the window gets passed back up
            if (choice < 0) {
                return choice;
            }

            // The 10th button is Cancel so we leave the radio without fixing it
            if (choice == 9) {
                game->message = "Radio calibration cancelled.";
                return 0;
            }

            // The buttons start at 0 so we add 1 to get the number they picked
            // Then we check it against the secret number and give them a hint
            int guess = choice + 1;
            guesses--;
            if (guess == secret) {
                tuned = true;
            } else if (guess < secret) {
                hint = "Frequency " + to_string(guess) + " is too low.";
            } else {
                hint = "Frequency " + to_string(guess) + " is too high.";
            }
        }

        // If they ran out of guesses on this channel they have to start the whole radio over
        if (!tuned) {
            game->message = "Calibration failed. Try again with new frequencies.";
            return 0;
        }
    }

    // All 3 channels got tuned so we give them the key and unlock the exit
    game->UnlockExit();
    return 1;
}

// This shows everything the player is carrying
// From here they can also eat food or use a medkit to get health back
int showInventory(Survival* game, Font font) {
    // We list each item on its own line under the stats
    string text = game->GetStats() + "\n\nINVENTORY\n";
    for (int i = 0; i < (int)game->player.inventory.size(); i++) {
        text += "- " + game->player.inventory[i] + "\n";
    }

    // Eat and Use medkit do their thing and Back just goes back to the room
    int choice = chooseOption(text, {"Eat food", "Use medkit", "Back"}, font);
    if (choice == 0) {
        game->Eat();
    } else if (choice == 1) {
        game->UseMedicine();
    }
    return choice;
}

// This is the main loop of our game where the player walks around the hospital
// It keeps going until they die or make it out to the safe zone
int runHospital(Survival* game, Font font) {
    while (game->player.IsAlive() && game->currentRoom != SAFE_ZONE) {
        // We start with the places this room leads to
        // travelCount lets us tell later if they picked a place or one of the extra buttons
        int room = game->currentRoom;
        vector<string> options = game->hospital[room].choices;
        int travelCount = (int)options.size();

        // Hallways and the main exit have nothing to search so only real rooms get that button
        // We use negative 10 for buttons that are not there since chooseOption never sends that back
        bool canSearch = room != FIRST_FLOOR_HALLWAY
            && room != SECOND_FLOOR_HALLWAY && room != MAIN_EXIT;
        int searchOption = -10;
        int repairOption = -10;

        // Search only shows up if they have not searched this room yet
        if (canSearch && !game->searched[room]) {
            searchOption = (int)options.size();
            options.push_back("Search room");
        }

        // The security room gets a Repair radio button until the radio is fixed
        if (room == SECURITY_ROOM && !game->player.HasItem("Exit key")) {
            repairOption = (int)options.size();
            options.push_back("Repair radio");
        }

        // Every room has an Inventory button at the end
        int inventoryOption = (int)options.size();
        options.push_back("Inventory");

        // This puts the stats on top then the room and then any message from the last thing they did
        string text = game->GetStats() + "\n\n"
            + game->hospital[room].GetScreenText();
        if (!game->message.empty()) {
            text += "\n\n" + game->message;
        }

        int choice = chooseOption(text, options, font);
        if (choice < 0) {
            return choice;
        }

        if (choice == inventoryOption) {
            // This opens the inventory screen
            int result = showInventory(game, font);
            if (result < 0) {
                return result;
            }
        } else if (choice == searchOption || choice == repairOption) {
            // Searching and fixing the radio both make them fight whatever is in the room first
            // They only get to search or use the radio if they win and are still alive
            int result = fight(game, font);
            if (result < 0) {
                return result;
            }
            if (result == 1 && game->player.IsAlive()) {
                if (choice == searchOption) {
                    game->Search();
                } else {
                    result = repairRadio(game, font);
                    if (result < 0) {
                        return result;
                    }
                }
            }
        } else if (choice < travelCount) {
            // They picked a place to go so we look up where that button leads
            int next = game->hospital[room].destinations[choice];

            // Once the exit is unlocked a zombie guards the doors and they have to beat it to leave
            // If they run away or die we skip the move and go back to the top of the loop
            if (next == SAFE_ZONE && !game->hospital[next].locked) {
                int result = fight(game, font);
                if (result < 0) {
                    return result;
                }
                if (result != 1 || !game->player.IsAlive()) {
                    continue;
                }
            }
            game->Move(next);
        }
    }

    // The loop is over so we show the ending and a button back to the main menu
    return chooseOption(game->GetEnding() + "\n\n" + game->GetStats(),
        {"Main menu"}, font);
}

// This is what main calls when the player picks Play
// We make a new Survival on the heap so every game starts fresh and delete it when they are done
bool playGame(Font font) {
    Survival* game = new Survival;
    int result = runHospital(game, font);
    delete game;

    // We only tell main the window closed if that is what actually happened
    return result != WINDOW_CLOSED;
}
