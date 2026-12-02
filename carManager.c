#include <stdlib.h>
#include <stdio.h>

#include "carManager.h"

void addSpecificCarToLane(struct Lane* lane, const struct Vehicle* car) {
    if (lane->vehiclesOnLane == nullptr) {
        lane->vehiclesOnLane = (struct Vehicle*)malloc(sizeof (struct Vehicle) * ++lane->vehiclesCapacity);
    }
    else if (lane->vehiclesCapacity - lane->vehiclesLength == 0) {
        struct Vehicle* newVehiclesArray = realloc(lane->vehiclesOnLane,
            sizeof (struct Vehicle) * ++lane->vehiclesCapacity);

        if (newVehiclesArray != nullptr) {
            lane->vehiclesOnLane = newVehiclesArray;
        }
        else
            fprintf(stderr, "WARNING: MEMORY ERROR!");
    }
    lane->vehiclesOnLane[lane->vehiclesLength++] = *car;
}

/*void addNewCarToLane(struct Lane* lane, const int currentTimestamp) {
    static int currentVehicleId = 0;
    const struct Vehicle car = {currentVehicleId, currentTimestamp};
    addSpecificCarToLane(lane, &car);
    ++currentVehicleId;
}*/

int getCarWaitingTime(const struct Vehicle* car, const int currentTimestamp) {
    return currentTimestamp - car->creationTimestamp;
}

void updateCrossroadStatisticsOnCarDeletion(const struct Vehicle* car, struct CrossroadStatistics* stats, const int timestamp) {
    if (stats != nullptr) {//if n == 0, it means that car has driven through crossroad
        const double newSum = stats->averageWaitingTime * stats->carCounter + getCarWaitingTime(car, timestamp);
        stats->averageWaitingTime = newSum / (stats->carCounter + 1);
        ++(stats->carCounter);
    }
}

struct Vehicle deleteNthCarFromLane(struct Lane* lane, const int n) {
    if (n < 0 || lane->vehiclesLength <= n) {
        fprintf(stderr, "INVALID n VALUE!! returning wrong object!!!");
        return (struct Vehicle){-1, -1};
    }
    struct Vehicle deletedVehicle = {};
    for (int i = n; i < lane->vehiclesLength; ++i) {
        if (i == n)
            deletedVehicle = lane->vehiclesOnLane[i];
        lane->vehiclesOnLane[i] = lane->vehiclesOnLane[i+1];
    }
    --lane->vehiclesLength;
    return deletedVehicle;
}

void deleteCarFromLane(struct CrossroadManager* m, const int laneId, const enum Direction laneDirection) {
    if (m->roads[laneDirection].lanes[laneId].vehiclesLength > 0) {
        const struct Vehicle deletedCar = deleteNthCarFromLane(&m->roads[laneDirection].lanes[laneId], 0);
        updateCrossroadStatisticsOnCarDeletion(&deletedCar, &m->statistics, m->currentTimestamp);
        ++m->roads[laneDirection].roadCarCounter;
    }
}

void deleteCarsFromLanes(struct CrossroadManager* m) {
    for (int i = 0; i < m->numberOfLanes; ++i) {
        if (m->isHorizontalLightGreen) {
            deleteCarFromLane(m, i, north);
            deleteCarFromLane(m, i, south);
        }
        else {
            deleteCarFromLane(m, i, east);
            deleteCarFromLane(m, i, west);
        }
    }
}

void moveCarsToAvailableLanes(const struct CrossroadManager* m) {
    for (int i = 0; i < maxDirections; ++i) {
        for (int j = 0; j < m->numberOfLanes; ++j) {
            if (j > 0) {
                const int currentLaneLength = m->roads[i].lanes[j].vehiclesLength;
                const int leftLaneLength = m->roads[i].lanes[j-1].vehiclesLength;
                const int carDifference = currentLaneLength - leftLaneLength;
                if (carDifference >= 2) {
                    struct Vehicle movedCar = deleteNthCarFromLane(
                        &m->roads[i].lanes[j],
                        leftLaneLength +1);
                    addSpecificCarToLane(&m->roads[i].lanes[j-1], &movedCar);
                }
            }

            if (j < m->numberOfLanes - 1) {
                const int currentLaneLength = m->roads[i].lanes[j].vehiclesLength;
                const int rightLaneLength = m->roads[i].lanes[j+1].vehiclesLength;
                const int carDifference = currentLaneLength - rightLaneLength;
                if (carDifference >= 2) {
                    struct Vehicle movedCar = deleteNthCarFromLane(
                        &m->roads[i].lanes[j],
                        rightLaneLength +1);
                    addSpecificCarToLane(&m->roads[i].lanes[j+1], &movedCar);
                }
            }
        }
    }
}

void spawnNewCars(struct CrossroadManager* m) {
    for (int i = 0; i < maxDirections; ++i) {
        for (int j = 0; j < m->numberOfLanes; ++j) {
            const double randomNum = (double)rand()/(double)RAND_MAX;
            if (randomNum <= m->roads[i].carSpawnProbability) {
                const auto car = (struct Vehicle){
                    .id = m->currentCarId,
                    .creationTimestamp = m->currentTimestamp,
                };
                ++m->currentCarId;
                addSpecificCarToLane(&m->roads[i].lanes[j], &car);
            }
        }
    }
}

void simulateCarMovement(struct CrossroadManager* m) {
    deleteCarsFromLanes(m);
    if (m->numberOfLanes > 1)
        moveCarsToAvailableLanes(m);
}



