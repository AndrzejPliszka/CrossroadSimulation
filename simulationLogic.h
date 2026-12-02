#ifndef CROSSROADSIMULATION_SIMULATIONLOGIC_H
#define CROSSROADSIMULATION_SIMULATIONLOGIC_H

#include "crossroadTypes.h"

void initializeRoadsWithoutFile(struct Road roads[maxDirections], int laneAmount);
void updateAverageWaitingTimeAccordingToCarsOnCrossroad(struct CrossroadManager* m);
struct CrossroadManager initializeCrossroadManager(char filePath[]);
void freeAllMemory(const struct CrossroadManager* m);
void updateTrafficLights(struct CrossroadManager* m);
void runTickOfSimulation(struct CrossroadManager* m);

#endif //CROSSROADSIMULATION_SIMULATIONLOGIC_H
