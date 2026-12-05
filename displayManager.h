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

struct RoadUserData {
    int numberOfLanes;
    double carSpawnProbability;
};

struct DataFromUser {
    int trafficLightChange;
    struct RoadUserData roadData[4];
};

void setupMenu();
unsigned int getSeedFromUser();
bool getStringFromUser(char* string, const char* messageToUser);
struct DataFromUser getInfoFromUser();
FILE* getFileFromUser();
void printRoadInfo(enum Direction direction, const struct CrossroadManager* m);
void displayCrossroad(const struct CrossroadManager* m, const struct DataAboutDisplay* d);
void displaySimulationInfo(const struct CrossroadManager* m, const struct DataAboutDisplay* d);
void displayCarLine(int laneId, int carAmount, enum Direction direction, const struct DataAboutDisplay* d, const struct Vehicle* cars);
void displayCars(const struct CrossroadManager* m, const struct DataAboutDisplay *d);
void displaySimulation(const struct CrossroadManager* m);
void displaySavingMenu(const struct CrossroadManager* m);
void displaySummary(const struct CrossroadManager *m);
void displayFileError();
int getCharacter();

#endif //CROSSROADSIMULATION_DISPLAYMANAGER_H
