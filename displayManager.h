#ifndef CROSSROADSIMULATION_DISPLAYMANAGER_H
#define CROSSROADSIMULATION_DISPLAYMANAGER_H

void printRoadInfo(enum Direction direction, const struct CrossroadManager* m);
void displaySimulation(const struct CrossroadManager* m);
void displaySummary(const struct CrossroadManager *m);
int getCharacter();

#endif //CROSSROADSIMULATION_DISPLAYMANAGER_H
