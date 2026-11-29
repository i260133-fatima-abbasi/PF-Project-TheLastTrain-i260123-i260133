#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "state.h"

// Lifecycle controllers using primitive variables
void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[totalFloors][roomsOnFloor - 1],
                   char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[totalFloors][roomsOnFloor]);

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[totalFloors][roomsOnFloor - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       bool lift2Operational);

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score);

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft);

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]);

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                                int& entityCount);

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]);

#endif // SIMULATOR_H
