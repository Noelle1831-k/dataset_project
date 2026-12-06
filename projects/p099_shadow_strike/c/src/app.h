#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TARGETS 700
#define MAX_HISTORY 128
#define MAX_ID 24
#define MAX_ZONE 24
#define MAX_TOKEN 48
#define MAX_TOKENS 16
#define MAX_LINE 4096
#define OUT_SIZE 65536

typedef struct {
    char id[MAX_ID + 1];
    char zone[MAX_ZONE + 1];
    int difficulty;
    int value;
    int status;
    int attempts;
} Target;

typedef struct {
    Target targets[MAX_TARGETS];
    int target_count;
    int score;
    int alert;
    int turn;
    int combo;
} GameState;

typedef struct {
    GameState states[MAX_HISTORY];
    int count;
    int head;
} History;

int split_line(char *line, char tokens[][MAX_TOKEN], int max_tokens);
int valid_name(const char *token);
int parse_int_token(const char *token, int *value);
int bounded_token(const char *token, int low, int high, int *value, char *out);
void upper_copy(const char *source, char *dest, int capacity);
void lower_copy(const char *source, char *dest, int capacity);
void set_error(char *out, const char *code);

void store_init(GameState *state);
int store_find(const GameState *state, const char *id);
Target *store_get(GameState *state, const char *id);
void store_add(GameState *state, const char *id, const char *zone, int difficulty, int value);
void store_remove_at(GameState *state, int index);
const char *status_name(const Target *target);

void history_reset(History *history);
void history_push(History *history, const GameState *state);
int history_undo(History *history, GameState *state);

void command_add(GameState *state, History *history, const char *id,
                 const char *zone, int difficulty, int value, char *out);
void command_update(GameState *state, History *history, const char *id,
                    const char *field, const char *raw_value, char *out);
void command_remove(GameState *state, History *history, const char *id, char *out);
void command_strike(GameState *state, History *history, const char *id,
                    int power, int stealth, char *out);

void run_query(const GameState *state, const char *zone, const char *status,
               int min_value, char *out);
int target_priority(const Target *target);
void run_rank(const GameState *state, int limit, char *out);
void stats_line(const GameState *state, char *out);

#endif
