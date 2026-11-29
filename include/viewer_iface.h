#ifndef VIEWER_IFACE_H
#define VIEWER_IFACE_H

#include "state.h"

void showTitle();
void showDashboard(int playerFloor, int playerRoom, int energy, int time, int score, int emergencyTripsLeft);
void showMap(int playerFloor, int playerRoom, const char horizontalConn[totalFloors][roomsOnFloor - 1]);
void showHelp();
void showEnding(int score, int energy, int time, bool won);

#endif // VIEWER_IFACE_H