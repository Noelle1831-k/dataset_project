#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GAMES 4096
#define TEAM_MAX 30
#define TEAM_LEN 32
#define MAX_TOKENS 12
#define SCRATCH_LEN 512

typedef struct Game {
    int gid;
    char team[TEAM_LEN];
    long long goals;
    long long assists;
    long long shots;
    long long possession;
} Game;

typedef struct Store {
    Game *items;
    int count;
    int capacity;
} Store;

typedef struct Entry {
    char kind[8];
    Game before;
    long long extra;
} Entry;

typedef struct History {
    Entry *entries;
    int count;
    int capacity;
    int limit;
} History;

typedef struct App {
    Store store;
    History history;
} App;

long long game_points(const Game *game);
void game_copy(Game *dst, const Game *src);

void store_init(Store *store, int capacity);
void store_free(Store *store);
Game *store_find(Store *store, int gid);
int store_index(Store *store, int gid);
int store_insert(Store *store, const Game *game);
int store_remove(Store *store, int gid, Game *out);
int store_replace(Store *store, const Game *game);
int store_size(const Store *store);

int tokenize(const char *line, char *scratch, char **tokens, int max);
int parse_int(const char *text, long long *out);
int parse_positive(const char *text, int *out);
int parse_nonneg(const char *text, long long *out);
int parse_percent(const char *text, long long *out);
int parse_team(const char *text, char *out);
int is_field(const char *name);
int is_mutation(const char *name);
int is_command(const char *name);

int mut_add(Store *store, char **argv, int argc, Entry *out, const char **err);
int mut_update(Store *store, char **argv, int argc, Entry *out, const char **err);
int mut_delete(Store *store, char **argv, int argc, Entry *out, const char **err);
int mut_goal(Store *store, char **argv, int argc, Entry *out, const char **err);
int apply_add(Store *store, const Game *game);
int apply_goal(Store *store, const Game *game, long long amount);

void history_init(History *history, int limit);
void history_free(History *history);
void history_record(App *app, const Entry *entry);
int history_rollback(App *app, int *gid_out, const char **err);
int history_replay(App *app, const Entry *entries, int count);

int query_filter_min_goals(Store *store, long long floor, Game **rows_out);
int query_filter_team(Store *store, const char *team, Game **rows_out);
int query_filter_range(Store *store, int low, int high, Game **rows_out);
long long query_total_goals(Store *store, const char *team);

int rank_compare(const Game *left, const Game *right);
void rank_sort(Game *rows, int count);
int rank_top(Game *rows, int count, int k);
char *rank_leader(Store *store, char *out, int cap);

long long analytics_mean(long long total, long long count);
long long analytics_median(const Game *rows, int count);
char *analytics_best_team(const Game *rows, int count, char *out, int cap);
char *analytics_format_stats(const Game *rows, int count, const char *label,
                             int scoped, char *out, int cap);
char *analytics_format_rank(int pos, const Game *game, char *out, int cap);
char *analytics_format_game(const Game *game, char *out, int cap);
long long analytics_improvement(const Game *rows, int count);

#endif
