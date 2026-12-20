// MainMenu.cpp
// This has the code for the functions we declared in MainMenu.h

#include "MainMenu.h"
#include <iostream>

using namespace std;

// Settings
// All the sizes are up here so we can tweak how the menus look in one place
const float FONT_SIZE   = 18;   // size of all text
const float SPACING     = 0;    // extra space between letters and 0 makes it look like a terminal
const float LINE_HEIGHT = 20;   // distance from one line of text to the next
const float TEXT_GAP    = 22;   // space between the text and the first box
const float BOX_GAP     = 6;   // space between boxes
const float HINT_SPACE  = 40;   // space kept free at the bottom for the controls hint
const float COLUMN_GAP  = 16;   // space between the columns when the boxes are in a grid


// Helper functions
// We only use these inside this file

// This splits text into separate lines at every new line character
// It also drops any empty lines at the very start and end so our ASCII art
// does not get extra blank space above or below it
vector<string> splitLines(string text) {
    vector<string> lines;
    string current = "";

    for (char c : text) {
        if (c == '\n') {
            lines.push_back(current);
            current = "";
        } else if (c != '\r') {   // skip Windows line ending characters
            current += c;
        }
    }
    lines.push_back(current);

    while (!lines.empty() && lines.front().empty()) {
        lines.erase(lines.begin());
    }
    while (!lines.empty() && lines.back().empty()) {
        lines.pop_back();
    }

    return lines;
}

// This draws lines of text centered left to right on the screen
// A blank line splits the text into sections and each section gets centered on its own
// Inside a section the lines stay lined up with each other so the ASCII art keeps its shape
void drawTextBlock(vector<string> lines, float y, Color color, Font font) {
    int start = 0;
    while (start < (int)lines.size()) {
        // Find where this section ends which is the next blank line or the end of the text
        int end = start;
        while (end < (int)lines.size() && !lines[end].empty()) {
            end++;
        }

        // Find the width of the widest line in this section
        float widest = 0;
        for (int i = start; i < end; i++) {
            float width = MeasureTextEx(font, lines[i].c_str(), FONT_SIZE, SPACING).x;
            if (width > widest) {
                widest = width;
            }
        }

        float x = (GetScreenWidth() - widest) / 2;

        for (int i = start; i < end; i++) {
            DrawTextEx(font, lines[i].c_str(), {x, y + i * LINE_HEIGHT}, FONT_SIZE, SPACING, color);
        }

        start = end + 1;   // skip over the blank line
    }
}

// This draws one option as a button outlined in dashes with its left edge at x
// The selected one turns green and gets arrows around it
// The rest stay gray
void drawDashedBox(string label, int innerWidth, float x, float y, bool selected, Font font) {
    // If it is selected we add arrows and if not we add blank spaces of the same size
    // That way the box does not change size when the player moves between options
    string shown;
    if (selected) {
        shown = "> " + label + " <";
    } else {
        shown = "  " + label + "  ";
    }

    // Pad with spaces on both sides to center the label inside the box
    int leftPad = (innerWidth - (int)shown.length()) / 2;
    int rightPad = innerWidth - (int)shown.length() - leftPad;

    string edge = "+" + string(innerWidth, '-') + "+";
    string middle = "|" + string(leftPad, ' ') + shown + string(rightPad, ' ') + "|";

    Color color = GRAY;
    if (selected) {
        color = GREEN;
    }

    DrawTextEx(font, edge.c_str(),   {x, y},                   FONT_SIZE, SPACING, color);
    DrawTextEx(font, middle.c_str(), {x, y + LINE_HEIGHT},     FONT_SIZE, SPACING, color);
    DrawTextEx(font, edge.c_str(),   {x, y + 2 * LINE_HEIGHT}, FONT_SIZE, SPACING, color);
}

