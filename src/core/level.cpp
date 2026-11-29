#include "level.h"

#include <fstream>
#include <cstring>

using namespace std;

// All these functions have been declared in level.h.

// Maps the item index in building.txt (0..9) to the character symbol defined in state.h

static char itemIndexToSymbol(int itemIdx) {

    if (itemIdx == 0)

        return ENT_MASTER_KEY;          // '<'

    else if (itemIdx == 1)

        return ENT_ENERGY_PACK;         // ')'

    else if (itemIdx == 2)

        return ENT_EMERGENCY_TOOLKIT;   // '\\'

    else if (itemIdx == 3)

        return ENT_FUSE;                // '*'

    else if (itemIdx == 4)

        return ENT_LIFT_PASS;           // '('

    else if (itemIdx == 5)

        return ENT_MEDICAL_KIT;         // '%'

    else if (itemIdx == 6)

        return ENT_EMERGENCY_CARD;      // '$'

    else if (itemIdx == 7)

        return ENT_CAT_CARRIER;         // '@'

    else if (itemIdx == 8)

        return ENT_OBSERVATION_TOKEN;   // '&'

    else if (itemIdx == 9)

        return ENT_CABINET_TRAIN_KEY;   // '^'

    else

        return ENT_NONE;

}


// Adds one entity symbol to the end of a room's entity list (does nothing if invalid or the room is full)

static void addRoomEntity(char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int entityCounts[totalFloors][roomsOnFloor],
                          int floorIndex, int roomIndex, char sym) {

    if (sym == ENT_NONE)

        return;

    // Input validation (the floor/room indexes must lie inside the building)
    if (floorIndex < 0 || floorIndex >= totalFloors || roomIndex < 0 || roomIndex >= roomsOnFloor)

        return;

    int cnt = entityCounts[floorIndex][roomIndex];

    if (cnt < MAX_ENTITIES_PER_ROOM) {

        roomEntities[floorIndex][roomIndex][cnt] = sym;

        entityCounts[floorIndex][roomIndex] = cnt + 1;

    }

}


// Reads a room code like "F1-R1" .. "F5-R4" into a floor number and a room number

static bool parseRoomCode(const char* code, int& outFloor, int& outRoom) {

    // The code must follow the exact pattern F?-R?
    if (strlen(code) < 5 || code[0] != 'F' || code[2] != '-' || code[3] != 'R')

        return false;

    int f = code[1] - '0';

    int r = code[4] - '0';

    // The floor and room must be inside the defined building
    if (f < 1 || f > totalFloors || r < 1 || r > roomsOnFloor)

        return false;

    outFloor = f;

    outRoom = r;

    return true;

}


// Loads building.txt: horizontal connections, items and clues, then places the fixed entities

