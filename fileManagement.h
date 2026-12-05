#ifndef CROSSROADSIMULATION_FILEMANAGEMENT_H
#define CROSSROADSIMULATION_FILEMANAGEMENT_H

#include "crossroadTypes.h"
#include "stdio.h"

bool getInt(char* buffer, int* number);
bool getDouble(char* buffer, double* number);
void saveDataToFile(FILE* file, const struct CrossroadManager* m);
bool getVehiclesFromFile(struct Vehicle** vehicles, FILE* file, int vehicleLength, int vehicleCapacity);
bool getLanesFromFile(struct Lane** lanes, FILE* file, int laneAmount, enum Direction roadDirection);
struct Road getRoadFromFile(FILE* file, enum Direction direction);
bool getCrossroadStatistics(FILE* file, struct CrossroadStatistics* statistics);
bool getCrossroadData(FILE* file, int* trafficLightCooldown, int* timestamp, bool* isGreenLight, int* currentCarId);
#endif //CROSSROADSIMULATION_FILEMANAGEMENT_H
