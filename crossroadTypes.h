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
};

struct Lane {
    int id;
    int vehiclesLength;
    int vehiclesCapacity;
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

    int currentTimestamp;
    bool isHorizontalLightGreen;
    int currentCarId;

    const int trafficLightChangeCooldown;
};


#endif //CROSSROADSIMULATION_CROSSROADTYPES_H