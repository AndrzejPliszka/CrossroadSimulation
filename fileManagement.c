#include "string.h"
#include "stdio.h"
#include "stdlib.h"

#include "fileManagement.h"

void saveDataToFile(FILE* file, const struct CrossroadManager* m) {
    fprintf(file, "%d %d %d %d\n",
        m->trafficLightChangeCooldown,
        m->currentTimestamp,
        m->isVerticalLightGreen,
        m->currentCarId);

    fprintf(file, "%d %f\n",
        m->statistics.carCounter,
        m->statistics.averageWaitingTime);

    for (int i = 0; i < maxDirections; ++i) {
        fprintf(file, "%d %f %d\n",
            m->roads[i].numberOfLanes,
            m->roads[i].carSpawnProbability,
            m->roads[i].roadCarCounter);

        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            fprintf(file, "%d %d\n", m->roads[i].lanes[j].vehiclesLength, m->roads[i].lanes[j].vehiclesCapacity);
            for (int k = 0; k < m->roads[i].lanes[j].vehiclesLength; ++k) {
                fprintf(file,
                    "%d %d\n",
                    m->roads[i].lanes[j].vehiclesOnLane[k].id,
                    m->roads[i].lanes[j].vehiclesOnLane[k].creationTimestamp);
            }
        }
    }
}

void getVehiclesFromFile(struct Vehicle** vehicles, FILE* file, const int vehicleLength, const int vehicleCapacity) {
    char buffer[100];
    *vehicles = (struct Vehicle*)calloc(vehicleCapacity, sizeof(struct Vehicle));
    for (int i = 0; i < vehicleLength; ++i) {
        fgets(buffer, sizeof buffer, file);

        const int id = (int)strtol(strtok(buffer, " "), nullptr, 10);
        const int creationTimestamp = (int)strtol(strtok(nullptr, " "), nullptr, 10);

        (*vehicles)[i] = (struct Vehicle){
            .id = id,
            .creationTimestamp = creationTimestamp,
            .isPrivileged = false,
        };
    }
}

void getLanesFromFile(struct Lane** lanes, FILE* file, const int laneAmount, const enum Direction roadDirection) {
    char buffer[100];
    *lanes = (struct Lane*)malloc(sizeof(struct Lane) * laneAmount);
    for (int i = 0; i < laneAmount; ++i) {
        fgets(buffer, sizeof buffer, file);

        const int vehiclesLength = (int) strtol(strtok(buffer, " "), nullptr, 10);
        const int vehiclesCapacity = (int) strtol(strtok(nullptr, " "), nullptr, 10);
        enum RelativeDirection relativeDirection = forward;
        if (i < laneAmount / 3)
            relativeDirection = (roadDirection == south || roadDirection == west) ? left : right;
        else if (i >= laneAmount - laneAmount/3)
            relativeDirection = (roadDirection == south || roadDirection == west) ? right : left;

        struct Vehicle* vehicles = nullptr;
        getVehiclesFromFile(&vehicles, file, vehiclesLength, vehiclesCapacity);

        (*lanes)[i] = (struct Lane){
            .id = i,
            .direction = relativeDirection,
            .vehiclesLength = vehiclesLength,
            .vehiclesCapacity = vehiclesCapacity,
            .vehiclesOnLane = vehicles,
        };
    }
}

struct Road getRoadFromFile(FILE* file, const enum Direction direction) {
    char buffer[50];
    fgets(buffer, sizeof buffer, file);

    const int laneAmount = (int)strtol(strtok(buffer, " "), nullptr, 10);
    const double probability = strtod(strtok(nullptr, " "), nullptr);
    const int carPassedAmount = (int)strtol(strtok(nullptr, " "), nullptr, 10);

    struct Lane* lanes = nullptr;
    getLanesFromFile(&lanes, file, laneAmount, direction);

    return (struct Road){
        .direction = direction,
        .numberOfLanes = laneAmount,
        .carSpawnProbability = probability,
        .roadCarCounter = carPassedAmount,
        .lanes = lanes,
    };
}

void getCrossroadStatistics(FILE* file, struct CrossroadStatistics* statistics) {
    char buffer[30];
    fgets(buffer, sizeof buffer, file);

    statistics->carCounter = (int)strtol(strtok(buffer, " "), nullptr, 10);
    statistics->averageWaitingTime = strtof(strtok(nullptr, " "), nullptr);
}

void getCrossroadData(FILE* file, int* trafficLightCooldown, int* timestamp, bool* isGreenLight, int* currentCarId) {
    char buffer[30];
    fgets(buffer, sizeof buffer, file);

    *trafficLightCooldown = (int)strtol(strtok(buffer, " "), nullptr, 10);
    *timestamp = (int)strtol(strtok(nullptr, " "), nullptr, 10);
    *isGreenLight = (bool)strtol(strtok(nullptr, " "), nullptr, 10);
    *currentCarId = (int)strtol(strtok(nullptr, " "), nullptr, 10);
}

