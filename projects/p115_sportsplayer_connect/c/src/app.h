#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX_LEN 12
#define SPORT_MAX_LEN 8
#define CLOCK_MAX 1440
#define SKILL_LOW 1
#define SKILL_HIGH 10
#define MAX_PLAYERS 200
#define MAX_SESSIONS 400
#define HISTORY_LIMIT 600
#define FIND_MIN 1
#define FIND_MAX 10
#define INT_CAP 100000000
#define TOKEN_MAX 64
#define TOKEN_COUNT 16
#define REPLY_MAX 512

#define KIND_ADD 1
#define KIND_UPDATE 2
#define KIND_DEL 3
#define KIND_BOOK 4

#define FIELD_NONE 0
#define FIELD_SKILL 1
#define FIELD_SPORT 2
#define FIELD_WINDOW 3

typedef struct {
    char pid[ID_MAX_LEN + 1];
    char sport[SPORT_MAX_LEN + 1];
    int skill;
    int start;
    int end;
    int games;
    int used;
} Player;

typedef struct {
    int sid;
    char first[ID_MAX_LEN + 1];
    char second[ID_MAX_LEN + 1];
    int start;
    int end;
    int used;
} Session;

typedef struct {
    Player players[MAX_PLAYERS];
    Session sessions[MAX_SESSIONS];
    int next_sid;
} Store;

typedef struct {
    int kind;
    char pid[ID_MAX_LEN + 1];
    char other[ID_MAX_LEN + 1];
    int field;
    int old_int;
    char old_str[SPORT_MAX_LEN + 1];
    int old_start;
    int old_end;
    int sid;
} Entry;

typedef struct {
    Entry entries[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    bool ok;
    int start;
    int end;
    const char *error;
} WindowCheck;

typedef struct {
    char pid[ID_MAX_LEN + 1];
    int overlap;
    int gap;
    int score;
} Row;

int split_tokens(const char *line, char tokens[][TOKEN_MAX]);
bool is_blank(const char *line);
bool is_comment(const char *line);
bool parse_int(const char *text, int *out);
bool in_range(int value, int low, int high);
bool valid_id(const char *text);
bool valid_sport(const char *text);
void normalize_sport(const char *text, char *out);
void copy_lower(const char *text, char *out);
void copy_upper(const char *text, char *out);

void store_init(Store *store);
Player *store_find(Store *store, const char *pid);
int store_open_slot(const Store *store);
Player *store_add_player(Store *store, const char *pid, const char *sport,
                         int skill, int start, int end);
int store_remove_player(Store *store, const char *pid);
int store_add_session(Store *store, const char *first, const char *second,
                      int start, int end);
int store_remove_session(Store *store, int sid);
int store_player_count(const Store *store);
int store_session_count(const Store *store);
int store_session_minutes(const Store *store);

void history_init(History *history);
void history_push(History *history, const Entry *entry);
const char *history_undo(History *history, Store *store);

WindowCheck window_from(char tokens[][TOKEN_MAX], int at);
void apply_add(Store *store, History *history, char tokens[][TOKEN_MAX],
               int count, char *out);
void apply_update(Store *store, History *history, char tokens[][TOKEN_MAX],
                  int count, char *out);
void apply_delete(Store *store, History *history, char tokens[][TOKEN_MAX],
                  int count, char *out);
void apply_book(Store *store, History *history, char tokens[][TOKEN_MAX],
                int count, char *out);

int overlap_of(const Player *first, const Player *second);
int skill_gap(const Player *first, const Player *second);
int build_candidates(const Store *store, const Player *target, Row *rows);
int compatible_pair_count(const Store *store);
int players_with_games(const Store *store);

int score_of(int overlap, int gap);
int row_before(const Row *first, const Row *second);
void sort_rows(Row *rows, int count);
int take_top(const Row *rows, int count, int limit, Row *out);

int skill_mean(const Store *store);
int skill_median(const Store *store);
const char *top_sport(const Store *store, int *out_count);
void stats_lines(const Store *store, char *out);
void find_lines(const Row *rows, int count, char *out);

void run_find(Store *store, char tokens[][TOKEN_MAX], int count, char *out);
bool dispatch(Store *store, History *history, char tokens[][TOKEN_MAX],
              int count, char *reply);

#endif
