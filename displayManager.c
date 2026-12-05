#include "stdio.h"
#include "errno.h"
#include "stdlib.h"
#include "time.h"
#include "string.h"

#include "displayManager.h"

#include "crossroadTypes.h"
#include "formatting.h"
#include "fileManagement.h"

#include "curses.h"

constexpr int borderSize = 1;
constexpr int laneSize = 5;
constexpr int verticalLaneLength = 3;
constexpr int laneOffset = borderSize + laneSize;

enum displayColors : short {
    defaultText,
    greenText,
    redText,
};

void setupMenu() {
    initscr();
    getch(); //DEBUG THING INCLUDED ONLY FOR CLION
    refresh();
    echo();

    start_color();

    init_pair(defaultText, COLOR_WHITE, COLOR_BLACK);
    init_pair(greenText, COLOR_GREEN, COLOR_BLACK);
    init_pair(redText, COLOR_RED, COLOR_BLACK);

    attron(COLOR_PAIR(defaultText));


    printw("Welcome to crossroad simulation!\n");
}

unsigned int getSeedFromUser() {
    char buffer[10] = {};
    int seed;

    bool error = false;
    do {
        error = false;
        printw("Input your seed (leave empty if you want random seed): ");
        refresh();

        if (getnstr(buffer, sizeof(buffer) - 1) == ERR) {
            error = true;
            continue;
        }
        refresh();
        if (buffer[0] == '\n' || buffer[0] == '\0') {
            seed = (int)time(nullptr);
            break;
        }

        if (!getInt(buffer, &seed)) {
            error = true;
            continue;
        }

        refresh();
    } while (error);

    errno = 0;
    return seed;
}

bool getStringFromUser(char* string, const char* messageToUser) {
    char buffer[100] = {};
    echo();

    while (true) {
        printw("%s", messageToUser);
        refresh();

        if (getnstr(buffer, sizeof(buffer) - 1) != ERR) {
            if (buffer[0] == '\n' || buffer[0] == '\0') {
                return false;
            }

            int count = 0;
            for (int i = 0; buffer[i] != '\0'; i++) {
                string[i] = buffer[i];
                count++;
            }
            string[count] = '\0';
            return true;
        }

        printw("There was error with your input, try again!\n");
        refresh();
    }
}

void displaySavingMenu(const struct CrossroadManager* m) {
    clear();
    char filePath[100];
    const bool didFileExtractionSucceed = getStringFromUser(filePath,
        "Enter file name of saved scenario (if you don't want to save it, leave blank)");
    if (didFileExtractionSucceed) {
        FILE* file = fopen(filePath, "w");
        saveDataToFile(file, m);
        fclose(file);
    }
}

FILE* getFileFromUser() {
    char buffer[100] = {};
    const bool didSucceed = getStringFromUser(buffer,
        "Enter file name of saved scenario (if you don't have one, leave blank): ");
    if (didSucceed) {
        return fopen(buffer, "r");
    }
    if (!(buffer[0] == '\n' || buffer[0] == '\0'))
        printw("This file doesn't exist.\n");

    return nullptr;
}

struct DataFromUser getInfoFromUser() {
    char buffer[50] = {};
    char buffer2[50] = {};

    printw("Please specify following information about simulation: \n");
    struct RoadUserData roadData[4];
    int trafficLightCooldown = 0;

    while (true) {
        getStringFromUser(buffer, "Traffic light cooldown: ");
        getInt(buffer, &trafficLightCooldown);

        if (trafficLightCooldown > 0)
            break;
        printw("Cooldown needs to be a positive integer!\n");
    }

    for (int i = 0; i < maxDirections; ++i) {
        char messageBuffer[128];

        snprintf(messageBuffer, 128, "Amount of lanes on %s road (max 6): ", getStringFromDirection(i));
        getStringFromUser(buffer, messageBuffer);
        int numberOfLanes;

        snprintf(messageBuffer, 128, "Probability (from 0 to 1) of cars appearing on %s road: ", getStringFromDirection(i));
        getStringFromUser(buffer2, messageBuffer);
        double carProbability;

        if (!getInt(buffer, &numberOfLanes) || !getDouble(buffer2, &carProbability) ) {
            printw("There was problem with your input! Please try again!\n");
            --i;
            continue;
        }

        if (numberOfLanes <= 0 || numberOfLanes > 6){
            printw("Please enter valid number of lanes!\n");
            --i;
            continue;
        }

        if (carProbability < 0 || carProbability > 1){
            printw("Please enter valid probability!\n");
            --i;
            continue;
        }

        roadData[i] = (struct RoadUserData){
            .numberOfLanes = numberOfLanes,
            .carSpawnProbability = carProbability,
        };
    }
    return (struct DataFromUser){
        .trafficLightChange = trafficLightCooldown,
        .roadData = {roadData[0], roadData[1], roadData[2], roadData[3]},
    };
}

