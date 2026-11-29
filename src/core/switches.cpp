#include "switches.h"
#include "physics.h"

#include <cstring>

using namespace std;

// All these functions have been declared in switches.h.

// Lift 1 only connects F1 and F2 (in both directions)

bool canUseLift1(int fromF, int toF){

    return ((fromF == 1 && toF == 2) || (fromF == 2 && toF == 1));

}


// Lift 2 connects F2, F4 and F5; it works if it is operational or if an emergency trip is left

bool canUseLift2(int fromF, int toF, int lift2Operational, int emergencyTripsLeft){

    bool validFloors = (fromF == 2 || fromF == 4 || fromF == 5) && (toF == 2 || toF == 4 || toF == 5) && (fromF != toF);

    if (!validFloors)

        return false;

    return lift2Operational || (emergencyTripsLeft > 0);

}


// The locked door on floor 3 can only be opened with the Master Key

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount) {

    return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);

}


// Uses the Fuse on the Control Panel (the fuse is removed from the inventory and the score goes up)

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score) {

    // The fuse can only be installed once
    if (objectives[OBJ_FUSE_INSTALLED])

        return false;

    // The player must actually have the fuse
    if (!removeItem(inventory, inventoryCount, ENT_FUSE))

        return false;

    objectives[OBJ_FUSE_INSTALLED] = true;

    applyScoreChange(score, SCORE_INSTALL_FUSE);

    return true;

}


// Checks the code typed for the cabinet (all 3 clues must be found and the code must be 427)

bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]) {

    if (enteredCode == nullptr)

        return false;

    bool allCluesFound = objectives[OBJ_CLUE_4] &&
                         objectives[OBJ_CLUE_2] &&
                         objectives[OBJ_CLUE_7];

    return allCluesFound && (strcmp(enteredCode, "427") == 0);

}
