#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEVEL 5
#define MAX_BUILDINGS 64
#define MAX_HISTORY 32
#define MAX_TICKS 1000
#define VALUE_MAX 1000000000LL
#define NAME_MAX 16
#define TOKEN_MAX 64
#define MAX_TOKENS 8
#define LABEL_MAX 32

typedef struct {
    char name[20];
    char kind[16];
    long long level;
    long long inv_gold;
    long long inv_food;
    long long inv_stone;
} Building;

typedef struct {
    char label[LABEL_MAX];
    long long tick;
    long long gold;
    long long food;
    long long stone;
    long long prestige;
    long long defense;
    long long army;
    Building rows[MAX_BUILDINGS];
    int row_count;
} HistoryEntry;

typedef struct {
    long long gold;
    long long food;
    long long stone;
    long long prestige;
    long long defense;
    long long army;
    long long tick;
    Building buildings[MAX_BUILDINGS];
    int count;
    HistoryEntry history[MAX_HISTORY];
    int hist_count;
} Kingdom;

typedef long long (*Scorer)(const Building *);

extern const char *const TYPE_NAMES[5];
extern const long long COST_TABLE[5][3];
extern const long long YIELD_TABLE[5][6];

int tokenize(const char *line, char (*tokens)[TOKEN_MAX], int max_tokens);
bool is_digits(const char *text);
bool parse_positive(const char *token, long long *value);
bool is_name(const char *token);
bool is_type(const char *token);
int type_index(const char *token);
long long clamp_nonneg(long long value);

void init_kingdom(Kingdom *kingdom, long long gold, long long food, long long stone);
const long long *cost_of(const char *kind);
const long long *yield_of(const char *kind);
int find_building(const Kingdom *kingdom, const char *name);
int add_building(Kingdom *kingdom, const Building *building);
int remove_building_at(Kingdom *kingdom, int index, Building *out);
long long level_total(const Kingdom *kingdom);
int count_kind(const Kingdom *kingdom, const char *kind);
int kind_order(const char *kind);

bool can_pay(const Kingdom *kingdom, long long gold, long long food, long long stone);
void pay(Kingdom *kingdom, long long gold, long long food, long long stone);
const char *build(Kingdom *kingdom, const char *name, const char *kind);
void upgrade_cost(const Building *building, long long *gold, long long *food, long long *stone);
const char *upgrade(Kingdom *kingdom, const char *name);
const char *demolish(Kingdom *kingdom, const char *name);
void advance_one(Kingdom *kingdom);
void tick(Kingdom *kingdom, long long count);

void capture(Kingdom *kingdom, const char *label);
void drop_last(Kingdom *kingdom);
bool undo(Kingdom *kingdom, char *label_out);

long long building_base(const char *kind);
long long score_building(const Building *building);
int collect_ranked(const Kingdom *kingdom, Building *rows, int max);
void print_rank(const Kingdom *kingdom, long long limit, Scorer scorer);
long long kingdom_score(const Kingdom *kingdom, Scorer scorer);

const Building *find_top(const Kingdom *kingdom, Scorer scorer);
void print_state(const Kingdom *kingdom, long long score);
void print_list(const Kingdom *kingdom, Scorer scorer);
void print_types(const Kingdom *kingdom);

long long mean_level(const Kingdom *kingdom);
void print_stats(const Kingdom *kingdom);

#endif