void printRoadInfo(const enum Direction direction, const struct CrossroadManager* m) {
    switch (direction) {
        case north:
            printf("North Road. Current light: ");
            m->isVerticalLightGreen ? printf("Green") : printf("Red");
            break;
        case south:
            printf("South Road. Current light: ");
            m->isVerticalLightGreen ? printf("Green") : printf("Red");
            break;
        case west:
            printf("West Road. Current light: ");
            !m->isVerticalLightGreen ? printf("Green") : printf("Red");
            break;
        case east:
            printf("East Road. Current light: ");
            !m->isVerticalLightGreen ? printf("Green") : printf("Red");
            break;
        default:
            printf("WRONG direction argument calling printRoadInfo()");
    }
    printf("\n");
}

void displayCrossroad(const struct CrossroadManager* m, const struct DataAboutDisplay* d) {
    clear();
    noecho();

    const int horizontalLaneAmount = m->roads[west].numberOfLanes + m->roads[east].numberOfLanes;
    const int verticalLaneAmount = m->roads[north].numberOfLanes + m->roads[south].numberOfLanes;

    mvhline(0, 0, '*', d->crossroadWidth);
    mvhline(d->crossroadHeight - borderSize, 0, '*', d->crossroadWidth);
    mvvline(0, 0, '*', d->crossroadHeight);
    mvvline(0, d->crossroadWidth - borderSize, '*', d->crossroadHeight);

    for (int i = 0; i <= verticalLaneAmount; ++i) {
        char charToDisplay = '|';
        if (i == m->roads[north].numberOfLanes) {
            charToDisplay = 'N';
        }
        mvvline(borderSize, laneOffset + i * (verticalLaneLength + 1), charToDisplay, laneSize);
        mvvline(d->crossroadHeight - laneOffset, laneOffset + i * (verticalLaneLength + 1), charToDisplay, laneSize);
    }

    for (int i = 0; i <= horizontalLaneAmount; ++i) {
        char charToDisplay = '-';
        if (i == m->roads[east].numberOfLanes) {
            charToDisplay = '=';
        }
        mvhline(laneOffset + i * 2, borderSize, charToDisplay, laneSize);
        mvhline(laneOffset + i * 2, d->crossroadWidth - (laneOffset), charToDisplay, laneSize);
    }

    refresh();
}

void displaySimulationInfo(const struct CrossroadManager* m, const struct DataAboutDisplay* d) {
    mvhline(0, d->crossroadWidth, '*', COLS - d->crossroadWidth);
    mvhline(d->crossroadHeight - borderSize, d->crossroadWidth, '*', COLS - d->crossroadWidth);
    mvvline(0, COLS - 1, '*', d->crossroadHeight);

    mvprintw(borderSize, d->crossroadWidth + borderSize, "Current timestamp: %d\n", m->currentTimestamp);
    mvprintw(borderSize + 1, d->crossroadWidth + borderSize, "Car Counter: %d\n", m->statistics.carCounter);
    mvprintw(borderSize + 2, d->crossroadWidth + borderSize, "Avg Waiting Time: %f\n", m->statistics.averageWaitingTime);

    refresh();
}

