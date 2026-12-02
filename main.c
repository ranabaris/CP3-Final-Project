#include <stdio.h>
#include <stdlib.h>
#include "pokemon.h"

int main(void) {

    Type Types[18];
    Move *Moves = NULL;
    int moveCount = 0;

    initializeTypes(Types);
    initializeMoves(&Moves, &moveCount, Types);

    printf("Total moves: %d\n\n", moveCount);

    for (int i = 0; i < moveCount; i++) {
        printf("%s %s %d Range: %d\n",
               Moves[i].name,
               Moves[i].type.name,
               Moves[i].power,
               Moves[i].range);
    }

    free(Moves);

    return 0;
}