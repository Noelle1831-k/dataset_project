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

#define MAX_TOKEN 64
#define MAX_ID 100000
#define MAX_SCORE 1000
#define MAX_RECORDS 4096
#define MAX_HISTORY 5000
#define MAX_LIMIT 4096
#define MAX_WORD 512
#define MAX_ARGS 10

typedef struct {
    int id;
    char name[MAX_TOKEN + 1];
    char city[MAX_TOKEN + 1];
    int score;
} Record;

typedef struct {
    Record rows[MAX_RECORDS];
    int count;
} Store;

typedef enum {
    ACTION_CREATE = 0,
    ACTION_UPDATE = 1,
    ACTION_DELETE = 2
} ActionKind;

typedef struct {
    ActionKind kind;
    Record snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    bool valid;
    char command[16];
    int argc;
    char args[MAX_ARGS][MAX_WORD];
} ParsedCommand;

int split_line(const char *line, char tokens[][MAX_WORD], int max_tokens);
bool parse_integer(const char *text, long long *out);
bool parse_id(const char *text, int *out);
bool parse_score(const char *text, int *out);
bool validate_text(const char *text, char *out);
bool valid_field(const char *field);
void parse_command(char tokens[][MAX_WORD], int count, ParsedCommand *parsed);

void store_init(Store *store);
int store_count(const Store *store);
bool store_get(const Store *store, int id, Record *out);
bool store_insert(Store *store, const Record *record);
bool store_remove(Store *store, int id, Record *out);
bool store_replace(Store *store, const Record *record);
int store_all(const Store *store, Record *out);

void history_init(History *history);
void history_record(History *history, ActionKind kind, const Record *snapshot);
bool history_undo(History *history, Store *store, HistoryEntry *entry);

const char *create_row(Store *store, History *history, char args[][MAX_WORD], char *msg);
const char *update_row(Store *store, History *history, char args[][MAX_WORD], char *msg);
const char *delete_row(Store *store, History *history, char args[][MAX_WORD], char *msg);
const char *apply_undo(Store *store, History *history, char *msg);

bool score_match(int score, const char *op, const char *raw);
bool text_match(const char *value, const char *op, const char *target);
int run_query(const Store *store, const char *field, const char *op,
    const char *target, Record *out);

int compare_rank(const void *left, const void *right);
int rank_rows(const Store *store, int limit, Record *out);
bool parse_limit(const char *text, int *out);

int lower_median(const int *values, int count);
void print_profile(const Store *store);

#endif
