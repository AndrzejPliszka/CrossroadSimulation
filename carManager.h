#ifndef CROSSROADSIMULATION_CARMANAGER_H
#define CROSSROADSIMULATION_CARMANAGER_H

#include "crossroadTypes.h"

enum VehiclePriorities {
    priorityPrivileged,
    priorityForwardRight,
    priorityLeft,
    maxVehiclePriorities
};

void addSpecificCarToLane(struct Lane* lane, const struct Vehicle* car);
int getCarWaitingTime(const struct Vehicle* car, int currentTimestamp);
void updateCrossroadStatisticsOnCarDeletion(const struct Vehicle* car, struct CrossroadStatistics* stats, int timestamp);
//void addNewCarToLane(struct Lane* lane, int currentTimestamp);
struct Vehicle deleteNthCarFromLane(struct Lane* lane, int n);
void deleteCarsFromRoad(struct CrossroadManager* m, enum Direction roadDir, enum VehiclePriorities prio);
void deleteDrivenCars(struct CrossroadManager* m);
void moveCarsToAvailableLanes(const struct CrossroadManager* m);
void spawnNewCars(struct CrossroadManager* m);
void simulateCarMovement(struct CrossroadManager* m);

#endif //CROSSROADSIMULATION_CARMANAGER_H
