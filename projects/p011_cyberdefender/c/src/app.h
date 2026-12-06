#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 400
#define MAX_TAGS 8
#define MAX_ID 33
#define MAX_TAG 17
#define HIST_CAP 32
#define MAX_TOKENS 10

typedef struct {
    char eid[MAX_ID];
    char src[MAX_ID];
    int sev;
    int conf;
    int count;
    int tag_n;
    char tags[MAX_TAGS][MAX_TAG];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int n;
    int limit;
} Store;

typedef struct {
    Event *events;
    int n;
} Snapshot;

typedef struct {
    Snapshot items[HIST_CAP];
    int n;
} History;

typedef struct {
    Store store;
    History history;
} App;

typedef struct {
    int score;
    char eid[MAX_ID];
} RankRow;

typedef struct {
    int n;
    int avg;
    int high;
    int low;
    int uniq;
} Stats;

int tokenize(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, int *out);
int parse_range(const char *text, int low, int high, int *out);
int valid_id(const char *text);
int valid_tag(const char *text);
int parse_sev_conf(const char *sev_text, const char *conf_text, int *sev, int *conf);

void store_init(Store *store);
Event *store_get(Store *store, const char *eid);
void store_add(Store *store, const Event *ev);
int store_remove(Store *store, const char *eid);
int store_total(const Store *store);

void history_init(History *history);
int history_has(const History *history);
int history_push(History *history, const Store *store);
int history_pop(History *history, Store *store);

int query_collect(Store *store, Event **out, int max_events);
int query_by_severity(Store *store, Event **out, int max_events, int min_sev);
int query_by_source(Store *store, Event **out, int max_events, const char *src);
int query_source_names(Event **events, int n, char names[][MAX_ID], int max_names);

int base_weight(int sev);
int src_counts(Event **events, int n, char names[][MAX_ID], int *counts, int max_names);
int risk_hundredths(const Event *ev, char names[][MAX_ID], int *counts, int uniq);
const char *level_of(int score);
void fmt_hundredths(int score, char *buf, int cap);
Stats aggregate(Event **events, int n);

int rank_rows(Store *store, int min_sev, RankRow *rows, int max_rows);
int rank_compare(const void *a, const void *b);

void do_add(Store *store, char **tokens, int nt, char *out, int cap);
void do_del(Store *store, History *history, char **tokens, int nt, char *out, int cap);
void do_update(Store *store, History *history, char **tokens, int nt, char *out, int cap);
void do_tag(Store *store, char **tokens, int nt, char *out, int cap);
void do_batch(Store *store, History *history, char **tokens, int nt, char *out, int cap);

void run_command(App *app, char *line, char *out, int cap);
int main(void);

#endif
