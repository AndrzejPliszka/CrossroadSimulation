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
    double carSpawnProbability;
    struct Lane* lanes;
    int roadCarCounter;
};

struct CrossroadStatistics {
    int carCounter;
    double averageWaitingTime;
};

struct CrossroadManager {
    int currentTimestamp;
    bool isHorizontalLightGreen;
    int currentCarId;
    struct Road roads[4];
    struct CrossroadStatistics statistics;

    const int trafficLightChangeCooldown;
    const int numberOfLanes;
};


#endif //CROSSROADSIMULATION_CROSSROADTYPES_H