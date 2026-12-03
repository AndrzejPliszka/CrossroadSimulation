#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "crossroadTypes.h"
#include "displayManager.h"
#include "fileManagement.h"
#include "simulationLogic.h"

#include "ncurses.h"

int main(void) {
    setupMenu();
    srand(getSeedFromUser());

    char filePath[100];
    bool didFileExtractionSucceed = getFilePathFromUser(filePath,
        "Enter file name of saved scenario (if you don't have one, leave blank)\n");

    struct CrossroadManager manager =
        initializeCrossroadManager(didFileExtractionSucceed ? filePath : nullptr);

    displaySimulation(&manager);
    while (getch() != '\n'){
        runTickOfSimulation(&manager);
        displaySimulation(&manager);
    }
    updateAverageWaitingTimeAccordingToCarsOnCrossroad(&manager);


    clear();
    didFileExtractionSucceed = getFilePathFromUser(filePath,
        "Enter file name of saved scenario (if you don't want to save it, leave blank)");

    if (didFileExtractionSucceed) {
        FILE* file = fopen(filePath, "w");
        saveDataToFile(file, &manager);
        fclose(file);
    }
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