// This works out which column a box sits in on the screen
// If the last row is not full its boxes get moved over so they sit in the middle
float visualColumn(int index, int count, int columns) {
    int row = index / columns;
    int col = index % columns;
    int lastRow = (count - 1) / columns;
    int boxesInLastRow = count - lastRow * columns;

    if (row == lastRow && boxesInLastRow < columns) {
        return col + (columns - boxesInLastRow) / 2.0f;
    }
    return col;
}

// This finds the box in a row that sits closest to a column on the screen
// UP and DOWN use it so the selection moves straight up or down
int closestInRow(int row, float column, int count, int columns) {
    int best = row * columns;
    float bestDistance = 1000;

    for (int i = row * columns; i < (row + 1) * columns && i < count; i++) {
        float distance = visualColumn(i, count, columns) - column;
        if (distance < 0) {
            distance = -distance;   // we only care how far away it is
        }
        if (distance < bestDistance) {
            best = i;
            bestDistance = distance;
        }
    }
    return best;
}

// This draws the ESC reminder in the top left corner during the game
void drawEscHint(Font font) {
    DrawTextEx(font, "ESC: main menu", {10, 10}, FONT_SIZE, SPACING, DARKGRAY);
}


// Functions from our MainMenu header

// This loads our monospace font so all the ASCII art lines up
// We call it once in main right after the window opens
Font loadGameFont() {
    // First we check the folder the game runs from and then where Linux usually keeps its fonts
    vector<string> paths = {
        "DejaVuSansMono.ttf",
        "build/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
    };

    for (string path : paths) {
        if (FileExists(path.c_str())) {
            Font font = LoadFontEx(path.c_str(), (int)FONT_SIZE, nullptr, 0);
            if (font.texture.id != 0) {
                return font;
            }
        }
    }

    // If it cannot find the font anywhere it falls back to the one built into raylib
    // The game still runs but the ASCII art will not line up right
    cout << "WARNING: DejaVuSansMono.ttf not found, using raylib's default font" << endl;
    return GetFontDefault();
}

