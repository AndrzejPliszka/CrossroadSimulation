#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "crossroadTypes.h"
#include "formatting.h"
#include "displayManager.h"
#include "simulationLogic.h"

int main(void) {
    char input[100] = {};
    printf("Welcome to crossroad simulation!\n");

    printf("Enter seed of the generator: ");
    //TODO: Add Validation!
    fgets(input, sizeof input, stdin);
    const long seed = strtol(input, nullptr, 10);
    srand(seed);

    double carSpawnRates[maxDirections] = {};
    for (int i = 0; i < maxDirections; ++i) {
        printf("Enter probability for %s road: ", getStringFromDirection(i));
        fgets(input, sizeof input, stdin);

        //TODO: Add Validation and move to function!
        carSpawnRates[i] = strtof(input, nullptr);
    }

    printf("Enter - start simulation\n");
    printf("F - start simulation with file data\n");
    const int optionCharacter = getCharacter();

    if (optionCharacter == 'f') {
        printf("Enter path to file [can only be at max 99 characters long]: \n");
        fgets(input, sizeof input, stdin);
        input[strcspn(input, "\n")] = '\0';
    }

    struct CrossroadManager manager =
        initializeCrossroadManager(optionCharacter == 'f' ? input : nullptr, carSpawnRates);

    displaySimulation(&manager);
    while (getchar() == '\n'){
        runTickOfSimulation(&manager);
        displaySimulation(&manager);
    }

    displaySummary(&manager);

    return 0;
}
