
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

int calculateDistance(Position p1, Position p2)
{

    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

void printBoard(Player *Player1, Player *Player2)
{

    printf("\n   ");

    for (int x = 0; x < 10; x++)
    {
        printf("%d ", x);
    }

    printf("\n");

    for (int y = 0; y < 10; y++)
    {

        printf("%d  ", y);

        for (int x = 0; x < 10; x++)
        {

            if (Player1->position.x == x &&
                Player1->position.y == y)
            {
                printf("1 ");
            }
            else if (Player2->position.x == x &&
                     Player2->position.y == y)
            {
                printf("2 ");
            }
            else
            {
                printf(". ");
            }
        }

        printf("\n");
    }

    Pokemon *p1 =
        &Player1->Pokemons[Player1->currentIndex - 1];

    Pokemon *p2 =
        &Player2->Pokemons[Player2->currentIndex - 1];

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

int calculateDamage(Pokemon *attacker, Pokemon *defender,
                    Move *move)
{

    float attack;
    float defense;
    float typeEffect1 = 1.0;
    float typeEffect2 = 1.0;
    float stab = 1.0;

    if (move->category == PHYSICAL)
    {
        attack = attacker->attack;
        defense = defender->defense;
    }
    else
    {
        attack = attacker->spAtk;
        defense = defender->spDef;
    }

    for (int i = 0; i < 19; i++)
    {

        if (strcmp(move->type.effects[i].defName,
                   defender->types[0].name) == 0)
        {
            typeEffect1 = move->type.effects[i].multiplier;
        }

        if (strcmp(move->type.effects[i].defName,
                   defender->types[1].name) == 0)
        {
            typeEffect2 = move->type.effects[i].multiplier;
        }
    }

    if (strcmp(move->type.name,
               attacker->types[0].name) == 0 ||
        strcmp(move->type.name,
               attacker->types[1].name) == 0)
    {
        stab = 1.5;
    }

    if (defense <= 0)
    {
        return 0;
    }

    float damage = move->power * (attack / defense) * typeEffect1 * typeEffect2 * stab;

    return (int)damage;
}

int attackPokemon(Player *Player1, Player *Player2,
                  int moveIndex)
{

    if (moveIndex < 1 || moveIndex > 4)
    {
        return -2;
    }

    Pokemon *attacker =
        &Player1->Pokemons[Player1->currentIndex - 1];

    Pokemon *defender =
        &Player2->Pokemons[Player2->currentIndex - 1];

    Move *move = &attacker->moves[moveIndex - 1];

    int distance = calculateDistance(Player1->position,
                                     Player2->position);

    if (distance > move->range)
    {

        printf("%s is out of range! (distance %d, range %d)\n",
               move->name, distance, move->range);

        return -1;
    }

    int damage = calculateDamage(attacker, defender, move);

    defender->currentHP -= damage;

    if (defender->currentHP < 0)
    {
        defender->currentHP = 0;
    }

    printf("%s used %s (%d damage)\n",
           attacker->name, move->name, damage);

    return damage;
}
void applyDamage(Player *Player1, Player *Player2,
                 int choice1, int choice2,
                 int selected1, int selected2,
                 int *damage1, int *damage2)
{

    Pokemon *p1 =
        &Player1->Pokemons[Player1->currentIndex - 1];

    Pokemon *p2 =
        &Player2->Pokemons[Player2->currentIndex - 1];

    if (p1->speed >= p2->speed)
    {

        if (choice1 == 1 && p1->currentHP > 0)
        {
            *damage1 = attackPokemon(Player1, Player2, selected1);
        }

        if (choice2 == 1 && p2->currentHP > 0)
        {
            *damage2 = attackPokemon(Player2, Player1, selected2);
        }
    }
    else
    {

        if (choice2 == 1 && p2->currentHP > 0)
        {
            *damage2 = attackPokemon(Player2, Player1, selected2);
        }

        if (choice1 == 1 && p1->currentHP > 0)
        {
            *damage1 = attackPokemon(Player1, Player2, selected1);
        }
    }
}
int readNumber(int min, int max)
{
    int number;
    int result;
    int ch;

    while (1)
    {
        result = scanf("%d", &number);

        if (result == EOF)
        {
            return 0;
        }

        if (result == 1 && number >= min && number <= max)
        {
            return number;
        }

        printf("Invalid input. Try again: ");

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    }
}

int getChoice(Player *player)
{

    printf("\n%s, select an action:\n", player->name);

    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("3 - Move\n");

    printf("Your choice: ");

    return readNumber(1, 3);
}

int selectMove(Player *player)
{

    Pokemon *p =
        &player->Pokemons[player->currentIndex - 1];

    for (int i = 0; i < 4; i++)
    {

        printf("%d - %s (range %d)\n",
               i + 1,
               p->moves[i].name,
               p->moves[i].range);
    }

    printf("Please select a move: ");

    return readNumber(1, 4);
}

int selectPokemon(Player *player)
{
    int choice;
    int available = 0;

    for (int i = 0; i < 6; i++)
    {
        if (player->Pokemons[i].currentHP > 0 &&
            i + 1 != player->currentIndex)
        {
            available++;

            printf("%d - %s (HP: %d)\n",
                   i + 1,
                   player->Pokemons[i].name,
                   player->Pokemons[i].currentHP);
        }
    }

    if (available == 0)
    {
        printf("No other Pokemon available.\n");
        return player->currentIndex;
    }

    while (1)
    {
        printf("Please select a Pokemon: ");
        choice = readNumber(1, 6);

        if (choice == 0)
        {
            return 0;
        }

        if (player->Pokemons[choice - 1].currentHP > 0 &&
            choice != player->currentIndex)
        {
            return choice;
        }

        printf("This Pokemon is not available.\n");
    }
}

Position selectPosition(Player *player, Player *opponent)
{
    Position target;
    int result;
    int ch;

    while (1)
    {
        printf("Please enter target x and y: ");

        result = scanf("%d %d", &target.x, &target.y);

        if (result == EOF)
        {
            return player->position;
        }

        if (result != 2)
        {
            printf("Invalid input.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            continue;
        }

        if (target.x < 0 || target.x > 9 ||
            target.y < 0 || target.y > 9)
        {
            printf("Position is outside the board.\n");
            continue;
        }

        int distance = calculateDistance(player->position, target);

        if (distance < 1 || distance > 3)
        {
            printf("Invalid movement distance.\n");
            continue;
        }

        if (target.x == opponent->position.x &&
            target.y == opponent->position.y)
        {
            printf("This position is occupied.\n");
            continue;
        }

        return target;
    }
}



void changeFaintedPokemon(Player *player)
{

    int index = player->currentIndex - 1;

    if (player->Pokemons[index].currentHP > 0)
    {
        return;
    }

    for (int j = 1; j <= 6; j++)
    {
        int i = (index + j) % 6;

        if (player->Pokemons[i].currentHP > 0)
        {

            player->currentIndex = i + 1;

            printf("%s selected %s\n",
                   player->name,
                   player->Pokemons[i].name);

            return;
        }
    }
}

void playRound(Player *Player1, Player *Player2,
               RoundLog *log, int roundNumber)
{

    printBoard(Player1, Player2);

    int choice1 = getChoice(Player1);
    int choice2 = getChoice(Player2);

    int selected1 = 0;
    int selected2 = 0;

    int damage1 = -2;
    int damage2 = -2;

    Position target1 = Player1->position;
    Position target2 = Player2->position;

    char action1[80];
    char action2[80];

    if (choice1 == 1)
    {
        selected1 = selectMove(Player1);
    }
    else if (choice1 == 2)
    {
        selected1 = selectPokemon(Player1);
    }
    else if (choice1 == 3)
    {
        target1 = selectPosition(Player1, Player2);
    }

    if (choice2 == 1)
    {
        selected2 = selectMove(Player2);
    }
    else if (choice2 == 2)
    {
        selected2 = selectPokemon(Player2);
    }
    else if (choice2 == 3)
    {
        target2 = selectPosition(Player2, Player1);
    }

    log->roundNumber = roundNumber;

    if (feof(stdin) || ferror(stdin))
    {

        snprintf(log->summary, sizeof(log->summary),
                 "Round interrupted.");

        return;
    }

    if (choice1 == 2 && selected1 > 0)
    {
        Player1->currentIndex = selected1;
    }

    if (choice2 == 2 && selected2 > 0)
    {
        Player2->currentIndex = selected2;
    }

    Pokemon *p1 =
        &Player1->Pokemons[Player1->currentIndex - 1];

    Pokemon *p2 =
        &Player2->Pokemons[Player2->currentIndex - 1];

    if (choice1 == 3 && choice2 == 3 &&
        target1.x == target2.x &&
        target1.y == target2.y)
    {

        if (p1->speed >= p2->speed)
        {
            Player1->position = target1;
            printf("%s movement cancelled.\n", Player2->name);
        }
        else
        {
            Player2->position = target2;
            printf("%s movement cancelled.\n", Player1->name);
        }
    }
    else
    {

        if (choice1 == 3)
        {
            Player1->position = target1;
        }

        if (choice2 == 3)
        {
            Player2->position = target2;
        }
    }

    applyDamage(Player1, Player2,
                choice1, choice2,
                selected1, selected2,
                &damage1, &damage2);

    if (choice1 == 1)
    {

        if (damage1 == -1)
        {

            snprintf(action1, sizeof(action1),
                     "%s out of range",
                     p1->moves[selected1 - 1].name);
        }
        else if (damage1 == -2)
        {

            snprintf(action1, sizeof(action1),
                     "%s could not attack", p1->name);
        }
        else
        {

            snprintf(action1, sizeof(action1),
                     "%s used %s (%d damage)",
                     p1->name,
                     p1->moves[selected1 - 1].name,
                     damage1);
        }
    }
    else if (choice1 == 2)
    {

        snprintf(action1, sizeof(action1),
                 "%s sent %s", Player1->name, p1->name);
    }
    else
    {

        if (Player1->position.x == target1.x &&
            Player1->position.y == target1.y)
        {

            snprintf(action1, sizeof(action1),
                     "%s moved to (%d,%d)",
                     p1->name,
                     Player1->position.x,
                     Player1->position.y);
        }
        else
        {
            snprintf(action1, sizeof(action1),
                     "%s movement cancelled", p1->name);
        }
    }

    if (choice2 == 1)
    {

        if (damage2 == -1)
        {

            snprintf(action2, sizeof(action2),
                     "%s out of range",
                     p2->moves[selected2 - 1].name);
        }
        else if (damage2 == -2)
        {

            snprintf(action2, sizeof(action2),
                     "%s could not attack", p2->name);
        }
        else
        {

            snprintf(action2, sizeof(action2),
                     "%s used %s (%d damage)",
                     p2->name,
                     p2->moves[selected2 - 1].name,
                     damage2);
        }
    }
    else if (choice2 == 2)
    {

        snprintf(action2, sizeof(action2),
                 "%s sent %s", Player2->name, p2->name);
    }
    else
    {

        if (Player2->position.x == target2.x &&
            Player2->position.y == target2.y)
        {

            snprintf(action2, sizeof(action2),
                     "%s moved to (%d,%d)",
                     p2->name,
                     Player2->position.x,
                     Player2->position.y);
        }
        else
        {
            snprintf(action2, sizeof(action2),
                     "%s movement cancelled", p2->name);
        }
    }

    int oldIndex1 = Player1->currentIndex;
    int oldIndex2 = Player2->currentIndex;

    changeFaintedPokemon(Player1);
    changeFaintedPokemon(Player2);

    if (oldIndex1 != Player1->currentIndex)
    {

        snprintf(log->summary, sizeof(log->summary),
                 "%.55s - %.55s - %s sent %s",
                 action1, action2,
                 Player1->name,
                 Player1->Pokemons[Player1->currentIndex - 1].name);
    }
    else if (oldIndex2 != Player2->currentIndex)
    {

        snprintf(log->summary, sizeof(log->summary),
                 "%.55s - %.55s - %s sent %s",
                 action1, action2,
                 Player2->name,
                 Player2->Pokemons[Player2->currentIndex - 1].name);
    }
    else
    {

        snprintf(log->summary, sizeof(log->summary),
                 "%s - %s", action1, action2);
    }
}
int hasPokemon(Player *player)
{

    for (int i = 0; i < 6; i++)
    {

        if (player->Pokemons[i].currentHP > 0)
        {
            return 1;
        }
    }

    return 0;
}
void game(Player *Player1, Player *Player2)
{

    RoundLog *history = NULL;
    int roundCount = 0;

    while (hasPokemon(Player1) &&
           hasPokemon(Player2))
    {

        RoundLog *temp = realloc(history,
                                 (roundCount + 1) * sizeof(RoundLog));

        if (temp == NULL)
        {
            printf("Memory allocation failed.\n");
            free(history);
            return;
        }

        history = temp;

        printf("\n===== ROUND %d =====\n",
               roundCount + 1);

        playRound(Player1, Player2,
                  &history[roundCount],
                  roundCount + 1);

        if (feof(stdin) || ferror(stdin))
        {
            printf("\nGame interrupted.\n");
            free(history);
            return;
        }

        roundCount++;
    }

    printf("\n===== GAME OVER =====\n");

    if (hasPokemon(Player1))
    {
        printf("Winner: %s\n", Player1->name);
    }
    else
    {
        printf("Winner: %s\n", Player2->name);
    }

    printf("\n===== BATTLE HISTORY =====\n");

    for (int i = 0; i < roundCount; i++)
    {

        printf("Round %d: %s\n",
               history[i].roundNumber,
               history[i].summary);
    }

    free(history);
}