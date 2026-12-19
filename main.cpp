#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"
#include "MainMenu.h"
#include "Location.h"

using namespace std;

// This is the ASCII art title for the main menu
// We used a raw string here (the R"ART( ... )ART" part)
// It keeps everything between the parentheses exactly as typed
// That way the backslashes in the art don't need to be escaped
const string TITLE_ART = R"ART(
 ______________  _________ _____ _____   _   _ _   _ _   _ _____ ___________
|___  /  _  |  \/  || ___ \_   _|  ___| | | | | | | | \ | |_   _|  ___| ___ \
   / /| | | | .  . || |_/ / | | | |__   | |_| | | | |  \| | | | | |__ | |_/ /
  / / | | | | |\/| || ___ \ | | |  __|  |  _  | | | | . ` | | | |  __||    /
./ /__\ \_/ / |  | || |_/ /_| |_| |___  | | | | |_| | |\  | | | | |___| |\ \
\_____/\___/\_|  |_/\____/ \___/\____/  \_| |_/\___/\_| \_/ \_/ \____/\_| \_|
)ART";

// This runs the main game
// The player starts in Patient Room 1 and walks from room to room around the hospital
// Locked places (like the way out through the main exit) can't be entered until they get unlocked
// It returns true to go back to the main menu and false if the window was closed
bool playGame(Font font) {
    vector<Location> hospital = CreateHospital();
    int currentRoom = PATIENT_ROOM_1;

    while (true) {
        // This shows the room and waits for the player to pick where to go
        int choice = chooseOption(hospital[currentRoom].GetScreenText(), hospital[currentRoom].choices, font);

        if (choice == BACK_TO_MENU) {
            return true;    // ESC was pressed so we head back to the main menu
        }
        if (choice == WINDOW_CLOSED) {
            return false;   // the window was closed
        }

        int nextRoom = hospital[currentRoom].destinations[choice];

        // If that place is locked the player stays where they are and we show them why
        if (hospital[nextRoom].locked) {
            int result = chooseOption(hospital[nextRoom].lockedMessage, {"Step back"}, font);

            if (result == BACK_TO_MENU) {
                return true;
            }
            if (result == WINDOW_CLOSED) {
                return false;
            }
        } else {
            // It moves the player into the room they picked
            currentRoom = nextRoom;
        }
    }
}

int main() {

    //Opens up a window to display our running program on we made
    //we decided to cap it at 60 fps
    InitWindow(960, 540, "Zombie Hunter");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    //Loads the monospace font so the ASCII art lines up (it has to come after InitWindow)
    Font font = loadGameFont();

    //Main menu: keeps coming back here until the player picks Exit or closes the window
    bool running = true;
    while (running) {
        //true tells chooseOption this is the main menu so the controls show at the bottom and ESC does nothing
        int choice = chooseOption(TITLE_ART, {"Play", "Exit"}, font, true);

        if (choice == 0) {
            //Play: run the game and only come back to the main menu if playGame returns true
            bool windowStillOpen = playGame(font);
            if (!windowStillOpen) {
                running = false;
            }
        } else {
            //Exit (1) or the window was closed (WINDOW_CLOSED)
            running = false;
        }
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}