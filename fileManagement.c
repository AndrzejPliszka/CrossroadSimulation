#include "string.h"
#include "stdio.h"
#include "stdlib.h"
#include "errno.h"

#include "fileManagement.h"

#include <limits.h>

#include "displayManager.h"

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

bool getInt(char* buffer, int* number) {
    errno = 0;
    const char* readBuffer = strtok(buffer, " ");
    if (readBuffer == nullptr)
        return false;

    char* numberEnd;
    const long readNumber = strtol(readBuffer, &numberEnd, 10);
    if (numberEnd == buffer || (*numberEnd != '\0' && *numberEnd != '\n') || errno == ERANGE || readNumber > INT_MAX || readNumber < INT_MIN) {
        errno = 0;
        return false;
    }
    errno = 0;
    *number = (int)readNumber;
    return true;
}

bool getDouble(char* buffer, double* number) {
    errno = 0;
    const char* readBuffer = strtok(buffer, " ");
    if (readBuffer == nullptr)
        return false;

    char* numberEnd;
    const double readNumber = strtod(readBuffer, &numberEnd);
    if (numberEnd == buffer || (*numberEnd != '\0' && *numberEnd != '\n') || errno == ERANGE) {
        errno = 0;
        return false;
    }
    errno = 0;
    *number = readNumber;
    return true;
}

bool getVehiclesFromFile(struct Vehicle** vehicles, FILE* file, const int vehicleLength, const int vehicleCapacity) {
    char buffer[100];
    *vehicles = (struct Vehicle*)calloc(vehicleCapacity, sizeof(struct Vehicle));
    for (int i = 0; i < vehicleLength; ++i) {
        fgets(buffer, sizeof buffer, file);

        int id;
        if (!getInt(buffer, &id)) return false;
        int creationTimestamp;
        if (!getInt(nullptr, &creationTimestamp)) return false;

        (*vehicles)[i] = (struct Vehicle){
            .id = id,
            .creationTimestamp = creationTimestamp,
            .isPrivileged = false,
        };
    }
    return true;
}

bool getLanesFromFile(struct Lane** lanes, FILE* file, const int laneAmount, const enum Direction roadDirection) {
    char buffer[100];
    *lanes = (struct Lane*)malloc(sizeof(struct Lane) * laneAmount);
    for (int i = 0; i < laneAmount; ++i) {
        fgets(buffer, sizeof buffer, file);

        int vehiclesLength;
        if(!getInt(buffer, &vehiclesLength)) return false;

        int vehiclesCapacity;
        if(!getInt(nullptr, &vehiclesCapacity)) return false;


        enum RelativeDirection relativeDirection = forward;
        if (i < laneAmount / 3)
            relativeDirection = (roadDirection == south || roadDirection == west) ? left : right;
        else if (i >= laneAmount - laneAmount/3)
            relativeDirection = (roadDirection == south || roadDirection == west) ? right : left;

        struct Vehicle* vehicles = nullptr;
        if (!getVehiclesFromFile(&vehicles, file, vehiclesLength, vehiclesCapacity)) return false;

        (*lanes)[i] = (struct Lane){
            .id = i,
            .direction = relativeDirection,
            .vehiclesLength = vehiclesLength,
            .vehiclesCapacity = vehiclesCapacity,
            .vehiclesOnLane = vehicles,
        };
    }
    return true;
}

struct Road getRoadFromFile(FILE* file, const enum Direction direction) {
    char buffer[50];
    fgets(buffer, sizeof buffer, file);

    int laneAmount;
    double probability;
    int carPassedAmount;

    if (!getInt(buffer, &laneAmount)) displayFileError();
    if (!getDouble(nullptr, &probability)) displayFileError();
    if (!getInt(nullptr, &carPassedAmount)) displayFileError();

    struct Lane* lanes = nullptr;
    if (!getLanesFromFile(&lanes, file, laneAmount, direction))
        displayFileError();

    return (struct Road){
        .direction = direction,
        .numberOfLanes = laneAmount,
        .carSpawnProbability = probability,
        .roadCarCounter = carPassedAmount,
        .lanes = lanes,
    };
}

bool getCrossroadStatistics(FILE* file, struct CrossroadStatistics* statistics) {
    char buffer[30];
    fgets(buffer, sizeof buffer, file);

    if (!getInt(buffer, &statistics->carCounter)) return false;
    if (!getDouble(nullptr, &statistics->averageWaitingTime)) return false;

    return true;
}

bool getCrossroadData(FILE* file, int* trafficLightCooldown, int* timestamp, bool* isGreenLight, int* currentCarId) {
    char buffer[30];
    fgets(buffer, sizeof buffer, file);

    int greenLightInt;

    if (!getInt(buffer, trafficLightCooldown)) return false;
    if (!getInt(nullptr, timestamp)) return false;
    if (!getInt(nullptr, &greenLightInt)) return false;
    if (!getInt(nullptr, currentCarId)) return false;

    *isGreenLight = (bool)greenLightInt;
    return true;
}

