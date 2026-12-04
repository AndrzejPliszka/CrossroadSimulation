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

enum Direction getDirectionGivenRelative(const enum Direction direction, const enum RelativeDirection relativeDirection) {
    switch (direction) {
        case west:
            switch (relativeDirection) {
                case left: return north;
                case forward: return east;
                case right: return south;
            }
        case east:
            switch (relativeDirection) {
                case right: return north;
                case forward: return west;
                case left: return south;
            }
        case north:
            switch (relativeDirection) {
                case right: return west;
                case forward: return south;
                case left: return east;
            }
        case south:
            switch (relativeDirection) {
                case left: return west;
                case forward: return north;
                case right: return east;
            }
        default:
            perror("CRITICAL ERROR");
            return north;
    }
}

void deleteCarsFromRoad(struct CrossroadManager* m, const enum Direction roadDir, const enum VehiclePriorities prio) {
    for (int i = 0; i < m->roads[roadDir].numberOfLanes; ++i) {
        if (m->roads[roadDir].lanes[i].vehiclesLength > 0) {
            const enum RelativeDirection relativeDirection = m->roads[roadDir].lanes[i].direction;
            if (prio == priorityPrivileged)
                continue;
            if (prio == priorityForwardRight && relativeDirection == left)
                continue;
            if (prio == priorityLeft && (relativeDirection == right || relativeDirection == forward))
                continue;

            if (relativeDirection == left) {
                bool canSafelyDrive = true;
                for (int j = 0; j < m->numberOfPassedVehicles; ++j) {
                    if (m->passedVehicles[j].direction == getDirectionGivenRelative(roadDir, forward) &&
                        (m->passedVehicles[j].relativeDirection == forward || (
                            m->passedVehicles[j].relativeDirection == right
                            && m->roads[getDirectionGivenRelative(roadDir, right)].numberOfLanes == 1)))
                        canSafelyDrive = false;
                }
                if (!canSafelyDrive)
                    continue;
            }

            const struct Vehicle deletedCar = deleteNthCarFromLane(&m->roads[roadDir].lanes[i], 0);
            updateCrossroadStatisticsOnCarDeletion(&deletedCar, &m->statistics, m->currentTimestamp);

            if (deletedCar.isPrivileged && (roadDir == west || roadDir == east)) --m->horizontalPrivilegedVehiclesCounter;
            else if (deletedCar.isPrivileged && (roadDir == north || roadDir == south)) --m->verticalPrivilegedVehiclesCounter;

            ++m->roads[roadDir].roadCarCounter;
            m->passedVehicles[m->numberOfPassedVehicles] = (struct PassedVehicle){
                .direction = roadDir,
                .laneId = i,
                .relativeDirection = m->roads[roadDir].lanes[i].direction,
                .vehicle = deletedCar
            };
            ++m->numberOfPassedVehicles;
        }
    }
}

void deleteDrivenCars(struct CrossroadManager* m) {
    m->numberOfPassedVehicles = 0;
    for (int i = 0; i < maxVehiclePriorities; ++i) {
        if (m->isVerticalLightGreen) {
            deleteCarsFromRoad(m, north, i);
            deleteCarsFromRoad(m, south, i);
        }
        else {
            deleteCarsFromRoad(m, east, i);
            deleteCarsFromRoad(m, west, i);
        }
    }
}

void moveCarsToAvailableLanes(const struct CrossroadManager* m) {
    for (int i = 0; i < maxDirections; ++i) {
        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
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

            if (j < m->roads[i].numberOfLanes - 1) {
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
        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            const double randomNum = (double)rand()/(double)RAND_MAX;
            if (randomNum <= m->roads[i].carSpawnProbability) {
                const double chanceOfPrivileged = m->roads[i].carSpawnProbability * 0.1;
                const auto car = (struct Vehicle){
                    .id = m->currentCarId,
                    .creationTimestamp = m->currentTimestamp,
                    .isPrivileged = randomNum < chanceOfPrivileged ? true : false
                };
                if (car.isPrivileged && (i == west || i == east)) ++m->horizontalPrivilegedVehiclesCounter;
                else if (car.isPrivileged && (i == north || i == south)) ++m->verticalPrivilegedVehiclesCounter;

                ++m->currentCarId;
                addSpecificCarToLane(&m->roads[i].lanes[j], &car);
            }
        }
    }
}

void simulateCarMovement(struct CrossroadManager* m) {
    deleteDrivenCars(m);
    moveCarsToAvailableLanes(m);
}