bool loadBuildingMap(const char* filename,
                     char horizontalConn[totalFloors][roomsOnFloor - 1],
                     char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[totalFloors][roomsOnFloor]) {

    // Initialize the matrices (no connections, no entities)
    for (int f = 0; f < totalFloors; ++f) {

        for (int c = 0; c < roomsOnFloor - 1; ++c) {

            horizontalConn[f][c] = CONN_NONE;

        }

        for (int r = 0; r < roomsOnFloor; ++r) {

            entityCounts[f][r] = 0;

            for (int k = 0; k < MAX_ENTITIES_PER_ROOM; ++k) {

                roomEntities[f][r][k] = ENT_NONE;

            }

        }

    }

    ifstream file(filename);

    if (!file.is_open())

        return false;

    char word[32];

    char code[16];

    char codeB[16];

    char nameBuf[64];

    int count = 0;

    // 1. ROOMS section (20 rooms, only skipped since the names are not needed)
    if (!(file >> word))

        return false;

    for (int i = 0; i < totalRooms; ++i) {

        if (!(file >> code >> nameBuf))

            return false;

    }

    // 2. MAP section (5 floors: F1 [R1] c1 [R2] c2 [R3] c3 [R4])
    if (!(file >> word))

        return false;

    for (int line = 0; line < totalFloors; ++line) {

        char floorLabel[16], skip[16];

        char c1, c2, c3;

        if (!(file >> floorLabel >> skip >> c1 >> skip >> c2 >> skip >> c3 >> skip))

            return false;

        int floorNum = floorLabel[1] - '0';

        if (floorNum < 1 || floorNum > totalFloors)

            return false;

        int floorIndex = floorNum - 1;

        // A '.' in the file means there is no connection between the two rooms
        if (c1 == '.')

            horizontalConn[floorIndex][0] = CONN_NONE;

        else

            horizontalConn[floorIndex][0] = c1;

        if (c2 == '.')

            horizontalConn[floorIndex][1] = CONN_NONE;

        else

            horizontalConn[floorIndex][1] = c2;

        if (c3 == '.')

            horizontalConn[floorIndex][2] = CONN_NONE;

        else

            horizontalConn[floorIndex][2] = c3;

    }

    // 3. STAIRS section (skipped, the stairs are handled in physics.cpp)
    if (!(file >> word >> count))

        return false;

    for (int i = 0; i < count; ++i) {

        if (!(file >> code >> codeB))

            return false;

    }

    // 4. LIFT1 and LIFT2 sections (skipped, the lifts are handled in physics.cpp)
    for (int lift = 1; lift <= 2; ++lift) {

        if (!(file >> word >> count))

            return false;

        for (int i = 0; i < count; ++i) {

            if (!(file >> code))

                return false;

        }

    }

    // 5. ITEMS section (room code, item index, amount)
    if (!(file >> word >> count))

        return false;

    for (int i = 0; i < count; ++i) {

        int itemIdx = 0, amount = 0;

        if (!(file >> code >> itemIdx >> amount))

            return false;

        int f = 0, r = 0;

        if (!parseRoomCode(code, f, r))

            return false;

        char sym = itemIndexToSymbol(itemIdx);

        // The same item is placed as many times as the amount says
        for (int a = 0; a < amount; ++a) {

            addRoomEntity(roomEntities, entityCounts, f - 1, r - 1, sym);

        }

    }

    // 6. CLUES section (room code, position, digit)
    if (!(file >> word >> count))

        return false;

    for (int i = 0; i < count; ++i) {

        int pos = 0, digit = 0;

        if (!(file >> code >> pos >> digit))

            return false;

        int f = 0, r = 0;

        if (!parseRoomCode(code, f, r))

            return false;

        // A clue digit is stored as its character ('4', '2' or '7')
        char clueSym = (char)('0' + digit);

        addRoomEntity(roomEntities, entityCounts, f - 1, r - 1, clueSym);

    }

    // Populate the fixed entities (Cat in F3-R3, Control Panel in F3-R4, Passenger in F4-R1, Cabinet in F5-R1)
    addRoomEntity(roomEntities, entityCounts, 2, 2, ENT_CAT);

    addRoomEntity(roomEntities, entityCounts, 2, 3, ENT_CONTROL_PANEL);

    addRoomEntity(roomEntities, entityCounts, 3, 0, ENT_PASSENGER);

    addRoomEntity(roomEntities, entityCounts, 4, 0, ENT_CABINET_TRAIN_KEY);

    return true;

}


// Loads initial-state.txt: resources, inventory and the objective flags

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft) {

    ifstream file(filename);

    if (!file.is_open())

        return false;

    char label[32];

    // Each value in the file comes after a label which is read and thrown away
    if (!(file >> label >> energy))

        return false;

    if (!(file >> label >> time))

        return false;

    if (!(file >> label >> score))

        return false;

    if (!(file >> label >> emergencyTripsLeft))

        return false;

    // Inventory (every slot is read, a 0 means the slot is empty)
    if (!(file >> label))

        return false;

    inventoryCount = 0;

    for (int i = 0; i < MAX_INVENTORY_CAPACITY; ++i) {

        int slotVal = 0;

        if (!(file >> slotVal))

            return false;

        if (slotVal != 0) {

            inventory[inventoryCount] = (char)slotVal;

            ++inventoryCount;

        }

    }

    // Every objective starts as false unless the file says otherwise
    for (int i = 0; i < NUM_OBJECTIVES; ++i) {

        objectives[i] = false;

    }

    if (file >> label) {

        int f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0;

        if (file >> f0 >> f1 >> f2 >> f3 >> f4 >> f5) {

            objectives[OBJ_FUSE_INSTALLED]    = (f0 != 0);

            objectives[OBJ_CABINET_UNLOCKED]  = (f1 != 0);

            objectives[OBJ_PASSENGER_RESCUED] = (f2 != 0);

            objectives[OBJ_CAT_SECURED]       = (f3 != 0);

            objectives[OBJ_TRAIN_PREPARED]    = (f4 != 0);

        }

    }

    // The player always starts in F1-R1
    playerFloor = 1;

    playerRoom = 1;

    return true;

}
