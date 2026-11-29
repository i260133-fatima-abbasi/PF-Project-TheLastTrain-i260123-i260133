#ifndef UTIL_H
#define UTIL_H

int roomFloorOf(int room);                  // 1..5
int roomNumberOf(int room);                 // 1..4
int roomIndexOf(int floor, int roomNum);    // 0..19
void makeRoomCode(int room, char code[]);   // 3 -> "F1-R4"
int roomFromCode(const char code[]);        // "F1-R4" -> 3, or -1 if bad

char readChar();                            // one letter, CAPITAL
int readNumber(int low, int high);          // asks again until the number is in range

#endif