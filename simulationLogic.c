#include "stdio.h"
#include "stdlib.h"

#include "simulationLogic.h"

#include "crossroadTypes.h"
#include "carManager.h"
#include "fileManagement.h"


void initializeRoadsWithoutFile(struct Road roads[maxDirections]) {
    for (int i = 0; i < maxDirections; ++i) {
        const int laneAmount = i + 1;
        const auto lanes = (struct Lane*)calloc(laneAmount, sizeof(struct Lane));

        for (int j = 0; j < laneAmount; ++j) {
            lanes[j] = (struct Lane){
                .id = j,
                .vehiclesLength = 0,
                .vehiclesCapacity = 0,
                .vehiclesOnLane = nullptr,
            };
        }

        roads[i].direction = i;
        roads[i].numberOfLanes = laneAmount;
        roads[i].carSpawnProbability = 0.3;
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

struct CrossroadManager initializeCrossroadManager(char filePath[]) {
    int timestamp = 0;
    bool isHorizontalLightGreen = true;
    int currentCarId = 0;
    int trafficLightChange = 5;

    struct CrossroadStatistics stats = {};
    struct Road roads[maxDirections] = {};
    if (filePath != nullptr) {
        FILE *f = fopen(filePath, "r");
        if (f == nullptr) {
            perror("YOU TRIED TO OPEN FILE THAT DOESN'T EXIST!\nInitializing default crossroad instead\n");
            return initializeCrossroadManager(nullptr);
        }
        getCrossroadData(f, &trafficLightChange, &timestamp, &isHorizontalLightGreen, &currentCarId);
        getCrossroadStatistics(f, &stats);

        for (int i = 0; i < maxDirections; ++i) {
            roads[i] = getRoadFromFile(f, i);
        }
        fclose(f);
    } else {
        initializeRoadsWithoutFile(roads);
    }

    return (struct CrossroadManager){
        .roads = {roads[0], roads[1], roads[2], roads[3]},
        .statistics = stats,

        .currentTimestamp = timestamp,
        .isHorizontalLightGreen = isHorizontalLightGreen,
        .currentCarId = currentCarId,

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
    if (m->currentTimestamp % m->trafficLightChangeCooldown == 0) {
        m->isHorizontalLightGreen = !m->isHorizontalLightGreen;
    }
}

void runTickOfSimulation(struct CrossroadManager* m) {
    m->currentTimestamp += 1;
    simulateCarMovement(m);
    spawnNewCars(m);
    updateTrafficLights(m);
}
