#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"

#include <iostream>
#include <cstring>

using namespace std;

// All the public functions have been declared in simulator.h.

// Removes one entity symbol from a room's list (the entities after it are shifted left to close the gap)

static bool removeRoomEntity(char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                             int& entityCount, int floorIndex, int roomIndex, char symbol) {

    for (int i = 0; i < entityCount; ++i) {

        if (roomEntities[floorIndex][roomIndex][i] == symbol) {

            for (int j = i; j < entityCount - 1; ++j) {

                roomEntities[floorIndex][roomIndex][j] = roomEntities[floorIndex][roomIndex][j + 1];

            }

            roomEntities[floorIndex][roomIndex][entityCount - 1] = ENT_NONE;

            --entityCount;

            return true;

        }

    }

    return false;

}


// Checks whether a room contains the given entity symbol

static bool roomHasEntity(const char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int entityCount, int floorIndex, int roomIndex, char symbol) {

    for (int i = 0; i < entityCount; ++i) {

        if (roomEntities[floorIndex][roomIndex][i] == symbol)

            return true;

    }

    return false;

}


// Handles the "move" command (checks the connection and the access rules, then applies the cost)

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[totalFloors][roomsOnFloor - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational) {

    char connType = CONN_NONE;

    // The target room must be directly connected to the current one
    if (!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, connType)) {

        cout << "Invalid move: F" << targetFloor << "-R" << targetRoom << " is not directly connected.\n";

        return false;

    }

    // The player must have what the connection needs (key, pass, emergency trips)
    if (!canTraverse(targetFloor, targetRoom, connType, inventory, inventoryCount,
                     emergencyTripsLeft, lift2Operational)) {

        cout << "Access denied: Missing required key, pass, or emergency trips.\n";

        return false;

    }

    // Apply the movement resource cost based on the traversal type
    if (connType == CONN_WINDOW) {

        applyResourceChange(energy, time, COST_MOVE_WINDOW_ENERGY, COST_MOVE_WINDOW_TIME);

    }

    else if (connType == '1' || connType == '2') {

        applyResourceChange(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);

        // Lift 2 uses up an emergency trip when it is not operational
        if (connType == '2' && !lift2Operational && emergencyTripsLeft > 0) {

            --emergencyTripsLeft;

            cout << "Used 1 Emergency Access trip. Trips remaining: " << emergencyTripsLeft << "\n";

        }

    }

    else {

        // Ordinary door ('D'), unlocked door ('L'), or staircase ('S')
        applyResourceChange(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);

    }

    currentFloor = targetFloor;

    currentRoom = targetRoom;

    logAction('M', currentFloor * 10 + currentRoom);

    cout << "Moved to F" << currentFloor << "-R" << currentRoom << ".\n";

    return true;

}


// Handles the "inspect" command (lists the room's entities and discovers any clue digits)

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score) {

    applyResourceChange(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);

    logAction('I', currentFloor * 10 + currentRoom);

    int floorIndex = currentFloor - 1;

    int roomIndex = currentRoom - 1;

    cout << "Inspecting F" << currentFloor << "-R" << currentRoom << "...\n";

    if (entityCount == 0) {

        cout << "  No visible items or clues in this room.\n";

    }

    else {

        cout << "  Entities spotted: ";

        for (int i = 0; i < entityCount; ++i) {

            char sym = roomEntities[floorIndex][roomIndex][i];

            cout << "[" << sym << "] ";

            // Discover the hidden clue digits upon room inspection (each one is only scored once)
            if (sym == ENT_CLUE_4 && !objectives[OBJ_CLUE_4]) {

                objectives[OBJ_CLUE_4] = true;

                applyScoreChange(score, SCORE_CLUE_FOUND);

                cout << "(Discovered Clue Digit 4! +10 pts) ";

            }

            else if (sym == ENT_CLUE_2 && !objectives[OBJ_CLUE_2]) {

                objectives[OBJ_CLUE_2] = true;

                applyScoreChange(score, SCORE_CLUE_FOUND);

                cout << "(Discovered Clue Digit 2! +10 pts) ";

            }

            else if (sym == ENT_CLUE_7 && !objectives[OBJ_CLUE_7]) {

                objectives[OBJ_CLUE_7] = true;

                applyScoreChange(score, SCORE_CLUE_FOUND);

                cout << "(Discovered Clue Digit 7! +10 pts) ";

            }

        }

        cout << "\n";

    }

    return true;

}


