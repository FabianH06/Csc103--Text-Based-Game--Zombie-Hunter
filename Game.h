// Game.h
// This lets main start the game without knowing how the game works inside

#ifndef GAME_H
#define GAME_H

#include "MainMenu.h"

// This runs one whole playthrough from the first room to the ending
// It sends back false only if the player closed the window so main knows to stop
bool playGame(Font font);

#endif
