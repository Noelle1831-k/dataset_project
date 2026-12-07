#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEROES 256
#define MAX_HISTORY 512
#define MAX_TOKEN 16
#define MAX_TOKENS 64
#define OUTPUT_CAP 65536

typedef struct Hero {
    char id[MAX_TOKEN + 1];
    char name[MAX_TOKEN + 1];
    long long power;
    long long energy;
    long long wins;
    long long losses;
    long long score;
    long long streak;
    int active;
} Hero;

typedef struct Store {
    Hero heroes[MAX_HEROES];
    int count;
    long long epoch;
} Store;

typedef struct Snapshot {
    Hero heroes[MAX_HEROES];
    int count;
} Snapshot;

typedef struct History {
    Snapshot *items;
    int depth;
    int capacity;
} History;

typedef struct ParseResult {
    long long value;
    char code[8];
} ParseResult;

Hero make_hero(const char *id, const char *name, long long power, long long energy);
void store_init(Store *store);
void store_reset(Store *store);
void store_snapshot(const Store *store, Snapshot *snapshot);
void store_restore(Store *store, const Snapshot *snapshot);
Hero *store_get(Store *store, const char *id);
int store_add(Store *store, const Hero *hero);
int store_active(Store *store, Hero **out, int capacity);
int store_count(const Store *store);

void history_init(History *history);
void history_clear(History *history);
int history_depth(const History *history);
void history_record(History *history, const Store *store);
int history_undo(History *history, Store *store, int steps);
void history_free(History *history);

int tokenize(char *line, char **tokens, int max_tokens);
int valid_token(const char *text);
int parse_int(const char *text, long long *value);
ParseResult parse_bounded(const char *text, long long low, long long high);
int result_ok(ParseResult result);
void appendf(char *output, size_t capacity, const char *format, ...);
void uppercase(char *text);

void cmd_add(Store *store, History *history, char **tokens, int count,
             char *output, size_t capacity);
void cmd_train(Store *store, History *history, char **tokens, int count,
               char *output, size_t capacity);
void cmd_fight(Store *store, History *history, char **tokens, int count,
               char *output, size_t capacity);

void report_hero(Store *store, char **tokens, int count,
                 char *output, size_t capacity);
void report_range(Store *store, char **tokens, int count,
                  char *output, size_t capacity);
void report_find(Store *store, char **tokens, int count,
                 char *output, size_t capacity);

int compare_heroes(const void *left, const void *right);
int collect_ranked(Store *store, Hero **output, int capacity);
void report_top(Store *store, char **tokens, int count,
                char *output, size_t capacity);
Hero *best_hero(Store *store);

int active_count(Store *store);
long long score_total(Store *store);
void report_stats(Store *store, char *output, size_t capacity);

void report_command(Store *store, char **tokens, int count,
                    char *output, size_t capacity);
void undo_command(Store *store, History *history, char **tokens, int count,
                  char *output, size_t capacity);
void dispatch(Store *store, History *history, char **tokens, int count,
              char *output, size_t capacity);
int run(void);

#endif
