#include "physics.h"
#include "switches.h"

#include <cstdlib>

using namespace std;

// All these functions have been declared in physics.h.

// The variables are used to match the criteria set by the defined map

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR, const char horizontalConn[totalFloors][roomsOnFloor - 1], char& outConnType) { // Defines the connection and traversal methods

        outConnType = CONN_NONE;

        // Input validation (obviously the room/floor cannot be negative or more than the total defined)
        if(fromF < 1 || fromF > totalFloors || toF < 1 || toF > totalFloors || fromR < 1 || fromR > roomsOnFloor || toR < 1 || toR > roomsOnFloor || (fromF == toF && fromR == toR))
            return false;

        if(fromF == toF && abs(fromR - toR) == 1){
            
            int leftRoomIndex;

            if(fromR < toR)
                leftRoomIndex = fromR - 1;
            else
                leftRoomIndex = toR - 1;
            
            char conn = horizontalConn[fromF - 1][leftRoomIndex];

            if(conn == CONN_NONE || conn == CONN_SOLID_WALL)
                return false;
            
            outConnType = conn;

            return true;
            
        }

        // Usage of staircase (room must be equal to 1 ONLY!!)
        if(fromR == 1 && toR == 1){
            if((fromF == 1 && toF == 2) || (fromF == 2 && toF == 3) || 
            (fromF == 5 && toF == 4) || (fromF == 4 && toF == 5) || 
            (fromF == 2 && toF == 1) || (fromF == 3 && toF == 2)){

                outConnType = 'S'; // Staircase

                return true;

            }

        }

        // Usage of Lift 1 (Traversal is done from F1 to F2 and vice versa; room can be 2 or 3)
        if ((fromR == 2 || fromR == 3) && (toR == 2 || toR == 3) &&
        ((fromF == 1 && toF == 2) || (fromF == 2 && toF == 1))) {

            outConnType = '1';

            return true;

    }

        // Usage of Lift 2 (Traversal is done between F2, F4, and F5; room must be the 4)
        if (fromR == 4 && toR == 4 &&
        (fromF == 2 || fromF == 4 || fromF == 5) &&
        (toF == 2 || toF == 4 || toF == 5)) {

            outConnType = '2'; // Lift number

            return true;

    }

    return false;
}

bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft, bool lift2Operational){
    (void)targetRoom;

    if(connType == CONN_DOOR || connType == CONN_WINDOW || connType == 'S')
        
        return true;
    
    if(connType == CONN_LOCKED_DOOR)

        return unlockFloor3Door(inventory, inventoryCount);

    if(connType == '1')

        return (targetFloor == 1 || targetFloor == 2);

    if (connType == '2') {
        if (lift2Operational) {
            return true;
        }
        return hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD) && (emergencyTripsLeft > 0);
    }

    return false;

}   


void applyResourceChange(int& energy, int& time, int changeEnergy, int changeTime){
    
    energy += changeEnergy;

    if (energy > totalEnergy)

        energy = totalEnergy;
    
    if(energy < 0)

        energy = 0;

    
    time += changeTime;

    if(time > totalTime)

        time = totalTime;

    if(time < 0)

        time = 0;

    
}


void applyScoreChange(int& score, int changeScore){

    score += changeScore;

    if (score < 0)

        score = 0;
    
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol){

    int i = 0;

    while(i < inventoryCount){

        if(inventory[i] == itemSymbol)

            return true;
        
        ++i;
    }
    return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){

    if (inventoryCount >= MAX_INVENTORY_CAPACITY)
        return false;
    
    inventory[inventoryCount] = itemSymbol;

    ++inventoryCount;

    return true;
}


bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol) {
    
    for (int i = 0; i < inventoryCount; ++i) {
        
        if (inventory[i] == itemSymbol) {
            
            for (int j = i; j < inventoryCount - 1; ++j) {
                
                inventory[j] = inventory[j + 1];
            }
            
            --inventoryCount;
            
            return true;
        
        }
    }
    
    return false;
}