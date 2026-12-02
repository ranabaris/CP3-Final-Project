
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

void initializeTypes(Type Types[]) {

    FILE *file = fopen("types.txt", "r");

    if (file == NULL) {
        printf("Error opening types.txt\n");
        exit(1);
    }

    for (int i = 0; i < 18; i++) {

        if (fscanf(file, "%29s", Types[i].name) != 1) {
            printf("Error reading type name\n");
            fclose(file);
            exit(1);
        }

        for (int j = 0; j < 18; j++) {

            if (fscanf(file, "%29s %f",
                       Types[i].effects[j].defName,
                       &Types[i].effects[j].multiplier) != 2) {
                printf("Error reading type effect\n");
                fclose(file);
                exit(1);
            }

            strcpy(Types[i].effects[j].atkName,
                   Types[i].name);
        }

        strcpy(Types[i].effects[18].atkName,
               Types[i].name);

        strcpy(Types[i].effects[18].defName, "None");

        Types[i].effects[18].multiplier = 1.0;
    }

    fclose(file);
}

void initializeMoves(Move **Moves, int *moveCount, Type Types[]) {

    FILE *file = fopen("moves.txt", "r");

    if (file == NULL) {
        printf("Error opening moves.txt\n");
        exit(1);
    }

    char line[256];
    *moveCount = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        (*moveCount)++;
    }

    if (*moveCount == 0) {
        printf("Empty moves file\n");
        fclose(file);
        exit(1);
    }

    *Moves = malloc(*moveCount * sizeof(Move));

    if (*Moves == NULL) {
        printf("Memory allocation failed\n");
        fclose(file);
        exit(1);
    }

    rewind(file);

    for (int i = 0; i < *moveCount; i++) {

        char typeName[30];
        char category[30];
        float power;

        if (fscanf(file, "%29s %29s %29s %f",
                   (*Moves)[i].name,
                   typeName,
                   category,
                   &power) != 4) {

            printf("Error reading move\n");
            free(*Moves);
            fclose(file);
            exit(1);
        }

        (*Moves)[i].power = (int)power;

        int found = 0;

        for (int j = 0; j < 18; j++) {
            if (strcmp(typeName, Types[j].name) == 0) {
                (*Moves)[i].type = Types[j];
                found = 1;
                break;
            }
        }

        if (found == 0) {
            printf("Unknown move type\n");
            free(*Moves);
            fclose(file);
            exit(1);
        }

        if (strcmp(category, "Physical") == 0) {
            (*Moves)[i].category = PHYSICAL;
            (*Moves)[i].range = 2;
        }
        else if (strcmp(category, "Special") == 0) {
            (*Moves)[i].category = SPECIAL;
            (*Moves)[i].range = 4;
        }
        else {
            printf("Unknown move category\n");
            free(*Moves);
            fclose(file);
            exit(1);
        }
    }

    fclose(file);
}