void displayTrafficLights(const struct CrossroadManager* m, const struct DataAboutDisplay* d) {
    mvaddch(borderSize, borderSize + 1, '|');
    mvaddch(d->crossroadHeight - borderSize - 1, d->crossroadWidth - borderSize - 2, '|');

    attron(m->isVerticalLightGreen ? COLOR_PAIR(greenText) : COLOR_PAIR(redText));
    mvaddch(borderSize + 1, borderSize + 1, '#');
    mvaddch(d->crossroadHeight - borderSize - 2, d->crossroadWidth - borderSize - 2, '#');
    attroff(m->isVerticalLightGreen ? COLOR_PAIR(greenText) : COLOR_PAIR(redText));

    attron(COLOR_PAIR(defaultText));
    mvaddch(borderSize + 1, d->crossroadWidth - borderSize - 1, '-');
    mvaddch(d->crossroadHeight - borderSize - 2, borderSize, '-');
    attroff(COLOR_PAIR(defaultText));

    attron(m->isVerticalLightGreen ? COLOR_PAIR(redText) : COLOR_PAIR(greenText));
    mvaddch(borderSize + 1, d->crossroadWidth - borderSize - 2, '#');
    mvaddch(d->crossroadHeight - borderSize - 2, borderSize + 1, '#');
    attroff(m->isVerticalLightGreen ? COLOR_PAIR(redText) : COLOR_PAIR(greenText));
}
void displayLineOfCars(const int x, const int y, const enum Direction dir, const int len, const struct Vehicle* cars) {
    switch (dir) {
        case north:
            for (int i = len-1; i >= 0; --i) {
                if (cars[i].isPrivileged) attron(COLOR_PAIR(redText));
                mvaddch(y - i, x, '0' + cars[i].id % 10);
                if (cars[i].isPrivileged) attroff(COLOR_PAIR(redText));
            }
            break;
        case south:
            for (int i = 0; i < len; ++i) {
                if (cars[i].isPrivileged) attron(COLOR_PAIR(redText));
                mvaddch(y + i, x, '0' + cars[i].id % 10);
                if (cars[i].isPrivileged) attroff(COLOR_PAIR(redText));
            }
            break;
        case west:
            for (int i = len-1; i >= 0; --i) {
                if (cars[i].isPrivileged) attron(COLOR_PAIR(redText));
                mvaddch(y, x - i, '0' + cars[i].id % 10);
                if (cars[i].isPrivileged) attroff(COLOR_PAIR(redText));
            }
            break;
        case east:
            for (int i = 0; i < len; ++i) {
                if (cars[i].isPrivileged) attron(COLOR_PAIR(redText));
                mvaddch(y, x + i, '0' + cars[i].id % 10);
                if (cars[i].isPrivileged) attroff(COLOR_PAIR(redText));
            }
            break;
        default:
    }
}

void displayCarLine(const int laneId, int len, const enum Direction dir, const struct DataAboutDisplay* d, const struct Vehicle* cars) {
    if (len > laneSize)
        len = laneSize;

    int totalLaneOffset;
    int offset;
    switch (dir) {
        case south:
            totalLaneOffset = (d->northLaneAmount + laneId) * (1 + verticalLaneLength) + 1;
            offset = laneOffset + totalLaneOffset + verticalLaneLength / 2;
            displayLineOfCars(offset, d->crossroadHeight - laneOffset, dir, len, cars);
            //mvvline(d->crossroadHeight - laneOffset, offset, '#', len);
            break;
        case north:
            totalLaneOffset = laneId * (1 + verticalLaneLength) + 1;
            offset = laneOffset + totalLaneOffset + verticalLaneLength / 2;
            displayLineOfCars(offset, laneOffset - 1, dir, len, cars);
            //mvvline(laneOffset - len, offset, '#', len);
            break;
        case east:
            offset = laneOffset + laneId * 2 + 1;
            displayLineOfCars(d->crossroadWidth - laneOffset, offset, dir, len, cars);
            //mvhline(offset, d->crossroadWidth - laneOffset, '#', len);
            break;
        case west:
            offset = laneOffset + (d->eastLaneAmount + laneId) * 2 + 1;
            displayLineOfCars(laneOffset - 1, offset, dir, len, cars);
            //mvhline(offset, laneOffset - len, '#', len);
            break;
        default:
            break;
    }
}

void displayCars(const struct CrossroadManager* m, const struct DataAboutDisplay *d) {
    for (int i = 0; i < maxDirections; ++i) {
        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            displayCarLine(j, m->roads[i].lanes[j].vehiclesLength, i, d, m->roads[i].lanes[j].vehiclesOnLane);
        }
    }
    refresh();
}

void displayCarsAtTheEndOfRoad(const enum Direction dir, const int laneId, const int len, const struct Vehicle* cars, const struct DataAboutDisplay* d) {
    int totalLaneOffset = 0;
    int offset = 0;
    switch (dir) {
        case south:
            totalLaneOffset = (d->northLaneAmount + laneId) * (1 + verticalLaneLength) + 1;
            offset = laneOffset + totalLaneOffset + verticalLaneLength / 2;
            displayLineOfCars(offset, borderSize, dir, len, cars);
            break;
        case north:
            totalLaneOffset = laneId * (1 + verticalLaneLength) + 1;
            offset = laneOffset + totalLaneOffset + verticalLaneLength / 2;
            displayLineOfCars(offset, d->crossroadHeight - borderSize-len, dir, len, cars);
            break;
        case east:
            offset = laneOffset + laneId * 2 + 1;
            displayLineOfCars(borderSize, offset, dir, len, cars);
            break;
        case west:
            offset = laneOffset + (d->eastLaneAmount + laneId) * 2 + 1;
            displayLineOfCars(d->crossroadWidth - borderSize-len, offset, dir, len, cars);
            break;
        default:
            break;
    }
}

