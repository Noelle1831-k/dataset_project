#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SLOTS 12
#define MAX_LEVEL 3
#define MAX_HISTORY 32
#define BASE_POPULATION 10
#define MAX_BUILDINGS 12

typedef struct {
    int id;
    int type;
    int slot;
    int level;
} Building;

typedef struct {
    int initialized;
    int gold;
    int wood;
    int mana;
    int turn;
    int max_turn;
    int population;
    int happiness;
    int peak_pop;
    Building buildings[MAX_BUILDINGS];
    int count;
} Town;

typedef struct {
    Town snapshots[MAX_HISTORY];
    int count;
} History;

typedef struct {
    const char *name;
    int gold;
    int wood;
    int mana;
    int out_gold;
    int out_mana;
    int happy;
    int housing;
    int score;
} TypeInfo;

typedef struct {
    int gold;
    int wood;
    int mana;
} Cost;

extern const TypeInfo TYPE_TABLE[5];

int type_index(const char *name);
const char *type_name(int index);
const TypeInfo *type_by_index(int index);
const TypeInfo *type_by_name(const char *name);
void town_reset(Town *town, int gold, int wood, int mana, int max_turn);
Town town_clone(const Town *town);
Building *find_by_id(Town *town, int id);
Building *find_by_slot(Town *town, int slot);
int town_capacity(const Town *town);
Cost total_spent(const Building *item);
Cost scale_cost(const TypeInfo *info, int factor);
int can_afford(const Town *town, Cost cost);

int tokenize_line(char *line, char **tokens, int max_tokens);
int parse_integer(const char *text, int low, int high, int *value);
char *command_key(char *text);

int history_push(History *history, const Town *town);
int history_undo(History *history, Town *restored);
void history_clear(History *history);
int history_depth(const History *history);

int ranking_adjacent(int left, int right);
int ranking_score(const Town *town, const Building *item);
typedef struct {
    int id;
    int score;
} RankRow;
int ranking_rows(const Town *town, int limit, RankRow *rows, int capacity);
int ranking_best(const Town *town);

int analytics_clamp(int value, int low, int high);
int analytics_happiness(const Town *town);
typedef struct {
    int gold;
    int wood;
    int mana;
    int turn;
    int max_turn;
    int population;
    int happiness;
    int peak_pop;
    int buildings;
    int average_level;
    int total_score;
    int top_score;
    int quests;
} TownStats;
TownStats analytics_stats(const Town *town);

typedef struct {
    int id;
    int type;
    int slot;
    int level;
    int score;
} QueryRow;
int query_rows(const Town *town, const char *type_filter, int min_level,
               QueryRow *rows, int capacity);

enum MutationCode {
    ERR_OK = 0,
    ERR_ARG = 1,
    ERR_TYPE = 2,
    ERR_SLOT = 3,
    ERR_DUP = 4,
    ERR_RESOURCE = 5,
    ERR_NOTFOUND = 6,
    ERR_MAXLEVEL = 7,
    ERR_LIMIT = 8
};

typedef struct {
    int code;
    int refund;
} DemolishResult;

typedef struct {
    int code;
    Town town;
} TickResult;

int mutation_build(Town *town, int id, const char *type_key, int slot);
int mutation_upgrade(Town *town, int id);
DemolishResult mutation_demolish(Town *town, int id);
TickResult mutation_tick(Town *town, int turns);

#endif
