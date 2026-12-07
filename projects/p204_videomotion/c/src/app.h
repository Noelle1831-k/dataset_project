#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TIME 1000000
#define MAX_SCORE 10000
#define MAX_ID 1000000000
#define MAX_EVENTS 4096
#define MAX_HISTORY 8192
#define MAX_TOKENS 10

typedef struct {
    int ident;
    int start;
    int end;
    int score;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} Store;

typedef struct {
    int kind;
    int ident;
    Event previous;
    Event next;
} Change;

typedef struct {
    Change changes[MAX_HISTORY];
    int count;
} History;

typedef struct {
    Store *store;
    History *history;
} Mutations;

typedef struct {
    int count;
    int total_duration;
    int coverage;
    int mean_score;
    int median_score;
} Summary;

int event_duration(const Event *event);
void store_init(Store *store);
int store_find_index(const Store *store, int ident);
Event *store_find(Store *store, int ident);
bool store_add(Store *store, const Event *event);
bool store_replace(Store *store, const Event *event);
bool store_remove(Store *store, int ident);
int store_collect(Store *store, Event *out);

void history_init(History *history);
bool history_record_add(History *history, const Event *event);
bool history_record_update(History *history, const Event *before, const Event *after);
bool history_record_delete(History *history, const Event *event);
int history_undo(History *history, Store *store);

void mutations_init(Mutations *mutations, Store *store, History *history);
bool mutations_add(Mutations *mutations, int ident, int start, int end, int score);
bool mutations_update(Mutations *mutations, int ident, int start, int end, int score);
bool mutations_delete(Mutations *mutations, int ident);
int mutations_undo(Mutations *mutations);

int split_line(char *line, char *items[], int max_items);
bool parse_int(const char *text, int low, int high, int *out);
bool parse_event_args(char *items[], int count, Event *event);
void trim_line(char *line);

bool query_overlaps(const Event *event, int low, int high);
int query_range(Store *store, int low, int high, Event *out);
int query_covering_span(const Event *events, int count);

int ranking_top(Store *store, int limit, Event *out);
int ranking_position(Store *store, int ident);

int analytics_median(const int *scores, int count);
void analytics_summarize(Store *store, Summary *summary);

#endif
