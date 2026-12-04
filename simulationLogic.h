#ifndef CROSSROADSIMULATION_SIMULATIONLOGIC_H
#define CROSSROADSIMULATION_SIMULATIONLOGIC_H

#include "crossroadTypes.h"
#include "displayManager.h"

void initializeRoadsWithoutFile(struct Road roads[maxDirections], const struct DataFromUser* userTypedData);
void updateAverageWaitingTimeAccordingToCarsOnCrossroad(struct CrossroadManager* m);
struct CrossroadManager initializeCrossroadManager(FILE* f, const struct DataFromUser* userTypedData);
void freeAllMemory(const struct CrossroadManager* m);
void updateTrafficLights(struct CrossroadManager* m);
void runTickOfSimulation(struct CrossroadManager* m);

#endif //CROSSROADSIMULATION_SIMULATIONLOGIC_H
