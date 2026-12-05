#include "stdio.h"
#include "stdlib.h"

#include "simulationLogic.h"

#include "crossroadTypes.h"
#include "carManager.h"
#include "displayManager.h"
#include "fileManagement.h"


void initializeRoadsWithoutFile(struct Road roads[maxDirections], const struct DataFromUser* userTypedData) {
    for (int i = 0; i < maxDirections; ++i) {
        const int laneAmount = userTypedData == nullptr ? (i + 1) : userTypedData->roadData[i].numberOfLanes;
        const auto lanes = (struct Lane*)calloc(laneAmount, sizeof(struct Lane));
        const enum Direction dir = i;

        for (int j = 0; j < laneAmount; ++j) {
            enum RelativeDirection relativeDirection = forward;
            if (j < laneAmount / 3)
                relativeDirection = (dir == south || dir == west) ? left : right;
            else if (j >= laneAmount - laneAmount/3)
                relativeDirection = (dir == south || dir == west) ? right : left;

            lanes[j] = (struct Lane){
                .id = j,
                .vehiclesLength = 0,
                .vehiclesCapacity = 0,
                .direction = relativeDirection,
                .vehiclesOnLane = nullptr,
            };
        }

        roads[i].direction = i;
        roads[i].numberOfLanes = laneAmount;
        roads[i].carSpawnProbability = userTypedData == nullptr ? 0.3 : userTypedData->roadData[i].carSpawnProbability;
        roads[i].lanes = lanes;
    }
}

void freeAllMemory(const struct CrossroadManager* m) {
    for (int i = 0; i < maxDirections; ++i) {
        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            free(m->roads[i].lanes[j].vehiclesOnLane);
        }
        free(m->roads[i].lanes);
    }
}

struct CrossroadManager initializeCrossroadManager(FILE* f, const struct DataFromUser* userTypedData) {
    int timestamp = 0;
    bool isVerticalLightGreen = true;
    int currentCarId = 0;
    int trafficLightChange = userTypedData == nullptr ? 5 : userTypedData->trafficLightChange;

    struct CrossroadStatistics stats = {};
    struct Road roads[maxDirections] = {};

    if (f != nullptr) {
        if (!getCrossroadData(f, &trafficLightChange, &timestamp, &isVerticalLightGreen, &currentCarId))
            displayFileError();

        if (!getCrossroadStatistics(f, &stats))
            displayFileError();

        for (int i = 0; i < maxDirections; ++i) {
            roads[i] = getRoadFromFile(f, i);
        }
        fclose(f);
    } else {
        initializeRoadsWithoutFile(roads, userTypedData);
    }

    int maxNumberOfPassedVehicles = 0;
    for (int i = 0; i < maxDirections; ++i)
        maxNumberOfPassedVehicles += roads[i].numberOfLanes;

    return (struct CrossroadManager){
        .roads = {roads[0], roads[1], roads[2], roads[3]},
        .statistics = stats,
        .numberOfPassedVehicles = maxNumberOfPassedVehicles,
        .passedVehicles = nullptr,

        .currentTimestamp = timestamp,
        .isVerticalLightGreen = isVerticalLightGreen,
        .currentCarId = currentCarId,

        .horizontalPrivilegedVehiclesCounter = 0,
        .verticalPrivilegedVehiclesCounter = 0,

        .trafficLightChangeCooldown = trafficLightChange,
    };
}

void updateAverageWaitingTimeAccordingToCarsOnCrossroad(struct CrossroadManager* m) {
    int totalCarsLeftOnCrossroad = 0;
    for (int i = 0; i < maxDirections; ++i) {
        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            for (int k = 0; k < m->roads[i].lanes[j].vehiclesLength; ++k) {
                updateCrossroadStatisticsOnCarDeletion(
                    &m->roads[i].lanes[j].vehiclesOnLane[k],
                    &m->statistics,
                    m->currentTimestamp);
                ++totalCarsLeftOnCrossroad;
            }
        }
    }
    m->statistics.carCounter -= totalCarsLeftOnCrossroad;
}

void updateTrafficLights(struct CrossroadManager* m) {
    if (m->currentTimestamp % (m->trafficLightChangeCooldown * 2) < m->trafficLightChangeCooldown) {
        m->isVerticalLightGreen = false;
    } else {
        m->isVerticalLightGreen = true;
    }

    if (m->horizontalPrivilegedVehiclesCounter > m->verticalPrivilegedVehiclesCounter)
        m->isVerticalLightGreen = false;
    if (m->horizontalPrivilegedVehiclesCounter < m->verticalPrivilegedVehiclesCounter)
        m->isVerticalLightGreen = true;
}

void runTickOfSimulation(struct CrossroadManager* m) {
    m->currentTimestamp += 1;
    simulateCarMovement(m);
    spawnNewCars(m);
    updateTrafficLights(m);
}
