#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESOURCE_CAP 999999
#define MAX_BUILDING 20
#define MAX_TECH 5
#define MAX_TURNS 50
#define MAX_TOKENS 12
#define MAX_TOKEN 64
#define MAX_KINGDOMS 64
#define MAX_HISTORY 64
#define MAX_LINE 1024

enum ParseStatus { PARSE_OK = 0, PARSE_BAD_ARG = 1, PARSE_RANGE = 2 };

typedef struct {
    char kid[17];
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long turn;
    long long territory;
    long long farms;
    long long mines;
    long long lumberyards;
    long long barracks;
    long long walls;
    long long infantry;
    long long archer;
    long long cavalry;
    long long agriculture;
    long long metallurgy;
    long long logistics;
} Kingdom;

typedef struct {
    Kingdom realms[MAX_KINGDOMS];
    int count;
} Store;

typedef struct {
    Kingdom realms[MAX_KINGDOMS];
    int count;
} Snapshot;

typedef struct {
    char label[16];
    Snapshot snap;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int cap;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN];
    int count;
} Tokens;

typedef struct {
    char **rows;
    int count;
    int cap;
} Lines;

typedef struct {
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long army;
    long long territory;
    long long score;
} Totals;

int tokenize(const char *line, Tokens *tokens);
void keyword(const char *text, char *out, int out_size);
bool valid_id(const char *text);
bool parse_int(const char *text, long long *out);
int int_in_range(const char *text, long long low, long long high,
                 long long *out);
const char *status_code(int status);
long long bump(long long value, long long gain);
bool is_building(const char *name);
bool is_unit(const char *name);
bool is_tech(const char *name);
bool building_cost(const char *name, long long *gold, long long *wood,
                   long long *stone);
bool unit_cost(const char *name, long long *gold, long long *food,
               long long *wood);

void lines_init(Lines *lines);
void lines_pushf(Lines *lines, const char *fmt, ...);
void lines_push_err(Lines *lines, const char *code);
void lines_free(Lines *lines);

void kingdom_init(Kingdom *realm, const char *kid, long long gold,
                  long long food, long long wood, long long stone);
long long kingdom_army(const Kingdom *realm);
long long kingdom_buildings(const Kingdom *realm);
long long kingdom_techs(const Kingdom *realm);
long long kingdom_army_cap(const Kingdom *realm);
long long kingdom_building_count(const Kingdom *realm, const char *name);
void kingdom_add_building(Kingdom *realm, const char *name, long long qty);
long long kingdom_unit_count(const Kingdom *realm, const char *name);
void kingdom_add_units(Kingdom *realm, const char *name, long long qty);
long long kingdom_remove_units(Kingdom *realm, const char *name, long long qty);

Kingdom *store_find(Store *store, const char *kid);
bool store_has(const Store *store, const char *kid);
long long store_count(const Store *store);
bool store_add(Store *store, const Kingdom *realm);
void store_snapshot(const Store *store, Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

void history_push(History *hist, const char *label, const Store *store);
long long history_size(const History *hist);
bool history_empty(const History *hist);
bool history_undo(History *hist, Store *store, char *label_out,
                  int label_size);

void cmd_init(Store *store, History *hist, const Tokens *tokens, Lines *out);
void cmd_build(Store *store, History *hist, const Tokens *tokens, Lines *out);
void cmd_research(Store *store, History *hist, const Tokens *tokens,
                  Lines *out);
void cmd_recruit(Store *store, History *hist, const Tokens *tokens,
                 Lines *out);
void cmd_attack(Store *store, History *hist, const Tokens *tokens,
                Lines *out);
void cmd_tick(Store *store, History *hist, const Tokens *tokens, Lines *out);
void cmd_undo(Store *store, History *hist, const Tokens *tokens, Lines *out);

long long score_of(const Kingdom *realm);
int compare_realms(const void *left, const void *right);
long long ranked(const Store *store, const Kingdom **out);
void rank_lines(const Store *store, long long limit, Lines *out);

void summarize(const Store *store, Totals *totals);
long long median_score(const Store *store);
void format_stats(const Store *store, Lines *out);

void format_kingdom(const Kingdom *realm, char *buffer, int size);
void dispatch_query(const Store *store, const Tokens *tokens, Lines *out);
void handle(Store *store, History *hist, const Tokens *tokens, Lines *out);

#endif
