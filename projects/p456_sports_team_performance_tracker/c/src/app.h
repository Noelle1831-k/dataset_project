#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEAMS 256
#define MAX_GAMES 4096
#define MAX_HISTORY 4096
#define MAX_ID_LEN 16
#define MAX_NAME_LEN 32
#define STAT_MAX 10000
#define POSS_MAX 10000
#define PARSE_LIMIT 100000000LL
#define MAX_TOKENS 16
#define TOKEN_LEN 128
#define LINE_LEN 4096

typedef struct {
    char tid[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    bool active;
} Team;

typedef struct {
    char gid[MAX_ID_LEN + 1];
    char tid[MAX_ID_LEN + 1];
    int goals;
    int assists;
    int shots;
    int poss;
    bool active;
} Game;

typedef struct {
    Team teams[MAX_TEAMS];
    Game games[MAX_GAMES];
    int team_total;
    int game_total;
    int team_count;
    int game_count;
} Store;

typedef enum {
    HIST_TEAM,
    HIST_GAME,
    HIST_UPDATE,
    HIST_DEL
} HistKind;

typedef struct {
    HistKind kind;
    char tid[MAX_ID_LEN + 1];
    char gid[MAX_ID_LEN + 1];
    int goals;
    int assists;
    int shots;
    int poss;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int games;
    int goals;
    int assists;
    int shots;
    int mean_poss;
    int rating;
    char best[MAX_ID_LEN + 1];
} Stats;

typedef struct {
    char tid[MAX_ID_LEN + 1];
    int rating;
    int goals;
    int mean_poss;
} RankRow;

typedef struct {
    int count;
    char tokens[MAX_TOKENS][TOKEN_LEN];
} Tokens;

int parse_line(const char *line, Tokens *out);
bool parse_int(const char *text, long long *value);
bool valid_id(const char *text);
bool valid_name(const char *text);

void store_init(Store *st);
Team *store_find_team(Store *st, const char *tid);
Game *store_find_game(Store *st, const char *gid);
bool store_add_team(Store *st, const char *tid, const char *name);
bool store_add_game(Store *st, const char *gid, const char *tid, int goals, int assists, int shots, int poss);
bool store_remove_game(Store *st, const char *gid);
bool store_remove_team(Store *st, const char *tid);
int store_games_of(Store *st, const char *tid, Game **out, int cap);

bool check_stats(const Tokens *tokens, int start, int values[4], const char **err);
void cmd_team(Store *st, History *hist, const Tokens *tokens);
void cmd_game(Store *st, History *hist, const Tokens *tokens);
void cmd_update(Store *st, History *hist, const Tokens *tokens);
void cmd_del(Store *st, History *hist, const Tokens *tokens);

void history_init(History *hist);
void history_record(History *hist, const HistoryEntry *entry);
void cmd_undo(Store *st, History *hist, const Tokens *tokens);

void sort_by_gid(Game **games, int count);
void cmd_list(Store *st, const Tokens *tokens);

bool rank_before(const RankRow *left, const RankRow *right);
void rank_insert(RankRow *rows, int *count, const RankRow *row);
int build_rows(Store *st, RankRow *rows, int cap);
void cmd_rank(Store *st, const Tokens *tokens);

Stats aggregate(Store *st, const char *tid);
void format_stats(char *buf, size_t cap, const char *tid, const Stats *stats);
const char *compare_verdict(const Stats *left, const Stats *right);
void cmd_stats(Store *st, const Tokens *tokens);

void dispatch(const Tokens *tokens, Store *st, History *hist);

#endif