// Handles the "collect" command (consumables are used at once, the other items go into the inventory)

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft) {

    int floorIndex = currentFloor - 1;

    int roomIndex = currentRoom - 1;

    // Non-collectible fixed entities or clue digits
    if (itemSymbol == ENT_PASSENGER || itemSymbol == ENT_CAT ||
        itemSymbol == ENT_CONTROL_PANEL || itemSymbol == ENT_CABINET_TRAIN_KEY ||
        itemSymbol == ENT_CLUE_4 || itemSymbol == ENT_CLUE_2 || itemSymbol == ENT_CLUE_7) {

        cout << "Cannot collect [" << itemSymbol << "] directly. Try 'inspect', 'use', or 'unlock'\n";

        return false;

    }

    // The item must actually be in this room
    if (!roomHasEntity(roomEntities, entityCount, floorIndex, roomIndex, itemSymbol)) {

        cout << "Item [" << itemSymbol << "] is not in this room.\n";

        return false;

    }

    // Immediate resource consumables (they do not occupy inventory slots)
    if (itemSymbol == ENT_ENERGY_PACK) {

        removeRoomEntity(roomEntities, entityCount, floorIndex, roomIndex, itemSymbol);

        applyResourceChange(energy, time, COST_ITEM_PICKUP_ENERGY + BONUS_ENERGY_PACK, COST_ITEM_PICKUP_TIME);

        logAction('C', itemSymbol);

        cout << "+25 Energy from Energy Pack\n";

        return true;

    }

    if (itemSymbol == ENT_EMERGENCY_TOOLKIT) {

        removeRoomEntity(roomEntities, entityCount, floorIndex, roomIndex, itemSymbol);

        applyResourceChange(energy, time, COST_ITEM_PICKUP_ENERGY + BONUS_EMERGENCY_TOOLKIT, COST_ITEM_PICKUP_TIME);

        logAction('C', itemSymbol);

        cout << "+15 Energy from Emergency Tool Kit\n";

        return true;

    }

    if (itemSymbol == ENT_OBSERVATION_TOKEN) {

        removeRoomEntity(roomEntities, entityCount, floorIndex, roomIndex, itemSymbol);

        applyResourceChange(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME + BONUS_OBSERVATION_TOKEN);

        logAction('C', itemSymbol);

        cout << "+15 Time from Observation Token\n";

        return true;

    }

    // Inventory items (the inventory must have space left)
    if (!addItem(inventory, inventoryCount, itemSymbol)) {

        cout << "Cannot add to full inventory\n";

        return false;

    }

    removeRoomEntity(roomEntities, entityCount, floorIndex, roomIndex, itemSymbol);

    applyResourceChange(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);

    logAction('C', itemSymbol);

    // Update the objectives (and the score) that depend on the collected item
    if (itemSymbol == ENT_MASTER_KEY && !objectives[OBJ_MASTER_KEY]) {

        objectives[OBJ_MASTER_KEY] = true;

        applyScoreChange(score, SCORE_KEY_COLLECT);

    }

    else if (itemSymbol == ENT_FUSE) {

        objectives[OBJ_FUSE_COLLECTED] = true;

    }

    else if (itemSymbol == ENT_LIFT_PASS && !objectives[OBJ_LIFT_PASS]) {

        objectives[OBJ_LIFT_PASS] = true;

        applyScoreChange(score, SCORE_LIFT_PASS);

    }

    else if (itemSymbol == ENT_CAT_CARRIER) {

        objectives[OBJ_CAT_CARRIER] = true;

    }

    else if (itemSymbol == ENT_EMERGENCY_CARD) {

        emergencyTripsLeft = 3;

        cout << "Emergency Access Card activated! (3 emergency trips on Lift 2)\n";

    }

    cout << "Collected [" << itemSymbol << "] into inventory.\n";

    return true;

}


