#ifndef PHYSICS_H
#define PHYSICS_H

#include "state.h"


bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[totalFloors][roomsOnFloor - 1],
                         char& outConnType);

bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational);

void applyResourceChange(int& energy, int& time, int changeEnergy, int changeTime);
void applyScoreChange(int& score, int changeScore);

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol);
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol);
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol);

#endif // PHYSICS_H
