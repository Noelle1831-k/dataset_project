#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_MAX 64
#define MAX_ARGS 12

typedef struct {
    int id;
    char name[32];
    int score;
    char city[32];
    int active;
} Record;

typedef struct {
    Record *items;
    size_t len;
    size_t cap;
} RecordVec;

typedef struct {
    RecordVec records;
} Store;

typedef struct {
    RecordVec *snapshots;
    size_t len;
    size_t cap;
} History;

void split_line(const char *line, char command[TOKEN_MAX], char args[][TOKEN_MAX], int *argc);
bool parse_integer(const char *text, long long *value);
bool is_word(const char *text);
bool parse_id(const char *text, int *value);
bool parse_score(const char *text, int *value);
bool parse_active(const char *text, int *value);
bool parse_pct(const char *text, int *value);

void store_init(Store *store);
void store_free(Store *store);
Record *store_find(Store *store, int id);
bool store_add(Store *store, const Record *record);
bool store_remove(Store *store, int id);
void store_collect(const Store *store, RecordVec *out);
void store_snapshot(const Store *store, RecordVec *out);
void store_restore(Store *store, const RecordVec *snapshot);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const Store *store);
bool history_can_undo(const History *history);
bool history_undo(History *history, Store *store);

void add_record(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap);
void update_record(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap);
void delete_record(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap);
void format_data(Store *store, History *history, char args[][TOKEN_MAX], int argc, char *out, size_t cap);

void query_records(const Store *store, char args[][TOKEN_MAX], int argc, FILE *out);
void rank_records(const Store *store, char args[][TOKEN_MAX], int argc, FILE *out);
void stats_report(const Store *store, FILE *out);

#endif
