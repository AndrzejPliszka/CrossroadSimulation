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

    bool automatic = false;
    displaySimulation(&manager);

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
    updateAverageWaitingTimeAccordingToCarsOnCrossroad(&manager);

    displaySavingMenu(&manager);
    displaySummary(&manager);

    getch();
    endwin();
    /*
    char input[100] = {};
    printf("Welcome to crossroad simulation!\n");

    printf("Enter seed of the generator: ");
    //TODO: Add Validation!
    fgets(input, sizeof input, stdin);
    const long seed = strtol(input, nullptr, 10);
    srand(seed);

    printf("Enter - start simulation\n");
    printf("F - start simulation with file data\n");
    const int optionCharacter = getCharacter();

    if (optionCharacter == 'f') {
        printf("Enter path to file [can only be at max 99 characters long]: \n");
        fgets(input, sizeof input, stdin);
        input[strcspn(input, "\n")] = '\0';
    }

    struct CrossroadManager manager =
        initializeCrossroadManager(optionCharacter == 'f' ? input : nullptr);

    displaySimulation(&manager);
    while (getchar() == '\n'){
        runTickOfSimulation(&manager);
        displaySimulation(&manager);
    }

    updateAverageWaitingTimeAccordingToCarsOnCrossroad(&manager);

    FILE* file = fopen("../file.txt", "w");
    saveDataToFile(file, &manager);
    fclose(file);
    displaySummary(&manager);
    */
    return 0;
}
