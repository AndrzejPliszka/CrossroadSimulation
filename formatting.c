#include "formatting.h"
#include "string.h"

#include "crossroadTypes.h"

char* getNumberEndString(const int number) {
    if (number % 10 == 1)
        return "st";
    if (number % 10 == 2)
        return "nd";
    if (number % 10 == 3)
        return "rd";
    return "st";
}


enum Direction getDirectionFromString(char string[]) {
    if (strcmp(string, "west") == 0)
        return west;
    if (strcmp(string, "east") == 0)
        return east;
    if (strcmp(string, "north") == 0)
        return north;
    if (strcmp(string, "south") == 0)
        return south;

    return maxDirections;
}

char* getStringFromDirection(const enum Direction direction) {
    switch (direction) {
        case west:
            return "west";
        case east:
            return "east";
        case north:
            return "north";
        case south:
            return "south";
        default:
            return nullptr;
    }
}