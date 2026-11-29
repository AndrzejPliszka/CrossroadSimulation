#include "stdio.h"
#include "stdlib.h"

#include "simulationLogic.h"

#include "crossroadTypes.h"
#include "carManager.h"
#include "fileManagement.h"


void initializeRoadsWithoutFile(struct Road roads[maxDirections], const int laneAmount) {
    for (int i = 0; i < maxDirections; ++i) {
        const auto lanes = (struct Lane*)calloc(laneAmount, sizeof(struct Lane));

        for (int j = 0; j < laneAmount; ++j) {
            lanes[j] = (struct Lane){
                .id = j,
                .vehiclesLength = 0,
                .vehiclesCapacity = 1,
                .vehiclesOnLane = (struct Vehicle*)malloc(sizeof(struct Vehicle)),
            };
        }

        roads[i].direction = i;
        roads[i].carSpawnProbability = 0.3;
        roads[i].lanes = lanes;
    }
}

void freeAllMemory(const struct CrossroadManager* m) {
    for (int i = 0; i < maxDirections; ++i) {
        for (int j = 0; j < m->numberOfLanes; ++j) {
            free(m->roads[i].lanes[j].vehiclesOnLane);
        }
        free(m->roads[i].lanes);
    }
}

struct CrossroadManager initializeCrossroadManager(char filePath[]) {
    int timestamp = 0;
    bool isHorizontalLightGreen = true;

    int carCounter = 0;
    int currentCarId = 0;

    int trafficLightChange = 5;
    int amountOfLanes = 1;

    struct Road roads[maxDirections] = {};
    if (filePath != nullptr) {
        FILE *f = fopen(filePath, "r");
        if (f == nullptr) {
            perror("YOU TRIED TO OPEN FILE THAT DOESN'T EXIST!\nInitializing default crossroad instead\n");
            return initializeCrossroadManager(nullptr);
        }
        getConstCrossroadDataFromFile(f, &trafficLightChange, &amountOfLanes);
        getChangingCrossroadDataFromFile(f, &timestamp, &isHorizontalLightGreen, &carCounter, &currentCarId);

        for (int i = 0; i < maxDirections; ++i) {
            roads[i] = getRoadFromFile(f, amountOfLanes, i);
        }
        fclose(f);
    } else {
        initializeRoadsWithoutFile(roads, amountOfLanes);
    }

    return (struct CrossroadManager){
        .currentTimestamp = timestamp,
        .isHorizontalLightGreen = isHorizontalLightGreen,
        .roads = {roads[0], roads[1], roads[2], roads[3]},

        .carCounter = carCounter,
        .currentCarId = currentCarId,

        .trafficLightChangeCooldown = trafficLightChange,
        .numberOfLanes = amountOfLanes
    };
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
