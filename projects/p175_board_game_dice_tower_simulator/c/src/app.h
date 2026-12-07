#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TIERS 8
#define MAX_PLAYERS 64
#define MAX_DEPTH 256
#define MAX_TOKENS 64
#define OUT_CAP 65536

#define ERR_UNKNOWN "ERR UNKNOWN_CMD"
#define ERR_ARGS "ERR ARGS"
#define ERR_NUM "ERR NUM"
#define ERR_NOT_FOUND "ERR NOT_FOUND"
#define ERR_NO_INIT "ERR NO_INIT"
#define ERR_EMPTY "ERR EMPTY"
#define ERR_CAP "ERR CAP"
#define ERR_DUP "ERR DUP"
#define ERR_FUNDS "ERR FUNDS"
#define ERR_NOTOWER "ERR NOTOWER"

typedef struct {
    int pid;
    char name[32];
    long long tokens;
    long long score;
    int rolls;
} Player;

typedef struct {
    int pid;
    int d1;
    int d2;
    long long gain;
} RollRecord;

typedef struct {
    long long seed;
    int tiers[MAX_TIERS];
    int tier_count;
    Player players[MAX_PLAYERS];
    int player_count;
    RollRecord *rolls;
    int roll_count;
    int roll_cap;
} Game;

typedef struct {
    long long seed;
    int tiers[MAX_TIERS];
    int tier_count;
    Player players[MAX_PLAYERS];
    int player_count;
    int roll_count;
} Snapshot;

typedef struct {
    Snapshot frames[MAX_DEPTH];
    int count;
} History;

/* parser.c */
int app_tokenize(char *line, char **tokens, int max_tokens);
bool app_is_blank(const char *line);
bool app_parse_ll(const char *text, long long *value);
bool app_require_range(const char *text, long long low, long long high, long long *value);
bool app_parse_name(const char *text, char *out, size_t cap);
void app_upper_copy(const char *src, char *out, size_t cap);

/* store.c */
bool game_init(Game *game, long long seed);
void game_free(Game *game);
Player *game_find(Game *game, int pid);
Player *game_add_player(Game *game, int pid, const char *name);
int game_add_tier(Game *game, int value);
long long game_tier_sum(const Game *game);
bool game_capacity_ok(const Game *game);
bool game_record_roll(Game *game, int pid, int d1, int d2, long long gain);
int game_next_die(Game *game);
void game_snapshot(const Game *game, Snapshot *out);
void game_restore(Game *game, const Snapshot *snap);

/* mutations.c */
void cmd_tier(Game *game, History *hist, char **args, int argc, char *out);
void cmd_add(Game *game, History *hist, char **args, int argc, char *out);
void cmd_roll(Game *game, History *hist, char **args, int argc, char *out);
void cmd_step(Game *game, History *hist, char **args, int argc, char *out);
long long total_score(const Game *game);

/* history.c */
void hist_clear(History *hist);
int hist_push(History *hist, const Game *game);
int hist_depth(const History *hist);
void cmd_undo(History *hist, Game *game, char *out);

/* query.c */
void cmd_query(const Game *game, char **args, int argc, char *out);
int filter_by_score(const Player *players, int count, long long minimum, Player *out, int cap);
void tier_report(const Game *game, char *out, size_t cap);
void cmd_state(const Game *game, const History *hist, char *out);

/* ranking.c */
bool better(const Player *a, const Player *b);
int rank_players(const Player *players, int count, Player *out);
int top_k(const Player *players, int count, int k, Player *out);
void cmd_rank(const Game *game, char **args, int argc, char *out);

/* analytics.c */
long long mean_score(long long total, int count);
long long median_score(const Player *players, int count);
void score_extremes(const Player *players, int count, long long *high, long long *low);
void cmd_stats(const Game *game, char *out);

#endif
