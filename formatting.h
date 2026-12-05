#ifndef CROSSROADSIMULATION_FORMATTING_H
#define CROSSROADSIMULATION_FORMATTING_H

#include "crossroadTypes.h"

char* getNumberEndString(int number);
enum Direction getDirectionGivenRelative(enum Direction direction, enum RelativeDirection relativeDirection);
enum Direction getDirectionFromString(char string[]);
char* getStringFromDirection(enum Direction direction);

#endif //CROSSROADSIMULATION_FORMATTING_H
