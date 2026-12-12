// MainMenu.cpp
// This has the code for the functions we declared in MainMenu.h

#include "MainMenu.h"
#include <iostream>

using namespace std;

// ---------- Settings ----------
// All the sizes are up here so we can tweak how the menus look in one place
const float FONT_SIZE   = 20;   // size of all text
const float SPACING     = 0;    // extra space between letters (0 = like a terminal)
const float LINE_HEIGHT = 22;   // distance from one line of text to the next
const float TEXT_GAP    = 30;   // space between the text and the first box
const float BOX_GAP     = 10;   // space between boxes
const float HINT_SPACE  = 40;   // space kept free at the bottom for the controls hint


// ---------- Helper functions (only used inside this file) ----------

// This splits text into separate lines at every '\n'
// It also drops any empty lines at the very start and end so our ASCII art
// doesn't get extra blank space above or below it
vector<string> splitLines(string text) {
    vector<string> lines;
    string current = "";

    for (char c : text) {
        if (c == '\n') {
            lines.push_back(current);
            current = "";
        } else if (c != '\r') {   // skip Windows line-ending characters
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

// This draws lines of text as one block centered left-to-right on the screen
// It centers the whole block instead of each line on its own
// Otherwise the ASCII art would get bent out of shape
void drawTextBlock(vector<string> lines, float y, Color color, Font font) {
    // Find the width of the widest line
    float widest = 0;
    for (string line : lines) {
        float width = MeasureTextEx(font, line.c_str(), FONT_SIZE, SPACING).x;
        if (width > widest) {
            widest = width;
        }
    }

    float x = (GetScreenWidth() - widest) / 2;

    for (int i = 0; i < (int)lines.size(); i++) {
        DrawTextEx(font, lines[i].c_str(), {x, y + i * LINE_HEIGHT}, FONT_SIZE, SPACING, color);
    }
}

// This draws one option as a button outlined in dashes and centered on the screen:
//
//     +----------------+
//     |    > Play <    |
//     +----------------+
//
// The selected one turns green and gets arrows around it
// The rest stay gray
void drawDashedBox(string label, int innerWidth, float y, bool selected, Font font) {
    // If it's selected we add arrows and if not we add blank spaces of the same size
    // That way the box doesn't change size when the player moves between options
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

    // Center the box left-to-right
    float boxWidth = MeasureTextEx(font, edge.c_str(), FONT_SIZE, SPACING).x;
    float x = (GetScreenWidth() - boxWidth) / 2;

    DrawTextEx(font, edge.c_str(),   {x, y},                   FONT_SIZE, SPACING, color);
    DrawTextEx(font, middle.c_str(), {x, y + LINE_HEIGHT},     FONT_SIZE, SPACING, color);
    DrawTextEx(font, edge.c_str(),   {x, y + 2 * LINE_HEIGHT}, FONT_SIZE, SPACING, color);
}

// This draws the ESC reminder in the top left corner during the game
void drawEscHint(Font font) {
    DrawTextEx(font, "ESC: main menu", {10, 10}, FONT_SIZE, SPACING, DARKGRAY);
}


// ---------- Functions from MainMenu.h ----------

Font loadGameFont() {
    // First we check the folder the game runs from and then where Linux usually keeps its fonts
    vector<string> paths = {
        "DejaVuSansMono.ttf",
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

    // If it can't find the font anywhere it falls back to raylib's built-in one
    // The game still runs but the ASCII art won't line up properly
    cout << "WARNING: DejaVuSansMono.ttf not found, using raylib's default font" << endl;
    return GetFontDefault();
}

int chooseOption(string text, vector<string> options, Font font, bool isMainMenu) {
    // With no options there's nothing to pick so it just shows the text instead
    if (options.empty()) {
        return showScreen(text, font);
    }

    int count = (int)options.size();
    int selected = 0;   // start on the first option

    // We make every box the same width so they line up
    // It's the length of the longest option plus room for the arrows and some padding
    int longest = 0;
    for (string option : options) {
        if ((int)option.length() > longest) {
            longest = (int)option.length();
        }
    }
    int innerWidth = longest + 10;

    vector<string> lines = splitLines(text);

    // This works out where to start drawing so everything is centered up and down
    float textHeight = lines.size() * LINE_HEIGHT;
    float boxesHeight = count * 3 * LINE_HEIGHT + (count - 1) * BOX_GAP;
    float totalHeight = textHeight + TEXT_GAP + boxesHeight;
    // We only leave room at the bottom when the controls are showing
    float bottomSpace = 0;
    if (isMainMenu) {
        bottomSpace = HINT_SPACE;
    }
    float startY = (GetScreenHeight() - bottomSpace - totalHeight) / 2;
    if (startY < 20) {
        startY = 20;   // don't go off the top when there's a lot of text
    }

    while (!WindowShouldClose()) {
        // ----- Drawing -----
        BeginDrawing();
        ClearBackground(BLACK);

        drawTextBlock(lines, startY, GREEN, font);

        float boxY = startY + textHeight + TEXT_GAP;
        for (int i = 0; i < count; i++) {
            drawDashedBox(options[i], innerWidth, boxY, i == selected, font);
            boxY += 3 * LINE_HEIGHT + BOX_GAP;
        }

        // The main menu gets a little reminder of the controls at the bottom
        // During the game it shows the ESC reminder in the top left instead
        if (isMainMenu) {
            drawTextBlock({"UP/DOWN: move    ENTER: select"}, GetScreenHeight() - 35, DARKGRAY, font);
        } else {
            drawEscHint(font);
        }

        EndDrawing();

        // ----- Input -----
        // We check the keys AFTER EndDrawing() because that's where raylib updates key presses
        // This way one Enter press can't accidentally pick an option in the next menu too
        if (IsKeyPressed(KEY_DOWN)) {
            selected = (selected + 1) % count;           // wraps from last to first
        }
        if (IsKeyPressed(KEY_UP)) {
            selected = (selected - 1 + count) % count;   // wraps from first to last
        }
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
        drawTextBlock(lines, startY, GREEN, font);

        EndDrawing();

        // Just like in chooseOption we check the key after EndDrawing()
        if (IsKeyPressed(KEY_ESCAPE)) {
            return BACK_TO_MENU;
        }
    }

    return WINDOW_CLOSED;
}