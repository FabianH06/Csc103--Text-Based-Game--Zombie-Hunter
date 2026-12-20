// main.cpp
// This is where our program starts and where the main menu lives

#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"
#include "MainMenu.h"
#include "Location.h"
#include "Game.h"
#include <cstdlib>
#include <ctime>

using namespace std;

// This is the ASCII art title for the main menu
// We used a raw string here so everything between the parentheses stays exactly as typed
// That way the backslashes in the art do not need to be escaped
const string TITLE_ART = R"ART(
 ______________  _________ _____ _____   _   _ _   _ _   _ _____ ___________
|___  /  _  |  \/  || ___ \_   _|  ___| | | | | | | | \ | |_   _|  ___| ___ \
   / /| | | | .  . || |_/ / | | | |__   | |_| | | | |  \| | | | | |__ | |_/ /
  / / | | | | |\/| || ___ \ | | |  __|  |  _  | | | | . ` | | | |  __||    /
./ /__\ \_/ / |  | || |_/ /_| |_| |___  | | | | |_| | |\  | | | | |___| |\ \
\_____/\___/\_|  |_/\____/ \___/\____/  \_| |_/\___/\_| \_/ \_/ \____/\_| \_|
)ART";

int main() {

    // We seed rand with the time so the zombies and the radio are different every game
    // Then we open the window and cap it at 60 fps and turn off the default ESC close
    srand(time(nullptr));
    InitWindow(1100, 680, "Zombie Hunter");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    // This loads the monospace font so the ASCII art lines up
    // It has to come after InitWindow or it will not work
    Font font = loadGameFont();

    // This is the main menu loop
    // It keeps coming back here until the player picks Exit or closes the window
    bool running = true;
    while (running) {
        // We pass true so chooseOption knows this is the main menu and shows the controls at the bottom
        int choice = chooseOption(TITLE_ART + "\nEscape the hospital. Find supplies and restore the radio.", {"Play", "Exit"}, font, true);

        if (choice == 0) {
            // Play runs the game and we only come back to the menu if the window is still open
            bool windowStillOpen = playGame(font);
            if (!windowStillOpen) {
                running = false;
            }
        } else {
            // This is either the Exit button or the window being closed so we stop the loop
            running = false;
        }
    }

    // We free our font if it is not the built in one and then close the window
    if (font.texture.id != GetFontDefault().texture.id) {
        UnloadFont(font);
    }
    CloseWindow();
    return 0;
}
