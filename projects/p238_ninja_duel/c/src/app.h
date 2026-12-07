#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HP 100
#define MAX_STAMINA 60
#define MAX_ATK 50
#define MAX_NINJAS 64
#define MAX_DUELS 8
#define GRID 9
#define HISTORY_DEPTH 128
#define INT_LIMIT 1000000000LL
#define TOKEN_MAX 64
#define TOKEN_MAX_COUNT 12
#define OUT_MAX 2048

typedef struct {
    char id[17];
    int duel;
    int hp;
    int stamina;
    int atk;
    int stance;
    int x;
    int y;
    int seq;
} Ninja;

typedef struct {
    Ninja items[MAX_NINJAS];
    int count;
    int duels;
    int seq;
    int strikes;
    int dmg_sum;
} Snapshot;

typedef struct {
    Ninja items[MAX_NINJAS];
    int count;
    int duels;
    int seq;
    int strikes;
    int dmg_sum;
} Store;

typedef struct {
    Snapshot stack[HISTORY_DEPTH];
    int count;
} History;

extern const char *const STANCE_NAMES[4];
extern const int STANCE_BONUS[4];
extern const int STANCE_SCORE[4];

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *tok, long long *out);
int parse_duel(const char *tok, int count, int *out);
int parse_stance(const char *tok);
int valid_id(const char *tok);

void store_init(Store *s, int duels);
void store_clear_ninjas(Store *s);
Ninja *store_find(Store *s, const char *id);
Ninja *store_add(Store *s, const char *id, int duel, int hp,
                 int stamina, int atk, int stance);
int store_count(const Store *s);
void store_snapshot(const Store *s, Snapshot *snap);
void store_restore(Store *s, const Snapshot *snap);

void hist_init(History *h);
void hist_clear(History *h);
void hist_record(History *h, Store *s);
int hist_undo(History *h, Store *s);
int hist_depth(const History *h);
void hist_undo_line(History *h, Store *s, char *out);

void mut_spawn(Store *s, History *h, char args[][TOKEN_MAX], int nargs, char *out);
void mut_move(Store *s, History *h, char args[][TOKEN_MAX], int nargs, char *out);
void mut_strike(Store *s, History *h, char args[][TOKEN_MAX], int nargs, char *out);
void mut_reset(Store *s, History *h, int nargs, char *out);

int query_living(Store *s, int duel, Ninja **pool);
void query_state(Store *s, char args[][TOKEN_MAX], int nargs, char *out);

int ranking_score(const Ninja *n);
void ranking_top(Store *s, char args[][TOKEN_MAX], int nargs, char *out);

void analytics_stats(Store *s, History *h, char *out);

#endif
