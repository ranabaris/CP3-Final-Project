#include <stdio.h>
#include "pokemon.h"

int main(void) {

    Type Types[18];

    initializeTypes(Types);

    for (int j = 0; j < 19; j++) {
        printf("%s -> %s: %.1f\n",
               Types[1].effects[j].atkName,
               Types[1].effects[j].defName,
               Types[1].effects[j].multiplier);
    }

    return 0;
}