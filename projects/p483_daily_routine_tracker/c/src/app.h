#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROUTINES 256
#define MAX_HISTORY 40
#define MAX_TOKENS 16
#define OUT_CAP 8192

typedef struct {
    char rid[17];
    char name[33];
    int duration;
    int priority;
    int energy;
    int ok;
    int skip;
    int streak;
    int total_min;
} Routine;

typedef struct {
    Routine items[MAX_ROUTINES];
    int count;
} Store;

typedef struct {
    Routine items[MAX_ROUTINES];
    int count;
} Snapshot;

typedef struct {
    char label[8];
    Snapshot *snap;
} Frame;

typedef struct {
    Frame frames[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char code[16];
} Error;

int set_error(Error *err, const char *code);
int append_str(char *out, int cap, int *len, const char *text);
int tokenize(char *line, char **tokens, int max);
int need_args(int argc, int count, Error *err);
int parse_int(const char *raw, int low, int high, int *out, Error *err);
int parse_id(const char *raw, char *dst, Error *err);
int parse_name(const char *raw, char *dst, Error *err);
int parse_status(const char *raw, int *out, Error *err);

void store_init(Store *store);
int store_find(Store *store, const char *rid);
int store_get(Store *store, const char *raw, Error *err);
int store_insert(Store *store, const Routine *item, Error *err);
void store_remove(Store *store, int index);
int store_snapshot(Store *store, Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);
int routine_score(const Routine *item);

void history_init(History *history);
int history_record(History *history, Store *store, const char *label);
int history_undo(History *history, Store *store, char *label, int cap);

int cmd_add(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err);
int cmd_update(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err);
int cmd_delete(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err);
int cmd_log(Store *store, History *history, char **argv, int argc, char *out, int cap, Error *err);
int cmd_undo(Store *store, History *history, char *out, int cap, Error *err);

int list_lines(Store *store, char *out, int cap, Error *err);
int cmd_search(Store *store, char **argv, int argc, char *out, int cap, Error *err);

int cmd_top(Store *store, char **argv, int argc, char *out, int cap, Error *err);
int cmd_plan(Store *store, char **argv, int argc, char *out, int cap, Error *err);

int cmd_stats(Store *store, char *out, int cap, Error *err);

#endif
