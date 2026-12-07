#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROLE_COUNT 5
#define STAT_MIN 0
#define STAT_MAX 999
#define ID_LIMIT 12
#define NAME_LIMIT 16
#define K_MIN 1
#define K_MAX 5
#define MAX_HEROES 12
#define HISTORY_MAX 64
#define INT_LIMIT 1000000
#define MAX_TOKENS 16
#define TOKEN_CHARS 32
#define MAX_LINES 14

typedef struct {
    char hid[TOKEN_CHARS];
    char role[TOKEN_CHARS];
    int atk;
    int dfn;
    int util;
    char name[TOKEN_CHARS];
} Hero;

typedef struct {
    int score;
    int stats;
    int cover;
    int distinct;
    int synergy;
    int penalty;
} Breakdown;

typedef struct {
    Hero heroes[MAX_HEROES];
    int count;
    char formation[MAX_HEROES][TOKEN_CHARS];
    int formationCount;
    int formationScore;
    int hasFormation;
} Store;

typedef struct {
    Hero frames[HISTORY_MAX][MAX_HEROES];
    int frameCounts[HISTORY_MAX];
    int frameCount;
} History;

typedef struct {
    bool ok;
    int value;
} ParseInt;

typedef struct {
    char items[MAX_TOKENS][TOKEN_CHARS];
    int count;
} Tokens;

typedef struct {
    char lines[MAX_LINES][128];
    int count;
} Lines;

extern const char *ROLE_NAMES[ROLE_COUNT];

void lines_clear(Lines *out);
void lines_push(Lines *out, const char *text);

void tokenize(const char *line, Tokens *out);
ParseInt parse_integer(const char *token);
bool valid_id(const char *token);
bool valid_name(const char *token);
bool valid_role(const char *token);
int role_index(const char *token);
bool valid_metric(const char *token);
bool valid_field(const char *token);
bool stat_ok(int value);

int hero_total(const Hero *hero);
void store_reset(Store *store);
void clear_formation(Store *store);
Hero *store_find(Store *store, const char *hid);
bool store_add(Store *store, const Hero *hero);
bool store_remove(Store *store, const char *hid);
int store_sorted(const Store *store, Hero *out);
void role_counts(const Store *store, int *counts);

void history_reset(History *history);
void history_record(History *history, const Store *store);
int history_undo(History *history, Store *store, int steps);

void add_hero(Store *store, History *history, const Tokens *args, Lines *out);
void update_hero(Store *store, History *history, const Tokens *args, Lines *out);
void delete_hero(Store *store, History *history, const Tokens *args, Lines *out);
void undo_command(Store *store, History *history, const Tokens *args, Lines *out);

void format_hero(const Hero *hero, char *buf, size_t size);
void query_command(Store *store, const Tokens *args, Lines *out);

int metric_value(const Hero *hero, const char *metric);
int popcount(int mask);
void breakdown(const Hero *heroes, int n, Breakdown *info);
bool best_formation(const Store *store, int k, char ids[MAX_HEROES][TOKEN_CHARS], int *id_count, Breakdown *info);

int median_of(const int *values, int n);
void stats_lines(const Store *store, Lines *out);
void eval_lines(const Breakdown *info, Lines *out);

void dispatch(Store *store, History *history, const Tokens *tokens, Lines *out);

#endif
