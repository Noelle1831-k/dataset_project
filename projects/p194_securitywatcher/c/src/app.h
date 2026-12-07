#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_CAP 17
#define KIND_CAP 8
#define NAME_CAP 33
#define STATUS_CAP 12
#define CMD_CAP 16
#define ARG_CAP 64
#define MAX_ARGS 8
#define OUT_MAX 640
#define OUT_CAP 160

typedef struct {
    char id[ID_CAP];
    char kind[KIND_CAP];
    int risk;
    int obs;
    char status[STATUS_CAP];
    char name[NAME_CAP];
} Item;

typedef struct {
    int open_count;
    int quarantined_count;
    int removed_count;
} Tally;

typedef struct {
    Item **items;
    int count;
    int capacity;
} Store;

typedef struct {
    char id[ID_CAP];
    char status[STATUS_CAP];
} PurgeEntry;

typedef struct {
    char action[CMD_CAP];
    char id[ID_CAP];
    int risk;
    int obs;
    char status[STATUS_CAP];
    PurgeEntry *touched;
    int touched_count;
} Record;

typedef struct {
    Record **records;
    int count;
    int capacity;
} History;

typedef struct {
    char cmd[CMD_CAP];
    char args[MAX_ARGS][ARG_CAP];
    int argc;
} Tokens;

typedef struct {
    char lines[OUT_MAX][OUT_CAP];
    int count;
} OutBuf;

int tokenize_line(const char *line, Tokens *out);
bool valid_id(const char *token);
bool valid_kind(const char *token);
bool valid_name(const char *token);
bool parse_int(const char *token, long *out);
bool parse_bounded(const char *token, int low, int high, int *out);
void out_push(OutBuf *buf, const char *text);

void store_init(Store *store);
void store_free(Store *store);
Item *store_find(Store *store, const char *id);
Item *store_insert(Store *store, const char *id, const char *kind, int risk,
                   const char *name);
bool store_erase(Store *store, const char *id);
int store_count(Store *store);
int store_collect(Store *store, const char *status, Item **out, int cap);
int store_active(Store *store, Item **out, int cap);
void store_counts(Store *store, Tally *tally);

void history_init(History *history);
void history_free(History *history);
void history_push_add(History *history, const char *id);
void history_push_item(History *history, const char *action, const Item *item);
void history_push_purge(History *history, Item **rows, int count);
const char *history_undo(Store *store, History *history);

void do_add(Store *store, History *history, char **args, int argc, OutBuf *out);
void do_observe(Store *store, History *history, char **args, int argc,
                OutBuf *out);
void do_quarantine(Store *store, History *history, char **args, int argc,
                   OutBuf *out);
void do_purge(Store *store, History *history, char **args, int argc,
              OutBuf *out);

void do_list(Store *store, char **args, int argc, OutBuf *out);
void do_top(Store *store, char **args, int argc, OutBuf *out);
void do_health(Store *store, char **args, int argc, OutBuf *out);

void dispatch(Store *store, History *history, const Tokens *tokens,
              OutBuf *out);
int main(void);

#endif
