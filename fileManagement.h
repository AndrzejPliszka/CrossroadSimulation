#ifndef CROSSROADSIMULATION_FILEMANAGEMENT_H
#define CROSSROADSIMULATION_FILEMANAGEMENT_H

#include "crossroadTypes.h"
#include "stdio.h"

void saveDataToFile(FILE* file, const struct CrossroadManager* m);
void getVehiclesFromFile(struct Vehicle** vehicles, FILE* file, int vehicleLength, int vehicleCapacity);
void getLanesFromFile(struct Lane** lanes, FILE* file, int laneAmount);
struct Road getRoadFromFile(FILE* file, int laneAmount, enum Direction direction);
void getConstCrossroadDataFromFile(FILE* file, int* trafficLightCooldown, int* laneNumber);
void getChangingCrossroadDataFromFile(FILE* file, int* timestamp, bool* isGreenLight, int* carCounter, int* carId);

#endif //CROSSROADSIMULATION_FILEMANAGEMENT_H
