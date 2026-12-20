// Location.cpp
// This builds the rooms and hallways of our hospital and connects them together
// Each room only leads back to the hallway on its floor and the hallways connect with the stairs

#include "Location.h"
#include <cctype>

using namespace std;

// ASCII art for each kind of room
// Rooms of the same kind share the same art
// Each one is a raw string just like the title in main

const string PATIENT_ROOM_ART = R"ART(
 [__]                          .--------.
  ||    _                      |_/\_/\_ |
  ||   | |___________________  '--------'
  ||   | |(__) ~~~~~~~~~~~~~~|      ||
  ||   |_|___________________|      ||
  ||    |                   |       ||
 /__\   o                   o      /__\
)ART";

const string OPERATION_ROOM_ART = R"ART(
          .-----||-----.
         (______________)
           '  '  '  '  '
   ________________________      _______
  |________________________|    |_X__X__|
       |              |            ||
     __|__          __|__         _||_
)ART";

const string DOCTORS_OFFICE_ART = R"ART(
  .---------.                   ______
  | DIPLOMA |      .------.    |  __  |
  '---------'      | ~~~~ |    | |__| |
                   '--..--'    |  __  |
  ________________ _||_ ____   | |__| |
 |__________________________|  |  __  |
  ||                      ||   |_|__|_|
)ART";

const string BATHROOM_ART = R"ART(
   .-------.            ________
   |  /    |           |________|
   | /   / |           |________|
   '-------'           (________)
  ____\_/____           \      /
 |___________|           \____/
     |   |                |__|
)ART";

const string KITCHEN_ART = R"ART(
  _______        ~   ~     ~   ~
 |   |   |      .-----.   .-----.
 |   |   |   ___|_____|___|_____|___
 |  =|=  |  |   o     o     o     o |
 |   |   |  |  _______     _______  |
 |   |   |  | |_______|   |_______| |
 |___|___|  |_______________________|
)ART";

const string CAFETERIA_ART = R"ART(
   .-------------------------------.
   |  M E N U   *  SOUP  *  PIE    |
   '-------------------------------'
    ______         ______         ______
 h |_[]___| h   h |___[]_| h   h |_[]___| h
     |  |           |  |           |  |
)ART";

const string SECURITY_ROOM_ART = R"ART(
  .------.------.------.------.
  | :::: |  /\  | .--. |  ##  |
  |------+------+------+------|
  |  ..  | [__] | REC* | ---- |
  '------'------'------'------'
  ____________[______]__________
 |______________________________|
)ART";


const string MAIN_EXIT_ART = R"ART(
              .----------.
              |   EXIT   |
              '----------'
    ______________________________
   |  ____________  ____________  |
   | |            ||            | |
   | |        []==[@]==[]       | |
   | |            ||            | |
   |_|____________||____________|_|
)ART";


// Location functions

// This puts the art and the description together into the text we show on screen
string Location::GetScreenText() {
    // The room name goes in capital letters so it stands out like a title
    string heading = name;
    for (int i = 0; i < (int)heading.length(); i++) {
        heading[i] = toupper(heading[i]);
    }

    // The art already ends with a new line so adding one more leaves a blank line under it
    return art + "\n" + heading + "\n" + description;
}

// This makes one room with everything except its number and choices
// CreateHospital fills those in once every room has a name
Location MakeRoom(string name, string art, string description, vector<int> destinations) {
    Location room;
    room.name = name;
    room.art = art;
    room.description = description;
    room.destinations = destinations;
    return room;
}

