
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

    srand((unsigned int)time(NULL));

    initializeTypes(Types);

    initializeMoves(&Moves, &moveCount, Types);

    initializePokemons(&Pokemons, &pokemonCount,
                       Types, Moves, moveCount);

    printf("Total Pokemons: %d\n\n", pokemonCount);

    for (int i = 0; i < 5 && i < pokemonCount; i++) {

        printf("Name: %s\n", Pokemons[i].name);

        printf("Types: %s / %s\n",
               Pokemons[i].types[0].name,
               Pokemons[i].types[1].name);

        printf("HP: %d\n", Pokemons[i].currentHP);

        printf("Moves:\n");

        for (int j = 0; j < 4; j++) {
            printf("  %s\n", Pokemons[i].moves[j].name);
        }

        printf("\n");
    }

    free(Moves);
    free(Pokemons);

    return 0;
}
