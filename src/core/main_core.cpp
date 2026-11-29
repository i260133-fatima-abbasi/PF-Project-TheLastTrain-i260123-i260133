// These header files are defined by the user and are necessary for the functions used in the game

#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"

#include <iostream>

using namespace std;

int main() {

    // Initial values of the game variables
    int playerFloor = 1;

    int playerRoom = 1;

    int energy = startEnergy;

    int time = startTime;

    int score = startScore;

    // Inventory (the player can only hold MAX_INVENTORY_CAPACITY items)
    char inventory[MAX_INVENTORY_CAPACITY];

    int inventoryCount = 0;

    int emergencyTripsLeft = 0;

    // Objective state booleans (all false at the start)
    bool objectives[NUM_OBJECTIVES] = { false };

    // Building connectivity & entity parallel matrices
    char horizontalConn[totalFloors][roomsOnFloor - 1];

    char roomEntities[totalFloors][roomsOnFloor][MAX_ENTITIES_PER_ROOM];

    int entityCounts[totalFloors][roomsOnFloor] = { 0 };

    // The data files the game is loaded from
    const char* mapFile = "data/building.txt";

    const char* initStateFile = "data/initial-state.txt";

    // Load the building (stop the program if the file cannot be read)
    if (!loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts)) {

        cerr << "Error: Could not load " << mapFile << "\n";

        return 1;

    }

    // Load the starting state of the player (stop the program if the file cannot be read)
    if (!loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                          inventory, inventoryCount, objectives, emergencyTripsLeft)) {

        cerr << "Error: Could not load " << initStateFile << "\n";

        return 1;

    }

    cout << "===========================================\n";

    cout << " THE LAST TRAIN - SIMULATION INITIALIZED   \n";

    cout << "===========================================\n";

    // Hand control over to the game loop
    runSimulation(playerFloor, playerRoom, energy, time, score,
                  inventory, inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn, roomEntities, entityCounts);

    return 0;

}
