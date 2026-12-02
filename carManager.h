#ifndef CROSSROADSIMULATION_CARMANAGER_H
#define CROSSROADSIMULATION_CARMANAGER_H

#include "crossroadTypes.h"

void addSpecificCarToLane(struct Lane* lane, const struct Vehicle* car);
int getCarWaitingTime(const struct Vehicle* car, int currentTimestamp);
void updateCrossroadStatisticsOnCarDeletion(const struct Vehicle* car, struct CrossroadStatistics* stats, int timestamp);
//void addNewCarToLane(struct Lane* lane, int currentTimestamp);
struct Vehicle deleteNthCarFromLane(struct Lane* lane, int n);
void deleteCarFromLane(struct CrossroadManager* m, const int laneId, const enum Direction laneDirection);
void deleteCarsFromLanes(struct CrossroadManager* m);
void moveCarsToAvailableLanes(const struct CrossroadManager* m);
void spawnNewCars(struct CrossroadManager* m);
void simulateCarMovement(struct CrossroadManager* m);

#endif //CROSSROADSIMULATION_CARMANAGER_H
