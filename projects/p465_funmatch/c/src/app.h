#ifndef FUNMATCH_APP_H
#define FUNMATCH_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_GAMES 200
#define MAX_CARDS 64
#define MAX_HISTORY 32
#define RANK_LIMIT 100
#define INT_LIMIT 1000000
#define MAX_ID 20
#define MAX_THEME 16
#define MAX_SYMBOL 24
#define MAX_TOKENS 16

typedef struct {
    int state[MAX_CARDS];
    long long score;
    int moves;
    int matches;
    int streak;
    int best;
    int pending;
    char status[8];
} Snapshot;

typedef struct {
    char id[MAX_ID];
    char theme[MAX_THEME];
    int rows;
    int cols;
    int count;
    char cards[MAX_CARDS][MAX_SYMBOL];
    int state[MAX_CARDS];
    long long score;
    int moves;
    int matches;
    int streak;
    int best;
    int pending;
    char status[8];
    Snapshot history[MAX_HISTORY];
    int history_count;
} Game;

typedef struct {
    Game games[MAX_GAMES];
    int count;
} GameStore;

void trim_line(char *line);
int tokenize_line(char *line, char *tokens[], int max_tokens);
int parse_int(const char *text, int *value);
int valid_id(const char *text);
int arity_ok(int count, int low, int high);
int parse_index(const char *text, int limit);
void upper_text(char *text);
void copy_lower(char *dest, size_t cap, const char *src);

int theme_exists(const char *theme);
int valid_dims(int rows, int cols);
long long seed_for(const char *gid, const char *theme, int count);
void build_deck(const char *theme, int count, char cards[][MAX_SYMBOL]);
void shuffle_deck(char cards[][MAX_SYMBOL], int count, long long seed);
void init_game(Game *game, const char *gid, const char *theme, int rows, int cols);
int find_index(GameStore *store, const char *gid);
Game *find_game(GameStore *store, const char *gid);
void remove_game(GameStore *store, int index);

void print_err(const char *code);
void cmd_create(GameStore *store, int argc, char **argv);
void cmd_flip(GameStore *store, int argc, char **argv);
void cmd_undo(GameStore *store, int argc, char **argv);
void cmd_remove(GameStore *store, int argc, char **argv);

void take_snapshot(const Game *game, Snapshot *snap);
void push_history(Game *game);
int restore_history(Game *game);

void cmd_list(GameStore *store, int argc, char **argv);

void cmd_rank(GameStore *store, int argc, char **argv);

int accuracy_bp(int matches, int moves);
int pairs_left(const Game *game);
void print_stats(const Game *game);
void cmd_stats(GameStore *store, int argc, char **argv);

#endif