void displayPassedCars(const struct PassedVehicle v[], const int vehiclesLength, const struct DataAboutDisplay* d) {
    struct Vehicle vehiclesDrivingLeft[vehiclesLength];
    int vehiclesDrivingLeftLen = 0;
    struct Vehicle vehiclesDrivingRight[vehiclesLength];
    int vehiclesDrivingRightLen = 0;
    enum Direction leftDirection;
    for (int i = 0; i < vehiclesLength; ++i) {
        if (i == 0)
            leftDirection = getDirectionGivenRelative(v[i].direction, left);


        if (v[i].relativeDirection == forward)
            displayCarsAtTheEndOfRoad(v[i].direction, v[i].laneId, 1, &v[i].vehicle, d);
        else {
            const enum Direction direction = getDirectionGivenRelative(v[i].direction, v[i].relativeDirection);
            if (direction == leftDirection) {
                vehiclesDrivingLeft[vehiclesDrivingLeftLen] = v[i].vehicle;
                ++vehiclesDrivingLeftLen;
            }
            else {
                vehiclesDrivingRight[vehiclesDrivingRightLen] = v[i].vehicle;
                ++vehiclesDrivingRightLen;
            }
        }
    }
    const enum Direction rightDirection = getDirectionGivenRelative(leftDirection, forward);
    displayCarsAtTheEndOfRoad(rightDirection, 0, vehiclesDrivingLeftLen, vehiclesDrivingLeft, d);
    displayCarsAtTheEndOfRoad(leftDirection, 0, vehiclesDrivingRightLen, vehiclesDrivingRight, d);
}

void displaySimulation(const struct CrossroadManager* m) {
    const int horizontalLaneAmount = m->roads[west].numberOfLanes + m->roads[east].numberOfLanes;
    const int verticalLaneAmount = m->roads[north].numberOfLanes + m->roads[south].numberOfLanes;

    const struct DataAboutDisplay data = {
        .eastLaneAmount = m->roads[east].numberOfLanes,
        .westLaneAmount = m->roads[west].numberOfLanes,
        .northLaneAmount = m->roads[north].numberOfLanes,
        .southLaneAmount = m->roads[south].numberOfLanes,

        .crossroadHeight = horizontalLaneAmount * 2 + 1 + laneSize * 2 + borderSize * 2,
        .crossroadWidth = verticalLaneAmount * (verticalLaneLength + 1) + 1 + laneSize * 2 + borderSize
    };

    displayCrossroad(m, &data);
    displaySimulationInfo(m, &data);
    displayTrafficLights(m, &data);
    displayCars(m, &data);
    displayPassedCars(m->passedVehicles, m->numberOfPassedVehicles, &data);

    //printw("Current timestamp: %d\n", m->currentTimestamp);
    //printw("Car Counter: %d\n", m->statistics.carCounter);
    //printw("Avg Waiting Time: %f\n", m->statistics.averageWaitingTime);

    /*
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
    clear();

    printw("Total amount of cars driven through crossroad: %d\n", m->statistics.carCounter);
    printw("Average waiting time: %f\n", m->statistics.averageWaitingTime);

    for (int i = 0; i < maxDirections; ++i) {
        printw("Road: %s (%d cars passed)\n", getStringFromDirection(i), m->roads[i].roadCarCounter);

        for (int j = 0; j < m->roads[i].numberOfLanes; ++j) {
            printw("%d%s lane had %d car(s). Longest queue was %d.\n",
                j+1,
                getNumberEndString(j+1),
                m->roads[i].lanes[j].vehiclesLength,
                m->roads[i].lanes[j].vehiclesCapacity);
        }
    }

    refresh();
}

void displayFileError() {
    clear();
    printw("There was error in your file!\n"
           "Please next time start program without a file, or give file with correct format!\n"
           "Closing...");


    getch();
    endwin();
    exit(EXIT_FAILURE);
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