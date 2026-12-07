#ifndef THREATHUNTER_APP_H
#define THREATHUNTER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SCORE_MIN 0
#define SCORE_MAX 1000
#define TS_MAX 1000000000
#define ID_MAX 1000000000
#define K_MAX 100000
#define WINDOW_MAX 1000000
#define MINCOUNT_MAX 1000
#define HISTORY_CAP 64
#define HOST_MAX 32
#define CAT_MAX 12
#define DIGIT_CAP 12
#define CATEGORY_COUNT 6
#define MAX_EVENTS 8192
#define MAX_TOKENS 8
#define TOKEN_CAP 64

typedef struct {
    int eid;
    char host[HOST_MAX + 1];
    char cat[CAT_MAX + 1];
    int score;
    int ts;
} Event;

typedef struct {
    int restore;
    Event event;
} HistEntry;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
    HistEntry hist[HISTORY_CAP];
    int hist_count;
    int revision;
} Store;

typedef struct {
    char items[MAX_TOKENS][TOKEN_CAP];
    int count;
} TokenList;

typedef struct {
    int count;
    int total;
    int avg;
    int median;
    int maxv;
    int minv;
} Summary;

typedef struct {
    int best;
    int start;
} HuntCell;

typedef struct {
    int best;
    char host[HOST_MAX + 1];
    int start;
} HuntHit;

extern const char *const CATEGORY_NAMES[CATEGORY_COUNT];
extern const int CATEGORY_WEIGHTS[CATEGORY_COUNT];

int tokenize_line(const char *line, TokenList *tokens);
int is_digit_run(const char *text);
int parse_integer(const char *text, int low, int high, int *out);
int valid_host(const char *text);
int valid_category(const char *text);
int category_weight(const char *cat);

void store_init(Store *store);
Event *find_event(Store *store, int eid);
int has_event(Store *store, int eid);
int insert_event(Store *store, const Event *event);
void remove_event(Store *store, int eid);
void replace_event(Store *store, const Event *event);
int event_count(Store *store);
int collect_values(Store *store, Event *out);

void record_step(Store *store, int restore, const Event *event);
int history_depth(Store *store);
int undo_step(Store *store, Event *out);
void clear_history(Store *store);

void cmd_add(Store *store, const TokenList *args);
void cmd_update(Store *store, const TokenList *args);
void cmd_del(Store *store, const TokenList *args);
void cmd_undo(Store *store, const TokenList *args);

int event_passes(const Event *event, const char *cat, int lo, int hi);
void row_text(const Event *event, char *out, size_t cap);
int scan_events(Store *store, const char *cat, int lo, int hi, Event *out);
void cmd_find(Store *store, const TokenList *args);

int risk_of(const Event *event);
void cmd_rank(Store *store, const TokenList *args);

void score_summary(const Event *events, int count, Summary *summary);
void cmd_stats(Store *store, const TokenList *args);
HuntCell widest_window(Event *events, int count, int window);
void cmd_hunt(Store *store, const TokenList *args);

void dispatch(Store *store, const TokenList *tokens);
void process_line(Store *store, const char *line, int *running);
void run_text(Store *store, char *text);

#endif
