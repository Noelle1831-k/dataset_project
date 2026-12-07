#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PUZZLES 1024
#define HISTORY_LIMIT 256
#define TOKEN_LIMIT 8

typedef struct {
    int pid;
    int room;
    char kind[10];
    int difficulty;
    int reward;
    int hints;
    int solved;
} Puzzle;

typedef struct {
    int rooms;
    int gold;
    int score;
    int moves;
    int room;
    int seq;
    int ready;
    int count;
    Puzzle items[MAX_PUZZLES];
    int index[MAX_PUZZLES + 1];
} Store;

typedef struct {
    int rooms;
    int gold;
    int score;
    int moves;
    int room;
    int seq;
    int ready;
    int count;
    Puzzle *rows;
} Snapshot;

typedef struct {
    Snapshot *stack[HISTORY_LIMIT];
    int size;
} History;

int split_tokens(char *line, char **tok, int max);
int parse_int(const char *text, int *out);
int parse_int_range(const char *text, int low, int high, int *out);
int kind_valid(const char *text);
int parse_room(const char *text, int rooms, int *out);
int tok_arity(char **tok, int ntok, int expected);
int ci_equal(const char *left, const char *right);

void store_init(Store *store);
void store_reset(Store *store, int rooms, int gold);
int store_add(Store *store, int room, const char *kind, int difficulty, int reward);
Puzzle *store_find(Store *store, int pid);

Snapshot *store_snapshot(Store *store);
void snapshot_free(Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

void history_clear(History *hist);
void history_push(History *hist, Snapshot *snap);
Snapshot *history_pop(History *hist);
int history_size(History *hist);

void do_init(Store *store, History *hist, char **tok, int ntok);
void do_add(Store *store, History *hist, char **tok, int ntok);
void do_hint(Store *store, History *hist, char **tok, int ntok);
void do_solve(Store *store, History *hist, char **tok, int ntok);
void do_move(Store *store, History *hist, char **tok, int ntok);
void do_undo(Store *store, History *hist);

void do_query(Store *store, char **tok, int ntok);
void do_rank(Store *store, char **tok, int ntok);
int puzzle_metric(const Puzzle *puzzle);
void do_stats(Store *store);
void do_state(Store *store, History *hist);

#endif