// Handles the "use" command (each item only works in the one room it belongs to)

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]) {

    // The player must have the item
    if (!hasItem(inventory, inventoryCount, itemSymbol)) {

        cout << "You do not have [" << itemSymbol << "] in your inventory.\n";

        return false;

    }

    // 1. Install the Fuse at the Control Panel in F3-R4
    if (itemSymbol == ENT_FUSE && currentFloor == 3 && currentRoom == 4) {

        if (installFuseControlPanel(inventory, inventoryCount, objectives, score)) {

            applyResourceChange(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

            logAction('U', itemSymbol);

            cout << "Fuse installed at Control Panel! (+20 pts)\n";

            return true;

        }

        return false;

    }

    // 2. Rescue the injured Passenger in F4-R1 with the Medical Kit
    if (itemSymbol == ENT_MEDICAL_KIT && currentFloor == 4 && currentRoom == 1) {

        if (objectives[OBJ_PASSENGER_RESCUED]) {

            cout << "Passenger has already been rescued.\n";

            return false;

        }

        removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);

        objectives[OBJ_PASSENGER_RESCUED] = true;

        applyResourceChange(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

        applyScoreChange(score, SCORE_RESCUE_PASSENGER);

        logAction('U', itemSymbol);

        cout << "Injured Passenger treated and rescued! (+100 pts)\n";

        return true;

    }

    // 3. Secure the Cat in F3-R3 with the Cat Carrier
    if (itemSymbol == ENT_CAT_CARRIER && currentFloor == 3 && currentRoom == 3) {

        if (objectives[OBJ_CAT_SECURED]) {

            cout << "Cat has already been secured.\n";

            return false;

        }

        removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);

        objectives[OBJ_CAT_SECURED] = true;

        applyResourceChange(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

        applyScoreChange(score, SCORE_SECURE_CAT);

        logAction('U', itemSymbol);

        cout << "Stranded Cat secured inside carrier! (+100 pts)\n";

        return true;

    }

    // 4. Prepare & board the Train in F5-R2 with the Train Key
    if (itemSymbol == ENT_CABINET_TRAIN_KEY && currentFloor == 5 && currentRoom == 2) {

        // Both the passenger and the cat must be safe before leaving
        if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED]) {

            cout << "Cannot board the train yet! Rescue the Passenger and secure the Cat first.\n";

            return false;

        }

        objectives[OBJ_TRAIN_PREPARED] = true;

        objectives[OBJ_MISSION_WON] = true;

        applyResourceChange(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

        applyScoreChange(score, SCORE_PREPARE_TRAIN + SCORE_MISSION_VICTORY);

        logAction('U', itemSymbol);

        cout << "Train prepared and boarded! MISSION ACCOMPLISHED! (+200 pts)\n";

        return true;

    }

    cout << "Cannot use [" << itemSymbol << "] here.\n";

    return false;

}


// Handles the "unlock" command (the security cabinet is in F5-R1 and opens with the code 427)

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                                int& entityCount) {

    // These two are not needed in this function
    (void)roomEntities;

    (void)entityCount;

    if (currentFloor != 5 || currentRoom != 1) {

        cout << "There is no security cabinet in this room.\n";

        return false;

    }

    if (objectives[OBJ_CABINET_UNLOCKED]) {

        cout << "The security cabinet is already unlocked.\n";

        return false;

    }

    if (!verifyCabinetCode(code, objectives)) {

        cout << "Invalid code or missing clue digits (inspect rooms to find all 3 clues first).\n";

        return false;

    }

    objectives[OBJ_CABINET_UNLOCKED] = true;

    objectives[OBJ_TRAIN_KEY] = true;

    applyScoreChange(score, SCORE_CABINET_UNLOCK + SCORE_TRAIN_KEY);

    cout << "Cabinet unlocked with code 427! Train Key [^] acquired! (+40 pts)\n";

    return true;

}


// The game is over when the mission is won or when the energy or the time runs out

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]) {

    if (objectives[OBJ_MISSION_WON])

        return true;

    if (energy <= 0 || time <= 0)

        return true;

    return false;

}


// The main game loop: reads a command, runs it, then checks if the game has ended

