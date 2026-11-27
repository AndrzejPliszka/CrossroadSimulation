#ifndef CROSSROADSIMULATION_SIMULATIONLOGIC_H
#define CROSSROADSIMULATION_SIMULATIONLOGIC_H

struct CrossroadManager initializeCrossroadManager(char filePath[], double carSpawnRates[]);
void updateTrafficLights(struct CrossroadManager* m);
void runTickOfSimulation(struct CrossroadManager* m);

#endif //CROSSROADSIMULATION_SIMULATIONLOGIC_H
