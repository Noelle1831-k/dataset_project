#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 1000
#define MAX_TOKENS 32
#define MAX_LINE 1024
#define PLAYER_NAME_SIZE 25
#define KIND_ADD 0
#define KIND_RECORD 1

typedef struct {
    int pid;
    char name[PLAYER_NAME_SIZE];
    int skill;
    int form;
    int exp;
    int strategy;
    int games;
    int residual;
    int actual_sum;
} Player;

typedef struct {
    int capacity;
    int initialized;
    int count;
    Player *players;
} Store;

typedef struct {
    int kind;
    int pid;
    int has_snap;
    Player snap;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int room;
} History;

typedef struct {
    int ok;
    const char *code;
    Player player;
} MutationResult;

typedef struct {
    int ok;
    const char *code;
    int games;
    int bias;
    int score;
} RecordResult;

typedef struct {
    int ok;
    const char *kind;
    int pid;
} UndoResult;

typedef struct {
    Player player;
    int score;
} Scored;

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, int low, int high, int *out);
int parse_id(const char *text, int *out);
int parse_name(const char *text, char *out, size_t size);
int trunc_div(int num, int den);
int clamp_int(int value, int low, int high);
int game_base(const char *gtype);
int strategy_bonus(int strategy);
int strategy_code(const char *text);
const char *strategy_name(int strategy);
int is_game_type(const char *value);
int is_strategy(const char *value);

void store_init(Store *store);
int store_reset(Store *store, int capacity);
void store_free(Store *store);
int find_index(const Store *store, int pid);
Player *find_player(Store *store, int pid);
int has_player(const Store *store, int pid);
int ensure_capacity(const Store *store);
void snapshot_player(Player *out, const Player *player);
void restore_player(Store *store, int index, const Player *snapshot);
int remove_player(Store *store, int pid);
int total_games(const Store *store);
int total_actual(const Store *store);
int player_count(const Store *store);

void history_init(History *history);
void history_clear(History *history);
int push_add(History *history, int pid);
int push_record(History *history, int pid, const Player *snapshot);
int history_depth(const History *history);
HistoryEntry *peek_entry(History *history);
int drop_entry(History *history);
void history_free(History *history);
UndoResult perform_undo(Store *store, History *history);

int valid_profile(int skill, int form, int exp, int strategy);
MutationResult add_player(Store *store, int pid, const char *name, int skill,
                          int form, int exp, int strategy);
RecordResult record_result(Store *store, int pid, const char *gtype, int actual);
int duplicate_selection(const int *ids, int count);

int matches_skill(const Player *player, int low, int high);
void sort_by_pid(Player *players, int count);
int find_players(const Store *store, int low, int high, Player *out, int max_out);
void format_player_line(const Player *player, char *buffer, size_t size);
void print_matches(const Player *hits, int count);

int weighted_value(const Player *player);
int bias_of(const Player *player);
int predict_score(const Player *player, const char *gtype, int count);
int rank_players(const Player *players, int count_players, const char *gtype,
                 int count, Scored *out);
void print_ranking(const Scored *scored, int count, const char *gtype);
int best_player(const Store *store, const char *gtype);

int average_skill(const Store *store);
int median_skill(const Store *store);
int average_actual(const Store *store);
int outlier_player(const Store *store);
int predicted_total(const Store *store, const char *gtype);
void print_stats(const Store *store);

#endif
