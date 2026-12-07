#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_CLASSES 15
#define MAX_HISTORY 2048

typedef struct {
    char id[MAX_ID + 1];
    char role[8];
    int power;
    int cost;
    int synergy;
} ClassRec;

typedef struct {
    ClassRec items[MAX_CLASSES];
    int count;
} Store;

typedef struct {
    char action[16];
    char id[MAX_ID + 1];
    ClassRec snapshot;
    int has_snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, int low, int high, int *out);
int valid_id(const char *text);
int valid_role(const char *text);

ClassRec *store_get(Store *store, const char *id);
int store_put(Store *store, const ClassRec *rec);
int store_remove(Store *store, const char *id);

int history_push(History *history, const char *action, const ClassRec *rec, int has_snapshot);
int history_pop(History *history, HistoryEntry *out);
void handle_undo(Store *store, History *history, char *out, int cap);

void handle_class(Store *store, History *history, int argc, char **argv, char *out, int cap);
void handle_remove(Store *store, History *history, int argc, char **argv, char *out, int cap);
int mutate(Store *store, History *history, int argc, char **argv, char *out, int cap);

void list_records(const Store *store, int argc, char **argv, char *out, int cap);

int rating(const ClassRec *rec);
int role_bonus(int distinct);
void top_records(const Store *store, int argc, char **argv, char *out, int cap);
void best_party(const Store *store, int argc, char **argv, char *out, int cap);

void collect_totals(const Store *store, long long *power, long long *cost, long long *synergy);
long long average_power(long long total, int count);
int best_index(const Store *store);
void stats_line(const Store *store, char *out, int cap);

#endif
