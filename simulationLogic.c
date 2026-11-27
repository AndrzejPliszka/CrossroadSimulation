#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "assert.h"

#include "simulationLogic.h"
#include "globalVariables.h"
#include "crossroadTypes.h"
#include "formatting.h"
#include "carManager.h"

struct CrossroadManager initializeCrossroadManager(char filePath[], double carSpawnRates[]) {
    if (carSpawnRates == nullptr)
        perror("You didn't specify carSpawnRates! (give double Array of length of Direction::maxDirections");

    int timestamp = 0;
    enum Direction direction = maxDirections;
    if (filePath != nullptr) {
        FILE *f = fopen(filePath, "r");
        if (f == nullptr) {
            perror("YOU TRIED TO OPEN FILE THAT DOESN'T EXIST!\nInitializing default crossroad instead\n");
            initializeCrossroadManager(nullptr, carSpawnRates);
        }

        char tmp[100] = {};
        //get timestamp
        fgets(tmp, sizeof(tmp), f);
        timestamp = (int)strtol(tmp, nullptr, 10); //strtol is used to convert char* to int
        if (timestamp < 0) {
            perror("Timestamp in file should be positive! Resetting timestamp to 0!\n");
            timestamp = 0;
        }

        char directionString[7] = {};
        fgets(directionString, sizeof(directionString), f);
        directionString[strcspn(directionString, "\n")] = '\0';

        direction = getDirectionFromString(directionString);
        if (direction == maxDirections) {
            perror("Wrong direction specified in file! Allowed directions are west, east, north and south!\n");
        }
    }

    const struct Lane lane = {
        0,
        nullptr,
        0,
        0};

    struct Lane carLane = lane;
    addNewCarToLane(&carLane, 0);

    struct Road roads[4];
    for (int i = 0; i < 4; ++i) {
        const struct Road road = {
            .direction = i,
            .lanes = malloc(sizeof(struct Lane) * numberOfLanes),
            .carSpawnProbability = carSpawnRates[i],
        };

        assert(road.carSpawnProbability <= 1 && road.carSpawnProbability >= 0
            && "carSpawnProbability needs to be between 0 and 1");

        for (int laneIndex = 0; laneIndex < numberOfLanes; ++laneIndex) {
            road.lanes[laneIndex] = direction == i ? carLane : lane;
        }

        roads[i] = road;
    }

    return (struct CrossroadManager){
        .currentTimestamp = timestamp,
        .isHorizontalLightGreen = true,
        .carCounter = 0,
        .roads = {roads[0], roads[1], roads[2], roads[3]},

        .trafficLightChangeCooldown = trafficLightChangeCooldown,
        .numberOfLanes = numberOfLanes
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
