#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "assert.h"

#include "simulationLogic.h"

#include <time.h>

#include "globalVariables.h"
#include "crossroadTypes.h"
#include "formatting.h"
#include "carManager.h"

struct Vehicle* getCarsFromFile(FILE* file, const int vehicleLength, const int vehicleCapacity) {
    char buffer[100];
    auto vehicles = (struct Vehicle*)calloc(vehicleCapacity, sizeof(struct Vehicle));
    for (int i = 0; i < vehicleLength; ++i) {
        fgets(buffer, sizeof buffer, file);

        const int id = (int)strtol(strtok(buffer, " "), nullptr, 10);
        const int creationTimestamp = (int)strtol(strtok(nullptr, " "), nullptr, 10);

        vehicles[i] = (struct Vehicle){
            .id = id,
            .creationTimestamp = creationTimestamp,
        };
    }

    return vehicles;
}

struct Lane* getLanesFromFile(FILE* file, const int laneAmount) {
    char buffer[100];
    auto const lanes = (struct Lane*)malloc(sizeof(struct Lane) * laneAmount);
    for (int i = 0; i < laneAmount; ++i) {
        fgets(buffer, sizeof buffer, file);

        const int vehiclesLength = (int) strtol(strtok(buffer, " "), nullptr, 10);
        const int vehiclesCapacity = (int) strtol(strtok(nullptr, " "), nullptr, 10);

        struct Vehicle* vehicles = getCarsFromFile(file, vehiclesLength, vehiclesCapacity);

        lanes[i] = (struct Lane){
            .id = i,
            .vehiclesLength = vehiclesLength,
            .vehiclesCapacity = vehiclesCapacity,
            .vehiclesOnLane = vehicles,
        };

        printf("%d %d %d\n", lanes[i].id, lanes[i].vehiclesLength, lanes[i].vehiclesCapacity);
    }

    return lanes;
}

struct Road getRoadFromFile(FILE* file, const int laneAmount) {
    char buffer[50];
    fgets(buffer, sizeof buffer, file);

    char* directionString = strtok(buffer, " ");
    const enum Direction direction = getDirectionFromString(directionString);
    if (direction == maxDirections)
        perror("WRONG FILE FORMAT!!!");

    const double probability = strtod(strtok(nullptr, " "), nullptr);

    struct Lane* lanes = getLanesFromFile(file, laneAmount);

    return (struct Road){
        .direction = direction,
        .carSpawnProbability = probability,
        .lanes = lanes,
    };
}

void getConstCrossroadDataFromFile(FILE* file, int* trafficLightCooldown, int* laneNumber) {
    char buffer[30];
    fgets(buffer, sizeof buffer, file);

    *trafficLightCooldown = (int)strtol(strtok(buffer, " "), nullptr, 10);
    *laneNumber = (int)strtol(strtok(nullptr, " "), nullptr, 10);
}

void getChangingCrossroadDataFromFile(FILE* file, int* timestamp, bool* isGreenLight, int* carCounter) {
    char buffer[30];
    fgets(buffer, sizeof buffer, file);

    *timestamp = (int)strtol(strtok(buffer, " "), nullptr, 10);
    *isGreenLight = (bool)strtol(strtok(nullptr, " "), nullptr, 10);
    *carCounter = (int)strtol(strtok(nullptr, " "), nullptr, 10);
}

struct CrossroadManager initializeCrossroadManager(char filePath[]) {
    int timestamp = 0;
    bool isHorizontalLightGreen = true;
    int carCounter = 0;

    int trafficLightChange = 5;
    int amountOfLanes = 1;

    struct Road roads[4] = {};
    if (filePath != nullptr) {
        FILE *f = fopen(filePath, "r");
        if (f == nullptr) {
            perror("YOU TRIED TO OPEN FILE THAT DOESN'T EXIST!\nInitializing default crossroad instead\n");
            initializeCrossroadManager(nullptr);
        }

        getConstCrossroadDataFromFile(f, &trafficLightChange, &amountOfLanes);
        getChangingCrossroadDataFromFile(f, &timestamp, &isHorizontalLightGreen, &carCounter);

        printf("Vars from file %d %d\n", trafficLightChange, amountOfLanes);
        printf("More vars from file %d %d %d\n", timestamp, isHorizontalLightGreen, carCounter);

        for (int i = 0; i < 4; ++i) {
            roads[i] = getRoadFromFile(f, amountOfLanes);
        }
    }

    return (struct CrossroadManager){
        .currentTimestamp = timestamp,
        .isHorizontalLightGreen = isHorizontalLightGreen,
        .carCounter = carCounter,
        .roads = {roads[0], roads[1], roads[2], roads[3]},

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
