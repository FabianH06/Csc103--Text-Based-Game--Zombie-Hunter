// MainMenu.h
// This has the menu functions we use for the main menu and the game screens

#ifndef MAINMENU_H
#define MAINMENU_H

#include <string>
#include <vector>
#include "raylib.h"

using namespace std;

// These are the special values chooseOption and showScreen can send back
// They are negative so we never mix them up with a real option number
const int WINDOW_CLOSED = -1;   // the player closed the window
const int BACK_TO_MENU = -2;    // the player pressed ESC during the game

// This loads our monospace font so the ASCII art lines up
// We have to call it after InitWindow
Font loadGameFont();

// This shows the text with the options in dashed boxes and returns the one the player picks
// We only pass true for isMainMenu on the main menu so it shows the controls and ignores ESC
int chooseOption(string text, vector<string> options, Font font, bool isMainMenu = false);

// This shows the text with no options until the player presses ESC or closes the window
int showScreen(string text, Font font);

#endif
