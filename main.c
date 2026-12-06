#include <stdlib.h>
#include <stdio.h>

#include "crossroadTypes.h"
#include "displayManager.h"
#include "simulationLogic.h"

#include "ncurses.h"

int main(void) {
    setupMenu();
    srand(getSeedFromUser());

    FILE* f = getFileFromUser();

    struct DataFromUser userData;
    if (f == nullptr)
        userData = getInfoFromUser();

    struct CrossroadManager manager = initializeCrossroadManager(f, f == nullptr ? &userData : nullptr);
    manager.passedVehicles = calloc(manager.numberOfPassedVehicles, sizeof (struct  PassedVehicle));
    manager.numberOfPassedVehicles = 0;

    bool automatic = false;
    displaySimulation(&manager);

    curs_set(0);
    while (true){
        const char ch = getch();
        runTickOfSimulation(&manager);

        displaySimulation(&manager);

        if (ch == 'a' && !automatic) {
            timeout(500);
            automatic = true;
        } else if (ch == 'a' && automatic) {
            timeout(-1);
            automatic = false;
        } else if (ch == 'q')
            break;
    }
    curs_set(1);
    timeout(-1);
    updateAverageWaitingTimeAccordingToCarsOnCrossroad(&manager);

    displaySavingMenu(&manager);
    displaySummary(&manager);

    getch();
    endwin();
    return 0;
}
