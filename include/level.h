#ifndef LEVEL_H
#define LEVEL_H

#include "state.h"

bool loadBuildingMap(const char* filename,
                     char horizontalConn[totalFloors][roomsOnFloor - 1],
                     char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[totalFloors][roomsOnFloor]);

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft);

#endif // LEVEL_H