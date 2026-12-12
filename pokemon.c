
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"
#include <time.h>

void initializeTypes(Type Types[])
{

    FILE *file = fopen("types.txt", "r");

    if (file == NULL)
    {
        printf("Error opening types.txt\n");
        exit(1);
    }

    for (int i = 0; i < 18; i++)
    {

        if (fscanf(file, "%29s", Types[i].name) != 1)
        {
            printf("Error reading type name\n");
            fclose(file);
            exit(1);
        }

        for (int j = 0; j < 18; j++)
        {

            if (fscanf(file, "%29s %f",
                       Types[i].effects[j].defName,
                       &Types[i].effects[j].multiplier) != 2)
            {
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

void initializeMoves(Move **Moves, int *moveCount, Type Types[])
{

    FILE *file = fopen("moves.txt", "r");

    if (file == NULL)
    {
        printf("Error opening moves.txt\n");
        exit(1);
    }

    char line[256];
    *moveCount = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        (*moveCount)++;
    }

    if (*moveCount == 0)
    {
        printf("Empty moves file\n");
        fclose(file);
        exit(1);
    }

    *Moves = malloc(*moveCount * sizeof(Move));

    if (*Moves == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(file);
        exit(1);
    }

    rewind(file);

    for (int i = 0; i < *moveCount; i++)
    {

        char typeName[30];
        char category[30];
        float power;

        if (fscanf(file, "%29s %29s %29s %f",
                   (*Moves)[i].name,
                   typeName,
                   category,
                   &power) != 4)
        {

            printf("Error reading move\n");
            free(*Moves);
            fclose(file);
            exit(1);
        }

        (*Moves)[i].power = (int)power;

        int found = 0;

        for (int j = 0; j < 18; j++)
        {

            if (strcmp(typeName, Types[j].name) == 0)
            {
                (*Moves)[i].type = Types[j];
                found = 1;
                break;
            }
        }

        if (found == 0)
        {
            printf("Unknown move type\n");
            free(*Moves);
            fclose(file);
            exit(1);
        }

        if (strcmp(category, "Physical") == 0)
        {
            (*Moves)[i].category = PHYSICAL;
            (*Moves)[i].range = 2;
        }
        else if (strcmp(category, "Special") == 0)
        {
            (*Moves)[i].category = SPECIAL;
            (*Moves)[i].range = 4;
        }
        else
        {
            printf("Unknown move category\n");
            free(*Moves);
            fclose(file);
            exit(1);
        }
    }

    fclose(file);
}

void initializePokemons(Pokemon **Pokemons, int *pokemonCount,
                        Type Types[], Move Moves[], int moveCount)
{

    FILE *file = fopen("pokemon.txt", "r");

    if (file == NULL)
    {
        printf("Error opening pokemon.txt\n");
        free(Moves);
        exit(1);
    }

    char line[200];
    *pokemonCount = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        (*pokemonCount)++;
    }

    *Pokemons = malloc(*pokemonCount * sizeof(Pokemon));

    if (*Pokemons == NULL)
    {
        printf("Memory allocation failed\n");
        free(Moves);
        fclose(file);
        exit(1);
    }

    rewind(file);

    Type none = {0};
    strcpy(none.name, "None");

    for (int j = 0; j < 19; j++)
    {

        strcpy(none.effects[j].atkName, "None");

        if (j < 18)
        {
            strcpy(none.effects[j].defName, Types[j].name);
        }
        else
        {
            strcpy(none.effects[j].defName, "None");
        }

        none.effects[j].multiplier = 1.0;
    }

    if (moveCount < 4)
    {
        printf("Not enough moves\n");
        free(Moves);
        free(*Pokemons);
        fclose(file);
        exit(1);
    }

    for (int i = 0; i < *pokemonCount; i++)
    {

        Pokemon *p = &(*Pokemons)[i];

        char type1[30];
        char type2[30];

        if (fscanf(file, "%29s %29s %29s %d %d %d %d %d %d",
                   p->name, type1, type2,
                   &p->maxHP, &p->attack, &p->defense,
                   &p->spAtk, &p->spDef, &p->speed) != 9)
        {

            printf("Invalid Pokemon data\n");
            free(Moves);
            free(*Pokemons);
            fclose(file);
            exit(1);
        }

        p->currentHP = p->maxHP;

        p->types[0] = none;
        p->types[1] = none;

        for (int j = 0; j < 18; j++)
        {

            if (strcmp(type1, Types[j].name) == 0)
            {
                p->types[0] = Types[j];
            }

            if (strcmp(type2, Types[j].name) == 0)
            {
                p->types[1] = Types[j];
            }
        }

        int selected[4];

        for (int j = 0; j < 4; j++)
        {

            int index;
            int duplicate;

            do
            {
                index = rand() % moveCount;
                duplicate = 0;

                for (int k = 0; k < j; k++)
                {

                    if (selected[k] == index)
                    {
                        duplicate = 1;
                    }
                }

            } while (duplicate);

            selected[j] = index;
            p->moves[j] = Moves[index];
        }
    }

    fclose(file);
}

void initialize(Type Types[], Move **Moves, int *moveCount,
                Pokemon **Pokemons, int *pokemonCount,
                Player *Player1, Player *Player2)
{
    srand((unsigned int)time(NULL));
    initializeTypes(Types);

    initializeMoves(Moves, moveCount, Types);

    initializePokemons(Pokemons, pokemonCount,
                       Types, *Moves, *moveCount);

    if (*pokemonCount < 12)
    {
        printf("Not enough Pokemons\n");
        free(*Moves);
        free(*Pokemons);
        exit(1);
    }

    strcpy(Player1->name, "Player 1");
    strcpy(Player2->name, "Player 2");

    int selected[12];

    for (int i = 0; i < 12; i++)
    {

        int index;
        int duplicate;

        do
        {
            index = rand() % (*pokemonCount);
            duplicate = 0;

            for (int j = 0; j < i; j++)
            {

                if (strcmp((*Pokemons)[index].name,
                           (*Pokemons)[selected[j]].name) == 0)
                {
                    duplicate = 1;
                }
            }

        } while (duplicate);

        selected[i] = index;

        if (i < 6)
        {
            Player1->Pokemons[i] = (*Pokemons)[index];
        }
        else
        {
            Player2->Pokemons[i - 6] = (*Pokemons)[index];
        }
    }

    Player1->currentIndex = 1;
    Player2->currentIndex = 1;

    Player1->position.x = 0;
    Player1->position.y = 4;

    Player2->position.x = 9;
    Player2->position.y = 4;
}

void freeMemory(Move *Moves, Pokemon *Pokemons)
{

    free(Moves);
    free(Pokemons);
}
