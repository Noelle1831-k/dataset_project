#ifndef CITY_SPRINT_APP_H
#define CITY_SPRINT_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define TRACK_LEN 5000
#define MAX_CAPACITY 64
#define MAX_NAME_LEN 20
#define MAX_HISTORY 32
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 64

typedef struct {
    int rid;
    char name[MAX_NAME_LEN + 1];
    int speed;
    int handling;
    int stamina;
    int progress;
    bool finished;
    int finish_tick;
} Racer;

typedef struct {
    int capacity;
    bool initialized;
    int elapsed;
    Racer racers[MAX_CAPACITY];
    int racer_count;
} RaceState;

typedef struct {
    char kind[8];
    RaceState snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} TokenList;

void parser_tokenize(const char *line, TokenList *tokens);
int parser_parse_int(const char *text, int *value);
int parser_parse_bounded(const char *text, int low, int high, int *value);
int parser_parse_racer_id(const char *text, int *value);
int parser_require_count(const TokenList *tokens, int expected);
int parser_valid_name(const char *name);

void store_new_state(RaceState *state);
void store_reset_state(RaceState *state, int capacity);
Racer *store_find_racer(RaceState *state, int rid);
const char *store_can_add(RaceState *state, int rid);
void store_add_racer(RaceState *state, const Racer *racer);
int store_remove_racer(RaceState *state, int rid);
void store_copy_state(RaceState *target, const RaceState *source);
void store_restore_state(RaceState *state, const RaceState *snapshot);

void history_init(History *history);
void history_clear(History *history);
void history_record(History *history, const RaceState *state, const char *kind);
int history_undo(History *history, RaceState *state, char *kind_out);
int history_size(const History *history);
int history_is_empty(const History *history);

const char *mutations_add_racer(RaceState *state, int rid, const char *name,
                                int speed, int handling, int stamina);
const char *mutations_delete_racer(RaceState *state, int rid);
const char *mutations_step_race(RaceState *state, int ticks);

Racer *query_one(RaceState *state, int rid);
void query_print_racer(const Racer *racer);
int query_matching(const RaceState *state, int minimum, Racer *selected);
int query_all(const RaceState *state, int minimum);

bool ranking_rank_less(const Racer *left, const Racer *right);
int ranking_sorted(const RaceState *state, Racer *ordered);
int ranking_leader_id(const RaceState *state);
int ranking_finished_count(const RaceState *state);
int ranking_best_progress(const RaceState *state);
void ranking_print(const RaceState *state, int limit);

int analytics_average(int total, int count);
void analytics_print_stats(const RaceState *state);

#endif
