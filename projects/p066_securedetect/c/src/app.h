#ifndef SECUREDETECT_APP_H
#define SECUREDETECT_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STORE_CAPACITY 500
#define ID_LEN 64
#define TYPE_LEN 32
#define SRC_LEN 64
#define STATUS_LEN 16
#define TOKEN_LEN 64
#define TOKEN_MAX 8

typedef struct {
    char aid[ID_LEN];
    char atype[TYPE_LEN];
    int severity;
    char src[SRC_LEN];
    int score;
    char status[STATUS_LEN];
} Alert;

typedef struct {
    Alert items[STORE_CAPACITY];
    int count;
} Store;

typedef struct {
    char action[STATUS_LEN];
    char aid[ID_LEN];
} Event;

typedef struct {
    char action[STATUS_LEN];
    char aid[ID_LEN];
    int old_severity;
    int old_score;
    Alert saved;
    bool has_saved;
} HistoryEntry;

typedef struct {
    HistoryEntry *actions;
    int depth;
    int capacity;
    Event *events;
    int event_count;
    int event_capacity;
} History;

bool tokenize(const char *line, char tokens[][TOKEN_LEN], int *count);
bool parse_int(const char *tok, int *value);
bool valid_id(const char *tok);
bool valid_type(const char *tok);
bool severity_in_range(int value);
bool score_in_range(int value);

int store_find(const Store *store, const char *aid);
bool store_put(Store *store, const Alert *alert);
bool store_remove_at(Store *store, int index);
bool store_is_full(const Store *store);
int store_sorted(const Store *store, Alert *out);
int store_active(const Store *store, Alert *out);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const char *action, const char *aid,
                    const Alert *saved, int old_severity, int old_score);
bool history_undo(History *history, Store *store, char *action, char *aid);
void history_log(const History *history);

void format_alert(const Alert *alert, char *out, size_t size);
void print_alert(const Alert *alert);
void apply_show(Store *store, char **args, int argc);
void apply_query(Store *store, char **args, int argc);
void apply_top(Store *store, char **args, int argc);
void stats_line(const Store *store, char *out, size_t size);

void apply_add(Store *store, History *history, char **args, int argc);
void apply_update(Store *store, History *history, char **args, int argc);
void apply_mitigate(Store *store, History *history, char **args, int argc);
void apply_delete(Store *store, History *history, char **args, int argc);

void dispatch(Store *store, History *history, char tokens[][TOKEN_LEN],
              int count);
void run(void);

#endif
