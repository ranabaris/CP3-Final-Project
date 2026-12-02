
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
