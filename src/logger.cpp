#include "logger.h"

#include <fstream>
#include <iostream>

using namespace std;

// All these functions have been declared in logger.h.

// The action log (only visible inside this file): what was done, its argument, and how many actions so far

static char actionHistory[512];

static int actionArgs[512];

static int actionCount = 0;


// Records one action (e.g. 'M' for move) together with its argument, as long as the log is not full

void logAction(char action, int arg) {

    if (actionCount < 512) {

        actionHistory[actionCount] = action;

        actionArgs[actionCount] = arg;

        ++actionCount;

    }

}


// Writes the whole game state to out/savegame.txt (returns 0 on success, 1 on failure)

int saveGameStateToFile(int playerFloor, int playerRoom,
                        int energy, int time, int score,
                        const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                        const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                        const char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                        const int entityCounts[totalFloors][roomsOnFloor]) {

    ofstream out("out/savegame.txt");

    if (!out.is_open()) {

        cerr << "Error: Cannot open out/savegame.txt for writing.\n";

        return 1;

    }

    // Line 1: player position
    out << playerFloor << " " << playerRoom << "\n";

    // Line 2: resources
    out << energy << " " << time << " " << score << " " << emergencyTripsLeft << "\n";

    // Line 3: inventory (count first, then every symbol as its number code)
    out << inventoryCount;

    for (int i = 0; i < inventoryCount; ++i) {

        out << " " << (int)(unsigned char)inventory[i];

    }

    out << "\n";

    // Line 4: objectives (1 for done, 0 for not done)
    for (int i = 0; i < NUM_OBJECTIVES; ++i) {

        if (objectives[i])

            out << 1;

        else

            out << 0;

        if (i + 1 < NUM_OBJECTIVES)

            out << " ";

        else

            out << "\n";

    }

    // Remaining lines: one line per room (entity count first, then every entity as its number code)
    for (int f = 0; f < totalFloors; ++f) {

        for (int r = 0; r < roomsOnFloor; ++r) {

            out << entityCounts[f][r];

            for (int k = 0; k < entityCounts[f][r]; ++k) {

                out << " " << (int)(unsigned char)roomEntities[f][r][k];

            }

            out << "\n";

        }

    }

    return 0;

}


// Reads the game state back from out/savegame.txt in the same order it was saved (returns 0 on success, 1 on failure)

int loadGameStateFromFile(int& playerFloor, int& playerRoom,
                          int& energy, int& time, int& score,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                          char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int entityCounts[totalFloors][roomsOnFloor]) {

    ifstream in("out/savegame.txt");

    if (!in.is_open()) {

        cerr << "Error: Cannot open out/savegame.txt for reading.\n";

        return 1;

    }

    // Position, resources and inventory count
    if (!(in >> playerFloor >> playerRoom >> energy >> time >> score >> emergencyTripsLeft >> inventoryCount))

        return 1;

    // Input validation (the inventory count cannot be negative or more than the capacity)
    if (inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY) {

        inventoryCount = 0;

        return 1;

    }

    // Inventory items
    for (int i = 0; i < inventoryCount; ++i) {

        int code = 0;

        in >> code;

        inventory[i] = (char)code;

    }

    // Objectives
    for (int i = 0; i < NUM_OBJECTIVES; ++i) {

        int flag = 0;

        in >> flag;

        objectives[i] = (flag != 0);

    }

    // Room entities (each count is kept between 0 and the maximum allowed)
    for (int f = 0; f < totalFloors; ++f) {

        for (int r = 0; r < roomsOnFloor; ++r) {

            int cnt = 0;

            in >> cnt;

            if (cnt < 0)

                cnt = 0;

            if (cnt > MAX_ENTITIES_PER_ROOM)

                cnt = MAX_ENTITIES_PER_ROOM;

            entityCounts[f][r] = cnt;

            for (int k = 0; k < cnt; ++k) {

                int code = 0;

                in >> code;

                roomEntities[f][r][k] = (char)code;

            }

        }

    }

    return 0;

}


// Writes the final report of the session to out/game_summary.txt

void writeGameSummaryReport(int playerFloor, int playerRoom,
                            int energy, int time, int score,
                            const bool objectives[NUM_OBJECTIVES]) {

    ofstream out("out/game_summary.txt");

    if (!out.is_open()) {

        cerr << "Error: Cannot open out/game_summary.txt for writing.\n";

        return;

    }

    // Header
    out << "===========================================\n";

    out << " THE LAST TRAIN - FINAL SESSION REPORT     \n";

    out << "===========================================\n";

    // Outcome and final values
    out << "Outcome        : ";

    if (objectives[OBJ_MISSION_WON])

        out << "VICTORY";

    else

        out << "DEFEAT";

    out << "\n";

    out << "Final Location : F" << playerFloor << "-R" << playerRoom << "\n";

    out << "Final Score    : " << score << " / 520\n";

    out << "Remaining Energy: " << energy << "\n";

    out << "Remaining Time  : " << time << "\n\n";

    // Objective checklist
    out << "Objective Checklist:\n";

    out << "  Master Key Collected   : ";

    if (objectives[OBJ_MASTER_KEY])

        out << "YES";

    else

        out << "NO";

    out << "\n";

    // The clue digits are shown as 4-2-7, with a ? for every clue not found yet
    out << "  Clue Digits (4, 2, 7)  : ";

    if (objectives[OBJ_CLUE_4])

        out << "4";

    else

        out << "?";

    out << "-";

    if (objectives[OBJ_CLUE_2])

        out << "2";

    else

        out << "?";

    out << "-";

    if (objectives[OBJ_CLUE_7])

        out << "7";

    else

        out << "?";

    out << "\n";

    out << "  Cabinet Unlocked       : ";

    if (objectives[OBJ_CABINET_UNLOCKED])

        out << "YES";

    else

        out << "NO";

    out << "\n";

    out << "  Train Key Acquired     : ";

    if (objectives[OBJ_TRAIN_KEY])

        out << "YES";

    else

        out << "NO";

    out << "\n";

    out << "  Fuse Installed         : ";

    if (objectives[OBJ_FUSE_INSTALLED])

        out << "YES";

    else

        out << "NO";

    out << "\n";

    out << "  Lift Pass Collected    : ";

    if (objectives[OBJ_LIFT_PASS])

        out << "YES";

    else

        out << "NO";

    out << "\n";

    out << "  Passenger Rescued      : ";

    if (objectives[OBJ_PASSENGER_RESCUED])

        out << "YES";

    else

        out << "NO";

    out << "\n";

    out << "  Cat Secured            : ";

    if (objectives[OBJ_CAT_SECURED])

        out << "YES";

    else

        out << "NO";

    out << "\n";

    out << "  Train Prepared/Boarded : ";

    if (objectives[OBJ_TRAIN_PREPARED])

        out << "YES";

    else

        out << "NO";

    out << "\n\n";

    out << "Total Logged Actions: " << actionCount << "\n";

}
