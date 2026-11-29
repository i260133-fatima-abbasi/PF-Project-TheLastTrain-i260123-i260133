#include "viewer_iface.h"

#include <iostream>

using namespace std;

// All these functions have been declared in viewer_iface.h.

// Prints the title screen and the goal of the game

void showTitle() {

    cout << "===========================================\n";

    cout << "         T H E   L A S T   T R A I N       \n";

    cout << "===========================================\n";

    cout << "Rescue the passenger & cat, find clues (4,2,7),\n";

    cout << "unlock the Train Key, and board at F5-R2!\n";

}


// Prints the status line (location and resources)

void showDashboard(int playerFloor, int playerRoom, int energy, int time, int score, int emergencyTripsLeft) {

    cout << "-------------------------------------------\n";

    cout << "Location: F" << playerFloor << "-R" << playerRoom
         << " | Energy: " << energy << "/" << totalEnergy
         << " | Time: " << time << "/" << totalTime
         << " | Score: " << score
         << " | Emergency Trips: " << emergencyTripsLeft << "\n";

}


// Draws the building (top floor first) with the player's room marked as [YOU]

void showMap(int playerFloor, int playerRoom, const char horizontalConn[totalFloors][roomsOnFloor - 1]) {

    cout << "\n=== FACILITY MAP ===\n";

    // The floors are printed from the top one down to the first one
    for (int f = totalFloors; f >= 1; --f) {

        cout << "F" << f << ": ";

        for (int r = 1; r <= roomsOnFloor; ++r) {

            // The player's room is marked, every other room shows its number
            if (f == playerFloor && r == playerRoom)

                cout << "[YOU]";

            else

                cout << "[R" << r << " ]";

            // The connection symbol between this room and the next one (a '.' means no connection)
            if (r < roomsOnFloor) {

                char c = horizontalConn[f - 1][r - 1];

                if (c == CONN_NONE)

                    cout << " ." << " ";

                else

                    cout << " " << c << " ";

            }

        }

        cout << "\n";

    }

    cout << "Stairs: F1-R1<->F2-R1<->F3-R1 | F4-R1<->F5-R1\n";

    cout << "Lift 1: F1(R2/R3)<->F2(R2/R3) | Lift 2: F2-R4<->F4-R4<->F5-R4\n";

}


// Prints the list of commands the player can type

void showHelp() {

    cout << "Commands:\n";

    cout << "  move <floor> <room>   (e.g., move 1 2)\n";

    cout << "  inspect               (search current room)\n";

    cout << "  collect <symbol>      (e.g., collect <)\n";

    cout << "  use <symbol>          (e.g., use *)\n";

    cout << "  unlock <code>         (e.g., unlock 427 in F5-R1)\n";

    cout << "  map | save | load | help | quit\n";

}


// Prints the ending screen (victory or defeat) with the final values

void showEnding(int score, int energy, int time, bool won) {

    cout << "===========================================\n";

    if (won)

        cout << "VICTORY! You rescued everyone and boarded!\n";

    else

        cout << "MISSION FAILED! Resources exhausted.\n";

    cout << "Final Score: " << score << " / 520 | Energy: " << energy << " | Time: " << time << "\n";

    cout << "Summary written to ./out/game_summary.txt\n";

    cout << "===========================================\n";

}