void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[totalFloors][roomsOnFloor - 1],
                   char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[totalFloors][roomsOnFloor]) {

    char command[32];

    showTitle();

    showHelp();

    while (true) {

        // Keep the Lift 2 operational flag synced with the Fuse + Lift Pass
        objectives[OBJ_LIFT2_ACTIVE] = (objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS]);

        // Status header
        cout << "\n-------------------------------------------\n";

        cout << "Location: F" << playerFloor << "-R" << playerRoom
             << " | Energy: " << energy
             << " | Time: " << time
             << " | Score: " << score << "\n";

        cout << "Inventory (" << inventoryCount << "/" << MAX_INVENTORY_CAPACITY << "): ";

        for (int i = 0; i < inventoryCount; ++i) {

            cout << "[" << inventory[i] << "] ";

        }

        cout << "\n> ";

        // Read the command word (stop the loop when the input ends, e.g. a piped input test file)
        if (!(cin >> command))

            break;

        if (strcmp(command, "move") == 0) {

            int targetFloor = 0, targetRoom = 0;

            if (cin >> targetFloor >> targetRoom) {

                handleMoveCommand(targetFloor, targetRoom, playerFloor, playerRoom, energy, time,
                                  horizontalConn, inventory, inventoryCount,
                                  emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);

            }

        }

        else if (strcmp(command, "inspect") == 0) {

            int floorIndex = playerFloor - 1;

            int roomIndex = playerRoom - 1;

            handleInspectCommand(playerFloor, playerRoom, energy, time,
                                 roomEntities, entityCounts[floorIndex][roomIndex],
                                 objectives, score);

        }

        else if (strcmp(command, "collect") == 0) {

            char sym = ENT_NONE;

            if (cin >> sym) {

                int floorIndex = playerFloor - 1;

                int roomIndex = playerRoom - 1;

                handleCollectCommand(sym, playerFloor, playerRoom, energy, time, score,
                                     roomEntities, entityCounts[floorIndex][roomIndex],
                                     inventory, inventoryCount, objectives, emergencyTripsLeft);

            }

        }

        else if (strcmp(command, "use") == 0) {

            char sym = ENT_NONE;

            if (cin >> sym) {

                handleUseCommand(sym, playerFloor, playerRoom, energy, time, score,
                                 inventory, inventoryCount, objectives);

            }

        }

        else if (strcmp(command, "unlock") == 0) {

            char code[16];

            if (cin >> code) {

                int floorIndex = playerFloor - 1;

                int roomIndex = playerRoom - 1;

                if (handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score,
                                               roomEntities, entityCounts[floorIndex][roomIndex])) {

                    applyResourceChange(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);

                    addItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY);

                }

            }

        }

        else if (strcmp(command, "save") == 0) {

            if (saveGameStateToFile(playerFloor, playerRoom, energy, time, score,
                                    inventory, inventoryCount, objectives, emergencyTripsLeft,
                                    roomEntities, entityCounts) == 0) {

                cout << "Game saved to ./out/savegame.txt\n";

            }

        }

        else if (strcmp(command, "load") == 0) {

            if (loadGameStateFromFile(playerFloor, playerRoom, energy, time, score,
                                      inventory, inventoryCount, objectives, emergencyTripsLeft,
                                      roomEntities, entityCounts) == 0) {

                cout << "Game loaded from ./out/savegame.txt\n";

            }

        }

        else if (strcmp(command, "help") == 0) {

            showHelp();

        }

        else if (strcmp(command, "quit") == 0) {

            cout << "Simulation terminated by player.\n";

            break;

        }

        else {

            cout << "Unknown command. Type 'help' for valid commands.\n";

        }

        // After every command, check whether the game has ended
        if (checkEndConditions(energy, time, objectives)) {

            if (objectives[OBJ_MISSION_WON]) {

                cout << "\n=== VICTORY! Final Score: " << score << " / 520 ===\n";

            }

            else {

                objectives[OBJ_MISSION_FAILED] = true;

                if (energy <= 0)

                    cout << "\n=== DEFEAT: You are out of energy ===\n";

                if (time <= 0)

                    cout << "\n=== DEFEAT: You are out of time ===\n";

            }

            showEnding(score, energy, time, objectives[OBJ_MISSION_WON]);

            break;

        }

    }

    writeGameSummaryReport(playerFloor, playerRoom, energy, time, score, objectives);

}
