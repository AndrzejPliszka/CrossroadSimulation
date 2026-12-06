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

enum CarDisplayMethod {
    displayGraphic,
    displayId,
    displayTimestamp,
};

void setupMenu();
unsigned int getSeedFromUser();
bool getStringFromUser(char* string, const char* messageToUser);
bool getTrafficLightCooldownFromUser(int* trafficLightCooldown);
bool getAmountOfLanesFromUser(enum Direction direction, int *amountOfLanes);
bool getCarProbabilityFromUser(enum Direction direction, double* carProbability);
struct DataFromUser getInfoFromUser();
FILE* getFileFromUser();
void printRoadInfo(enum Direction direction, const struct CrossroadManager* m);
void displayCrossroad(const struct CrossroadManager* m, const struct DataAboutDisplay* d);
void displaySimulationInfo(const struct CrossroadManager* m, const struct DataAboutDisplay* d);
void displayCarLane(int laneId, int len, enum Direction dir, const struct DataAboutDisplay* d, const struct Vehicle* cars);
void displayCars(const struct CrossroadManager* m, const struct DataAboutDisplay *d);
void displaySimulation(const struct CrossroadManager* m);
void displayTrafficLights(const struct CrossroadManager* m, const struct DataAboutDisplay* d);
void displayLineOfCars(int x, int y, enum Direction dir, int len, const struct Vehicle* cars);
void displayCarsAtTheEndOfRoad(enum Direction dir, int laneId, int len, const struct Vehicle* cars, const struct DataAboutDisplay* d);
void displayPassedCars(const struct PassedVehicle v[], int vehiclesLength, const struct DataAboutDisplay* d);
void displaySavingMenu(const struct CrossroadManager* m);
void displaySummary(const struct CrossroadManager *m);
void displayFileError();

#endif //CROSSROADSIMULATION_DISPLAYMANAGER_H
