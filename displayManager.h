#ifndef CROSSROADSIMULATION_DISPLAYMANAGER_H
#define CROSSROADSIMULATION_DISPLAYMANAGER_H

#include "crossroadTypes.h"

struct DataAboutDisplay {
    const int northLaneAmount;
    const int southLaneAmount;
    const int eastLaneAmount;
    const int westLaneAmount;

    const int crossroadHeight;
    const int crossroadWidth;
};

void setupMenu();
unsigned int getSeedFromUser();
bool getFilePathFromUser(char* path, const char* messageToUser);
void printRoadInfo(enum Direction direction, const struct CrossroadManager* m);
void displayCrossroad(const struct CrossroadManager* m, const struct DataAboutDisplay* d);
void displaySimulationInfo(const struct CrossroadManager* m, const struct DataAboutDisplay* d);
void displayCarLine(int laneId, int carAmount, enum Direction roadDirection, const struct DataAboutDisplay* d);
void displayCars(const struct CrossroadManager* m, const struct DataAboutDisplay *d);
void displaySimulation(const struct CrossroadManager* m);
void displaySummary(const struct CrossroadManager *m);
int getCharacter();

#endif //CROSSROADSIMULATION_DISPLAYMANAGER_H
