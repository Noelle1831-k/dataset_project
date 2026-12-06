#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_ITEMS 32
#define MAX_HISTORY 64
#define NAME_LEN 17

typedef struct {
    int id;
    char name[NAME_LEN];
    int terrain;
    int power;
    int loyalty;
} Territory;

typedef struct {
    int gold;
    int food;
    int count;
    Territory items[MAX_ITEMS];
} State;

typedef struct {
    int gold;
    int food;
    int count;
    Territory items[MAX_ITEMS];
    State history[MAX_HISTORY];
    int hist_count;
} Store;

int split_line(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, int *output);
int parse_nonneg(const char *text, int *output);
int valid_name(const char *text);
int terrain_id(const char *text);
const char *terrain_name(int terrain);
int score_bonus(int terrain);
int attack_bonus(int terrain);
int defense_bonus(int terrain);
int territory_score(int power, int loyalty, int terrain);
void print_error(const char *code);
void uppercase_text(char *text);

void store_init(Store *store, int gold, int food);
Territory *store_find(Store *store, int id);
int store_add(Store *store, int id, const char *name, int terrain, int power, int loyalty);
int store_remove(Store *store, int id);
int store_count(const Store *store);
void store_snapshot(Store *store, State *state);
void store_restore(Store *store, const State *state);

void history_record(Store *store);
int history_undo(Store *store, int steps);
int history_size(const Store *store);

void mutations_add(Store *store, char **tokens, int count);
void mutations_train(Store *store, char **tokens, int count);
void mutations_attack(Store *store, char **tokens, int count);
void mutations_raze(Store *store, char **tokens, int count);

void query_run(Store *store, char **tokens, int count);
void ranking_run(Store *store, char **tokens, int count);
void analytics_run(Store *store, int count);

#endif
