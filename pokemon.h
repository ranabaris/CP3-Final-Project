#ifndef POKEMON_H
#define POKEMON_H

typedef struct
{
    char atkName[30];
    char defName[30];
    float multiplier;
} TypeEffect;

typedef struct
{
    char name[30];
    TypeEffect effects[19];
} Type;

typedef enum
{
    PHYSICAL,
    SPECIAL
} MoveCategory;

typedef struct
{
    char name[30];
    Type type;
    MoveCategory category;
    int power;
    int range;
} Move;

typedef struct
{
    int x;
    int y;
} Position;

typedef struct
{
    char name[30];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct
{
    char name[30];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

typedef struct
{
    int roundNumber;
    char summary[200];
} RoundLog;

void initializeTypes(Type Types[]);

void initializeMoves(Move **Moves, int *moveCount,
                     Type Types[]);

void initializePokemons(Pokemon **Pokemons,
                        int *pokemonCount,
                        Type Types[], Move Moves[],
                        int moveCount);

void initialize(Type Types[], Move **Moves,
                int *moveCount, Pokemon **Pokemons,
                int *pokemonCount,
                Player *Player1, Player *Player2);

void printBoard(Player *Player1, Player *Player2);

int calculateDistance(Position p1, Position p2);

int calculateDamage(Pokemon *attacker, Pokemon *defender,
                    Move *move);

int attackPokemon(Player *Player1, Player *Player2,
                  int moveIndex);
void applyDamage(Player *Player1, Player *Player2,
                 int choice1, int choice2,
                 int selected1, int selected2,
                 int *damage1, int *damage2);

int getChoice(Player *player);
int selectMove(Player *player);

int selectPokemon(Player *player);

Position selectPosition(Player *player, Player *opponent);

void changeFaintedPokemon(Player *player);

void playRound(Player *Player1, Player *Player2,
               RoundLog *log, int roundNumber);

int hasPokemon(Player *player);

void game(Player *Player1, Player *Player2);

void freeMemory(Move *Moves, Pokemon *Pokemons);

#endif
