
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "pokemon.h"

int main(void) {

    Type Types[18];

    Move *Moves = NULL;
    int moveCount = 0;

    Pokemon *Pokemons = NULL;
    int pokemonCount = 0;

    Player Player1;
    Player Player2;

    srand((unsigned int)time(NULL));

    initialize(Types, &Moves, &moveCount,
               &Pokemons, &pokemonCount,
               &Player1, &Player2);

    printf("%s\n", Player1.name);

    for (int i = 0; i < 6; i++) {
        printf("%d. %s\n",
               i + 1, Player1.Pokemons[i].name);
    }

    printf("Position: (%d, %d)\n\n",
           Player1.position.x,
           Player1.position.y);

    printf("%s\n", Player2.name);

    for (int i = 0; i < 6; i++) {
        printf("%d. %s\n",
               i + 1, Player2.Pokemons[i].name);
    }

    printf("Position: (%d, %d)\n",
           Player2.position.x,
           Player2.position.y);

    free(Moves);
    free(Pokemons);

    return 0;
}
