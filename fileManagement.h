#ifndef CROSSROADSIMULATION_FILEMANAGEMENT_H
#define CROSSROADSIMULATION_FILEMANAGEMENT_H

#include "crossroadTypes.h"
#include "stdio.h"

void saveDataToFile(FILE* file, const struct CrossroadManager* m);
void getVehiclesFromFile(struct Vehicle** vehicles, FILE* file, int vehicleLength, int vehicleCapacity);
void getLanesFromFile(struct Lane** lanes, FILE* file, int laneAmount, enum Direction roadDirection);
struct Road getRoadFromFile(FILE* file, enum Direction direction);
void getCrossroadStatistics(FILE* file, struct CrossroadStatistics* statistics);
void getCrossroadData(FILE* file, int* trafficLightCooldown, int* timestamp, bool* isGreenLight, int* currentCarId);
#endif //CROSSROADSIMULATION_FILEMANAGEMENT_H
