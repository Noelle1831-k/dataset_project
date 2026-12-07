#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD 24
#define MAX_SPORT 16
#define MAX_TOKENS 18
#define MAX_LINE 4096
#define MAX_ATHLETES 50000
#define MAX_RECORDS 50000
#define MAX_OUTPUT 262144

typedef struct {
    char ath_id[MAX_WORD + 1];
    char name[MAX_WORD + 1];
    char sport[MAX_SPORT + 1];
} Athlete;

typedef struct {
    int rid;
    char ath_id[MAX_WORD + 1];
    int goals;
    int assists;
    int minutes;
    int shots;
} Record;

typedef struct {
    char kind[8];
    char ath_id[MAX_WORD + 1];
    int rid;
    int prev_goals;
    int prev_assists;
    int prev_minutes;
    int prev_shots;
    Record snap;
} UndoAction;

typedef struct {
    char sport[MAX_SPORT + 1];
    int capacity;
    bool initialized;
    Athlete athletes[MAX_ATHLETES];
    int athlete_count;
    Record records[MAX_RECORDS];
    int record_count;
    int order[MAX_RECORDS];
    int order_count;
    UndoAction *history;
    int history_count;
    int history_capacity;
} Store;

typedef struct {
    char ath_id[MAX_WORD + 1];
    char name[MAX_WORD + 1];
    long long total;
    int goals;
    int records;
} Summary;

typedef struct {
    int records;
    long long total;
    int mean;
    int median;
    int max_value;
    int min_value;
    int elite;
} Stats;

void copy_text(char *dest, size_t cap, const char *source);
int tokenize_line(char *line, char *tokens[], int max_tokens);
bool is_word(const char *text, int max_len);
bool parse_integer(const char *text, long long *value);
bool parse_id(const char *text, int *value);
void command_of(const char *token, char *out, size_t cap);

void store_init(Store *store);
void store_reset(Store *store, const char *sport, int capacity);
Athlete *store_find_athlete(Store *store, const char *ath_id);
Record *store_find_record(Store *store, int rid);
void store_attach_record(Store *store, const Record *record);
void store_detach_record(Store *store, int rid);
int store_roster_size(const Store *store);
int store_record_size(const Store *store);

void init_session(Store *store, char *tokens[], int count, char *out, size_t cap);
void add_athlete(Store *store, char *tokens[], int count, char *out, size_t cap);
void add_record(Store *store, char *tokens[], int count, char *out, size_t cap);
void edit_record(Store *store, char *tokens[], int count, char *out, size_t cap);
void delete_record(Store *store, char *tokens[], int count, char *out, size_t cap);

void history_push(Store *store, const UndoAction *action);
void history_undo(Store *store, char *out, size_t cap);
void history_free(Store *store);

void athlete_summary(Store *store, const Athlete *athlete, Summary *row);
int query_candidates(Store *store, long long min_total, Summary *rows, int max_rows);
int query_records(Store *store, Record *records, int max_records);

int top_rows(Store *store, long long min_total, int limit, Summary *rows, int max_rows);
void format_top(const Summary *rows, int count, char *out, size_t cap);

int bonus_of(int goals, int shots);
int penalty_of(int minutes);
int score_of(int goals, int assists, int minutes, int shots);
const char *tier_of(int score);
void stats_of(const Record *records, int count, Stats *stats);
void format_stats(int athletes, const Stats *stats, char *out, size_t cap);

void handle_line(Store *store, char *line, char *out, size_t cap);
int run(void);

#endif
