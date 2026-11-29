#include "config.h"
#include "util.h"

#include <iostream>
#include <cstdlib>

using namespace std;

// All these functions have been declared in util.h.

// Turns a floor and a room number into one single number (room index)

int roomIndexOf(int floor, int roomNum) {

    return (floor - 1) * roomsOnFloor + (roomNum - 1);

}


// Turns the room index back into its floor

int roomFloorOf(int room) {

    return room / roomsOnFloor + 1;

}


// Turns the room index back into its room position on the floor

int roomNumberOf(int room) {

    return room % roomsOnFloor + 1;

}


// Converts a room index into text like "F3-R2" (stored in code, which must hold at least 6 characters)

void makeRoomCode(int room, char code[]) {

    code[0] = 'F';

    code[1] = '0' + roomFloorOf(room);

    code[2] = '-';

    code[3] = 'R';

    code[4] = '0' + roomNumberOf(room);

    code[5] = '\0';

}


// Converts text like "F3-R2" into a room index, -1 if the text is wrong

int roomFromCode(const char code[]) {

    // The code must follow the exact pattern F?-R?
    if (code[0] != 'F' || code[2] != '-' || code[3] != 'R')

        return -1;

    int floor = code[1] - '0';

    int roomNum = code[4] - '0';

    // The floor and room must be inside the defined building
    if (floor < 1 || floor > totalFloors)

        return -1;

    if (roomNum < 1 || roomNum > roomsOnFloor)

        return -1;

    return roomIndexOf(floor, roomNum);

}


// Reads one command letter and makes it uppercase (the program ends if the input is closed)

char readChar() {

    char c;

    if (!(cin >> c)) {

        cout << "\nInput closed.\n";

        exit(0);

    }

    if (c >= 'a' && c <= 'z')

        c = c - 'a' + 'A';

    return c;

}


// Keeps asking until the player types a valid number between low and high

int readNumber(int low, int high) {

    int n;

    while (true) {

        cin >> n;

        if (cin.fail()) {

            // The input ended completely, so there is nothing more to read
            if (cin.eof()) {

                cout << "\nInput closed.\n";

                exit(0);

            }

            // The player typed something that is not a number, so the bad input is cleared
            cin.clear();

            cin.ignore(1000, '\n');

            cout << "Please type a number: ";

        }

        else if (n < low || n > high) {

            cout << "Please enter a number from " << low << " to " << high << ": ";

        }

        else {

            return n;

        }

    }

}
