#include <stdio.h>
#include <stdlib.h>
#include "pokemon.h"

int calculateDistance(Position p1, Position p2) {

    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

void printBoard(Player *Player1, Player *Player2) {

    printf("\n    ");

    for (int x = 0; x < 10; x++) {
        printf("%d ", x);
    }

    printf("\n");

    for (int y = 0; y < 10; y++) {

        printf("%d   ", y);

        for (int x = 0; x < 10; x++) {

            if (x == Player1->position.x &&
                y == Player1->position.y) {
                printf("1 ");
            }
            else if (x == Player2->position.x &&
                     y == Player2->position.y) {
                printf("2 ");
            }
            else {
                printf(". ");
            }
        }

        printf("\n");
    }

    Pokemon *p1 = &Player1->Pokemons[Player1->currentIndex - 1];
    Pokemon *p2 = &Player2->Pokemons[Player2->currentIndex - 1];

    printf("\n1: %s HP %d/%d (%d,%d)\n",
           p1->name, p1->currentHP, p1->maxHP,
           Player1->position.x, Player1->position.y);

    printf("2: %s HP %d/%d (%d,%d)\n",
           p2->name, p2->currentHP, p2->maxHP,
           Player2->position.x, Player2->position.y);

    printf("Distance: %d\n",
           calculateDistance(Player1->position,
                             Player2->position));
}