// This makes every room in the hospital and hooks them all together
// We call it once at the start of every new game
vector<Location> CreateHospital() {
    vector<Location> hospital(ROOM_COUNT);

    // Each room lists where it connects to
    // The hallways have lots of choices so they show up as a grid of boxes
    // Two strings written next to each other get joined into one string

    // Patient rooms
    // We gave every patient room its own description so they do not all feel the same
    hospital[PATIENT_ROOM_1] = MakeRoom("Patient Room 1", PATIENT_ROOM_ART,
        "You woke up in this bed with a pounding headache.\n"
        "The hospital is silent and the lights keep flickering.",
        {FIRST_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_2] = MakeRoom("Patient Room 2", PATIENT_ROOM_ART,
        "The curtains are torn and the bed is tipped over.\n"
        "Matress seems to be missing",
        {FIRST_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_3] = MakeRoom("Patient Room 3", PATIENT_ROOM_ART,
        "The TV in the corner plays nothing but static.\n"
        "The chair next to the bed is knocked down",
        {FIRST_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_4] = MakeRoom("Patient Room 4", PATIENT_ROOM_ART,
        "Get well soon balloons float against the ceiling.\n"
        "A wheelchair is there at the corner of the room",
        {FIRST_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_5] = MakeRoom("Patient Room 5", PATIENT_ROOM_ART,
        "Chairs are stacked against the each other here.\n"
        "Someone wrote HELP on the window in red marker.",
        {SECOND_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_6] = MakeRoom("Patient Room 6", PATIENT_ROOM_ART,
        "The window is cracked and cold air blows in.\n"
        "You hear groaning outside the window.",
        {SECOND_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_7] = MakeRoom("Patient Room 7", PATIENT_ROOM_ART,
        "Muddy footprints circle around the bed.\n"
        "Whoever made them was not walking normally.",
        {SECOND_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_8] = MakeRoom("Patient Room 8", PATIENT_ROOM_ART,
        "A food tray sits untouched on the table.\n"
        "There is jello on it.",
        {SECOND_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_9] = MakeRoom("Patient Room 9", PATIENT_ROOM_ART,
        "The heart monitor beeps even though no one is here.\n"
        "The bed sheets are torn to shreds.",
        {SECOND_FLOOR_HALLWAY});

    hospital[PATIENT_ROOM_10] = MakeRoom("Patient Room 10", PATIENT_ROOM_ART,
        "This is the last room at the end of the ward.\n",
        {SECOND_FLOOR_HALLWAY});

    // Operation rooms
    // These are all on the 2nd floor and this is where the battery is hidden
    hospital[OPERATION_ROOM_1] = MakeRoom("Operation Room 1", OPERATION_ROOM_ART,
        "The surgery lights are still on.\n"
        "Tools are scattered all over the floor.",
        {SECOND_FLOOR_HALLWAY});

    hospital[OPERATION_ROOM_2] = MakeRoom("Operation Room 2", OPERATION_ROOM_ART,
        "A sheet covers something on the table.\n"
        "You decide not to look under it.",
        {SECOND_FLOOR_HALLWAY});

    hospital[OPERATION_ROOM_3] = MakeRoom("Operation Room 3", OPERATION_ROOM_ART,
        "Monitors beep even though no one is hooked up.\n"
        "The floor is slippery with spilled saline.",
        {SECOND_FLOOR_HALLWAY});

    hospital[OPERATION_ROOM_4] = MakeRoom("Operation Room 4", OPERATION_ROOM_ART,
        "A cart of surgical tools blocks half the doorway.\n",
        {SECOND_FLOOR_HALLWAY});

    // Everything else
    // This is the doctors office and the bathrooms and the kitchen and cafeteria and security room
    hospital[DOCTORS_OFFICE] = MakeRoom("Doctor's Office", DOCTORS_OFFICE_ART,
        "Papers are thrown all over the floor.\n",
        {SECOND_FLOOR_HALLWAY});

    hospital[BATHROOM_1] = MakeRoom("Bathroom 1", BATHROOM_ART,
        "A small public bathroom off the hallway.\n"
        "The mirror is cracked and the faucet keeps dripping.",
        {FIRST_FLOOR_HALLWAY});

    hospital[BATHROOM_2] = MakeRoom("Bathroom 2", BATHROOM_ART,
        "A staff bathroom with one stall.\n"
        "The stall door is locked from the inside.",
        {SECOND_FLOOR_HALLWAY});

    hospital[KITCHEN] = MakeRoom("Kitchen", KITCHEN_ART,
        "Pots are still sitting on the stove.\n"
        "The fridge hums. Maybe there's still food inside.",
        {FIRST_FLOOR_HALLWAY});

    hospital[CAFETERIA] = MakeRoom("Cafeteria", CAFETERIA_ART,
        "Trays and chairs are knocked over everywhere.\n",
        {FIRST_FLOOR_HALLWAY});

    hospital[SECURITY_ROOM] = MakeRoom("Security Room", SECURITY_ROOM_ART,
        "Camera screens flicker on the wall.\n"
        "A radio on the desk crackles with static.",
        {FIRST_FLOOR_HALLWAY});

    // Hallways
    // The hallways do not have any art so they just show their name and the rooms you can go to
    // We put the stairs where they show up in the middle of the bottom row
    hospital[FIRST_FLOOR_HALLWAY] = MakeRoom("1st Floor Hallway", "",
        "Red emergency lights flicker down the long hallway.\n"
        "The main exit is at one end and the stairs at the other.",
        {PATIENT_ROOM_1, PATIENT_ROOM_2, PATIENT_ROOM_3, PATIENT_ROOM_4, BATHROOM_1,
         KITCHEN, CAFETERIA, SECURITY_ROOM, MAIN_EXIT, SECOND_FLOOR_HALLWAY});

    hospital[SECOND_FLOOR_HALLWAY] = MakeRoom("2nd Floor Hallway", "",
        "Gurneys and wheelchairs block parts of the hallway.\n"
        "The stairs lead back down to the first floor.",
        {PATIENT_ROOM_5, PATIENT_ROOM_6, PATIENT_ROOM_7, PATIENT_ROOM_8, PATIENT_ROOM_9,
         PATIENT_ROOM_10, OPERATION_ROOM_1, OPERATION_ROOM_2, OPERATION_ROOM_3,
         OPERATION_ROOM_4, DOCTORS_OFFICE, BATHROOM_2, FIRST_FLOOR_HALLWAY});

    // Main exit
    // The way out to the safe zone is locked for now
    // Once the player finishes the objective we set locked to false and they can leave
    hospital[MAIN_EXIT] = MakeRoom("Main Exit", MAIN_EXIT_ART,
        "The main doors out of the hospital.\n"
        "They are wrapped in heavy chains and locked tight.",
        {SAFE_ZONE, FIRST_FLOOR_HALLWAY});

    hospital[SAFE_ZONE] = MakeRoom("Safe Zone", "",
        "You push through the doors and run into the daylight.\n"
        "You made it out of the hospital alive!",
        {});
    hospital[SAFE_ZONE].locked = true;
    hospital[SAFE_ZONE].lockedMessage =
        "You pull on the doors but the chains hold them shut.\n"
        "The security radio may help you locate the exit key.";

    // Choices
    // In a room each choice says Go to and then the name of the place it leads to
    // In a hallway the rooms are just listed by name and the stairs say which way they go
    // The short names in the hallways let 3 boxes fit side by side
    for (int i = 0; i < ROOM_COUNT; i++) {
        hospital[i].id = i;   // the number of the room is its spot in the list

        bool isHallway = (i == FIRST_FLOOR_HALLWAY || i == SECOND_FLOOR_HALLWAY);

        for (int j = 0; j < (int)hospital[i].destinations.size(); j++) {
            int next = hospital[i].destinations[j];

            string label = "Go to " + hospital[next].name;
            if (isHallway) {
                label = hospital[next].name;
            }
            if (isHallway && next == SECOND_FLOOR_HALLWAY) {
                label = "Go upstairs";
            }
            if (isHallway && next == FIRST_FLOOR_HALLWAY) {
                label = "Go downstairs";
            }
            if (next == SAFE_ZONE) {
                label = "Open the doors";
            }

            hospital[i].choices.push_back(label);
        }
    }

    return hospital;
}