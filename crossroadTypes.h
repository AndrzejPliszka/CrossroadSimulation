#ifndef CROSSROADSIMULATION_CROSSROADTYPES_H
#define CROSSROADSIMULATION_CROSSROADTYPES_H

enum Direction {
    north,
    east,
    south,
    west,
    maxDirections,
};

enum RelativeDirection {
    right,
    forward,
    left,
};

struct Vehicle {
    int id;
    int creationTimestamp;
    bool isPrivileged;
};

struct Lane {
    int id;
    int vehiclesLength;
    int vehiclesCapacity;
    enum RelativeDirection direction;
    struct Vehicle* vehiclesOnLane;
};

struct Road {
    enum Direction direction;
    int numberOfLanes;

    double carSpawnProbability;
    int roadCarCounter;
    struct Lane* lanes;
};

struct CrossroadStatistics {
    int carCounter;
    double averageWaitingTime;
};

struct CrossroadManager {
    struct Road roads[4];
    struct CrossroadStatistics statistics;

    struct PassedVehicle* passedVehicles;
    int numberOfPassedVehicles;

    int horizontalPrivilegedVehiclesCounter;
    int verticalPrivilegedVehiclesCounter;

    int currentTimestamp;
    bool isVerticalLightGreen;
    int currentCarId;

    const int trafficLightChangeCooldown;
};

struct PassedVehicle {
    enum Direction direction;
    int laneId;
    enum RelativeDirection relativeDirection;
    struct Vehicle vehicle;
};

#endif //CROSSROADSIMULATION_CROSSROADTYPES_H