#ifndef CROSSROADSIMULATION_SIMULATIONLOGIC_H
#define CROSSROADSIMULATION_SIMULATIONLOGIC_H

struct Road getRoadFromFile(FILE* file, int laneAmount);
void getConstCrossroadDataFromFile(FILE* file, int* trafficLightCooldown, int* laneNumber);
void getChangingCrossroadDataFromFile(FILE* file, int* timestamp, bool* isGreenLight, int* carCounter);
struct CrossroadManager initializeCrossroadManager(char filePath[]);
void updateTrafficLights(struct CrossroadManager* m);
void runTickOfSimulation(struct CrossroadManager* m);

#endif //CROSSROADSIMULATION_SIMULATIONLOGIC_H
