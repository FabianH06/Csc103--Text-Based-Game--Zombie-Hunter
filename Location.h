// Location.h
// This is one room in our hospital plus the numbers for every room

#ifndef LOCATION_H
#define LOCATION_H

#include <string>
#include <vector>

using namespace std;

// Every room has its own number so we can tell the rooms apart
// We use these numbers as the spot for each room in our hospital list
const int PATIENT_ROOM_1 = 0;
const int PATIENT_ROOM_2 = 1;
const int PATIENT_ROOM_3 = 2;
const int PATIENT_ROOM_4 = 3;
const int PATIENT_ROOM_5 = 4;
const int PATIENT_ROOM_6 = 5;
const int PATIENT_ROOM_7 = 6;
const int PATIENT_ROOM_8 = 7;
const int PATIENT_ROOM_9 = 8;
const int PATIENT_ROOM_10 = 9;
const int OPERATION_ROOM_1 = 10;
const int OPERATION_ROOM_2 = 11;
const int OPERATION_ROOM_3 = 12;
const int OPERATION_ROOM_4 = 13;
const int DOCTORS_OFFICE = 14;
const int BATHROOM_1 = 15;
const int BATHROOM_2 = 16;
const int KITCHEN = 17;
const int CAFETERIA = 18;
const int SECURITY_ROOM = 19;
const int FIRST_FLOOR_HALLWAY = 20;
const int SECOND_FLOOR_HALLWAY = 21;
const int MAIN_EXIT = 22;
const int SAFE_ZONE = 23;    // outside the main exit where the game ends
const int ROOM_COUNT = 24;   // how many locations there are in total

// This class holds everything about one room
// We make one of these for every place the player can go
class Location {
public:
    int id;
    string name;
    string description;
    string art;   // the ASCII art we draw for this room

    bool locked = false;    // a locked place cannot be entered until it gets unlocked
    string lockedMessage;   // what the player sees when they try to get in while it is locked

    // Each choice is the text on a button and the destination at the same spot is where it goes
    vector<string> choices;
    vector<int> destinations;

    // This puts the art and the name and the description together for the screen
    string GetScreenText();
};

// This builds all the rooms and hallways and connects them together
vector<Location> CreateHospital();

#endif
