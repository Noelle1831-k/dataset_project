#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CAP 200
#define MAX_TARGETS 1000000
#define MAX_RANK 200
#define HIT_THRESHOLD 55
#define KILL_BONUS 100
#define MAX_TOKS 17
#define MAX_TOKLEN 24
#define MAX_TARGET_STORE 256
#define MAX_HISTORY 1024
#define MAX_LINES 20000
#define MAX_LINE_LEN 128

typedef struct {
    int count;
    char items[MAX_TOKS][MAX_TOKLEN];
} Toks;

typedef struct {
    int count;
    char items[MAX_LINES][MAX_LINE_LEN];
} Lines;

typedef struct {
    const char *name;
    int acc;
    int dmg;
    int rng;
} Rifle;

typedef struct {
    int id;
    char name[MAX_TOKLEN];
    int dist;
    int priority;
    int hp;
    int max_hp;
    int shots;
    int hits;
    int score;
} Target;

typedef struct {
    int kind;
    int id;
    int hp;
    int shots;
    int hits;
    int score;
    int gscore;
    int gshots;
    int ghits;
} HistoryRec;

typedef struct {
    bool ready;
    char mission[MAX_TOKLEN];
    int capacity;
    int base_xp;
    int shots;
    int hits;
    int score;
    int target_count;
    Target targets[MAX_TARGET_STORE];
    int hist_count;
    HistoryRec history[MAX_HISTORY];
} Game;

extern const Rifle RIFLES[4];
extern const int RIFLE_COUNT;

void split_tokens(const char *line, Toks *out);
bool parse_int(const char *text, int *value);
bool in_range(int value, int lo, int hi);
bool parse_name(const char *text);
void upper_word(const char *src, char *dst);

void game_init(Game *game);
int rifle_index(const char *name);
Target *find_target(Game *game, int id);
bool add_target(Game *game, const Target *target);
bool remove_target(Game *game, int id);
int alive_count(const Game *game);
int killed_count(const Game *game);
bool is_full(const Game *game);

void lines_init(Lines *lines);
void lines_add(Lines *lines, const char *fmt, ...);
void lines_err(Lines *lines, const char *code);

void cmd_init(Game *game, const Toks *toks, Lines *out);
void cmd_spawn(Game *game, const Toks *toks, Lines *out);
int shot_score(int dist, int priority, int acc, int rng, int wind);
void cmd_shot(Game *game, const Toks *toks, Lines *out);

void push_spawn(Game *game, int id);
void push_shot(Game *game, const Target *target);
void cmd_undo(Game *game, const Toks *toks, Lines *out);

void cmd_query(Game *game, const Toks *toks, Lines *out);
void cmd_status(Game *game, const Toks *toks, Lines *out);

void cmd_rank(Game *game, const Toks *toks, Lines *out);

int hit_rate_bp(int hits, int shots);
int median_score(const int *scores, int count);
int best_target(const Game *game);
void build_stats(const Game *game, Lines *out);
void cmd_stats(Game *game, const Toks *toks, Lines *out);

#endif
