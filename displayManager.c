#include "stdio.h"

#include "displayManager.h"
#include "crossroadTypes.h"
#include "formatting.h"

void printRoadInfo(const enum Direction direction, const struct CrossroadManager* m) {
    switch (direction) {
        case north:
            printf("North Road. Current light: ");
            m->isHorizontalLightGreen ? printf("Green") : printf("Red");
            break;
        case south:
            printf("South Road. Current light: ");
            m->isHorizontalLightGreen ? printf("Green") : printf("Red");
            break;
        case west:
            printf("West Road. Current light: ");
            !m->isHorizontalLightGreen ? printf("Green") : printf("Red");
            break;
        case east:
            printf("East Road. Current light: ");
            !m->isHorizontalLightGreen ? printf("Green") : printf("Red");
            break;
        default:
            printf("WRONG direction argument calling printRoadInfo()");
    }
    printf("\n");
}

void displaySimulation(const struct CrossroadManager* m) {
    printf("********************************\n");
    printf("Current timestamp: %d\n", m->currentTimestamp);
    printf("Car Counter: %d\n", m->statistics.carCounter);
    printf("Avg Waiting Time: %f\n", m->statistics.averageWaitingTime);


    printf("Crossroad state:\n");
    for (int i = 0; i < maxDirections; ++i) {
        printRoadInfo(i, m);
        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            printf("\t%d%s lane: %d cars [",
                j + 1,
                getNumberEndString(j+1),
                m->roads[i].lanes[j].vehiclesLength);

            for (int k = 0; k < m->roads[i].lanes[j].vehiclesLength; ++k) {
                printf(k == 0 ? "%d" : ", %d", m->roads[i].lanes[j].vehiclesOnLane[k].id);
            }
            printf("]\n");
        }
    }

    printf("************************************\n");
    printf("Press Enter to continue, press any other key to end.\n");


    //Planned future map look
/*
constexpr int asciiNumberStart = 48;
printf("*******************************\n"
"* | | || |   * timestamp:%d%c   *\n"
"* %c | || | %c-*                *\n"
"*   | || |   *                *\n"
"*---/ || \\---*                *\n"
"*            *                *\n"
"*===  <>  ===*                *\n"
"*            *                *\n"
"*---\\ || /---*                *\n"
"*   | || |   *                *\n"
"* -%c| || | %c *                *\n"
"*   | || | | *                *\n"
"*******************************\n",
m->currentTimestamp / 10 == 0 ? m->currentTimestamp % 10 : m->currentTimestamp / 10,
m->currentTimestamp / 10 != 0 ? + m->currentTimestamp % 10 : ' ',
m->isHorizontalLightGreen ? '+' : '0',
m->isHorizontalLightGreen ? '0' : '+',
m->isHorizontalLightGreen ? '0' : '+',
m->isHorizontalLightGreen ? '+' : '0');*/
}

void displaySummary(const struct CrossroadManager *m) {
    printf("Total amount of cars driven through crossroad: %d\n", m->statistics.carCounter);
    printf("Average waiting time: %f\n", m->statistics.averageWaitingTime);

    for (int i = 0; i < maxDirections; ++i) {
        printf("Road: %s (%d cars passed)\n", getStringFromDirection(i), m->roads[i].roadCarCounter);

        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            printf("%d%s road had %d car(s). Longest queue was %d.\n",
                j+1,
                getNumberEndString(j+1),
                m->roads[i].lanes[j].vehiclesLength,
                m->roads[i].lanes[j].vehiclesCapacity);
        }
    }
}

//Made because C apparently DO NOT have a single function to clear entire buffer >:(
int getCharacter() {
    const int character = getchar();
    if (character != '\n') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    return character;
}