// This shows the text with the options in boxes and waits for the player to pick one
// It sends back the number of the box they picked or one of our special values
int chooseOption(string text, vector<string> options, Font font, bool isMainMenu) {
    // With no options there is nothing to pick so it just shows the text instead
    if (options.empty()) {
        return showScreen(text, font);
    }

    int count = (int)options.size();
    int selected = 0;   // start on the first option

    // Short lists go in one column and longer lists like the hallways go in a grid of 3 columns
    // That way every option fits on the screen at once without scrolling
    int columns = 1;
    if (count > 3) {
        columns = 3;
    }
    int rows = (count + columns - 1) / columns;   // count divided by columns rounded up

    // We make every box the same width so they line up
    // It is the length of the longest option plus room for the arrows and some padding
    int longest = 0;
    for (string option : options) {
        if ((int)option.length() > longest) {
            longest = (int)option.length();
        }
    }
    int innerWidth = longest + 10;
    if (columns > 1) {
        innerWidth = longest + 6;   // less padding in a grid so 3 boxes fit side by side
    }

    // This works out how wide the boxes are so the whole grid can be centered left to right
    string edge = "+" + string(innerWidth, '-') + "+";
    float boxWidth = MeasureTextEx(font, edge.c_str(), FONT_SIZE, SPACING).x;
    float gridWidth = columns * boxWidth + (columns - 1) * COLUMN_GAP;
    float gridLeft = (GetScreenWidth() - gridWidth) / 2;

    vector<string> lines = splitLines(text);

    // This works out where to start drawing so everything is centered up and down
    float textHeight = lines.size() * LINE_HEIGHT;
    float boxesHeight = rows * 3 * LINE_HEIGHT + (rows - 1) * BOX_GAP;
    float totalHeight = textHeight + TEXT_GAP + boxesHeight;
    // We only leave room at the bottom when the controls are showing
    float bottomSpace = 0;
    bottomSpace = HINT_SPACE;
    float startY = (GetScreenHeight() - bottomSpace - totalHeight) / 2;
    if (startY < 20) {
        startY = 20;   // so we do not go off the top when there is a lot of text
    }

    // The main menu text stays green and the rooms during the game are white
    Color textColor = WHITE;
    if (isMainMenu) {
        textColor = GREEN;
    }

    while (!WindowShouldClose()) {
        // Drawing
        BeginDrawing();
        ClearBackground(BLACK);

        drawTextBlock(lines, startY, textColor, font);

        // Each box goes in its own row and column of the grid going left to right and then down
        // A last row that is not full gets centered under the rest
        float firstBoxY = startY + textHeight + TEXT_GAP;
        for (int i = 0; i < count; i++) {
            int row = i / columns;
            float boxX = gridLeft + visualColumn(i, count, columns) * (boxWidth + COLUMN_GAP);
            float boxY = firstBoxY + row * (3 * LINE_HEIGHT + BOX_GAP);
            drawDashedBox(options[i], innerWidth, boxX, boxY, i == selected, font);
        }

        // The main menu gets a little reminder of the controls at the bottom
        // During the game it shows the ESC reminder in the top left instead
        if (isMainMenu) {
            drawTextBlock({"UP/DOWN: move    ENTER: select"}, GetScreenHeight() - 35, DARKGRAY, font);
        } else {
            drawEscHint(font);
            drawTextBlock({"ARROWS: move    ENTER: select"}, GetScreenHeight() - 30, DARKGRAY, font);
        }

        EndDrawing();

        // Input
        // We check the keys AFTER EndDrawing because that is where raylib updates key presses
        // This way one Enter press cannot pick an option in the next menu too by accident
        // UP and DOWN move between rows and LEFT and RIGHT move between columns
        // Going off one edge wraps around to the other side
        if (IsKeyPressed(KEY_DOWN)) {
            int nextRow = selected / columns + 1;
            if (nextRow >= rows) {
                nextRow = 0;   // back to the top row
            }
            selected = closestInRow(nextRow, visualColumn(selected, count, columns), count, columns);
        }
        if (IsKeyPressed(KEY_UP)) {
            int nextRow = selected / columns - 1;
            if (nextRow < 0) {
                nextRow = rows - 1;   // around to the bottom row
            }
            selected = closestInRow(nextRow, visualColumn(selected, count, columns), count, columns);
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            selected = (selected + 1) % count;           // wraps from last to first
        }
        if (IsKeyPressed(KEY_LEFT)) {
            selected = (selected - 1 + count) % count;   // wraps from first to last
        }
        // If the player clicks with the mouse we check every box to see if the mouse is inside it
        // Whichever box they clicked on gets picked right away
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            for (int i = 0; i < count; i++) {
                float boxX = gridLeft + visualColumn(i, count, columns) * (boxWidth + COLUMN_GAP);
                float boxY = startY + textHeight + TEXT_GAP + (i / columns) * (3 * LINE_HEIGHT + BOX_GAP);
                Rectangle box = {boxX, boxY, boxWidth, 3 * LINE_HEIGHT};
                if (CheckCollisionPointRec(GetMousePosition(), box)) {
                    return i;
                }
            }
        }
        // Either Enter key picks the box that is selected right now
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            return selected;
        }
        // ESC takes the player back to the main menu but only during the game
        if (!isMainMenu && IsKeyPressed(KEY_ESCAPE)) {
            return BACK_TO_MENU;
        }
    }

    return WINDOW_CLOSED;
}

// This shows text with no options until the player presses ESC or closes the window
int showScreen(string text, Font font) {
    vector<string> lines = splitLines(text);

    // This centers the text up and down on the screen
    float textHeight = lines.size() * LINE_HEIGHT;
    float startY = (GetScreenHeight() - textHeight) / 2;

    // It keeps drawing the text until the player presses ESC or closes the window
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        drawEscHint(font);
        drawTextBlock(lines, startY, WHITE, font);   // white like the rooms since this only shows up during the game

        EndDrawing();

        // Just like in chooseOption we check the key after EndDrawing
        if (IsKeyPressed(KEY_ESCAPE)) {
            return BACK_TO_MENU;
        }
    }

    return WINDOW_CLOSED;
}