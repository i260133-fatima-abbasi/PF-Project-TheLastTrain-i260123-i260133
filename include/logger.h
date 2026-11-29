#ifndef LOGGER_H
#define LOGGER_H

#include "state.h"

void logAction(char action, int arg);

int saveGameStateToFile(int playerFloor, int playerRoom,
                        int energy, int time, int score,
                        const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                        const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                        const char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                        const int entityCounts[totalFloors][roomsOnFloor]);

int loadGameStateFromFile(int& playerFloor, int& playerRoom,
                          int& energy, int& time, int& score,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                          char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM],
                          int entityCounts[totalFloors][roomsOnFloor]);

void writeGameSummaryReport(int playerFloor, int playerRoom,
                            int energy, int time, int score,
                            const bool objectives[NUM_OBJECTIVES]);

#endif // LOGGER_H