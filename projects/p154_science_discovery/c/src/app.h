#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXP 256
#define MAX_TRIALS 4096
#define MAX_HISTORY 8192
#define FIELD_MAX 32
#define MAX_PARTS 16
#define LINE_MAX_BUF 8192

#define MAX_BUDGET 1000000000LL
#define LOW_CUT 2500LL
#define HIGH_CUT 7500LL

typedef struct {
    int eid;
    char field[FIELD_MAX + 1];
    long long budget;
    long long spent;
    long long yield_sum;
    int difficulty;
    int trial_count;
    int state;
    int alive;
} Experiment;

typedef struct {
    int tid;
    int eid;
    long long cost;
    long long score;
    int alive;
} Trial;

typedef struct {
    Experiment exps[MAX_EXP];
    int exp_n;
    Trial trials[MAX_TRIALS];
    int trial_n;
    int exp_seq;
} Store;

typedef struct {
    int kind;
    int eid;
    int tid;
    int prev;
} HistEntry;

typedef struct {
    HistEntry entries[MAX_HISTORY];
    int head;
    int count;
} History;

extern const char *const STATE_NAMES[3];

/* parser.c */
bool parse_int(const char *tok, long long *out);
bool parse_positive(const char *tok, long long *out);
bool parse_nonneg(const char *tok, long long *out);
bool valid_field(const char *tok);
int parse_state(const char *tok);
int split_line(char *buf, char **parts, int max_parts);

/* store.c */
void store_init(Store *st);
void store_reset(Store *st);
Experiment *store_get_exp(Store *st, int eid);
const char *store_add_exp(Store *st, int eid, const char *field,
                          long long budget, int difficulty);
const char *store_add_trial(Store *st, int tid, int eid, long long cost, long long score);
bool store_remove_exp(Store *st, int eid);
bool store_remove_trial(Store *st, int tid);

/* history.c */
void history_clear(History *h);
void history_push(History *h, HistEntry e);
int history_undo(Store *st, History *h, int n);
void cmd_undo(Store *st, History *h, char **parts, int nparts);

/* mutations.c */
void cmd_add_exp(Store *st, History *h, char **parts, int nparts);
void cmd_add_trial(Store *st, History *h, char **parts, int nparts);
void cmd_set_state(Store *st, History *h, char **parts, int nparts);
void cmd_reset(Store *st, History *h);

/* query.c */
void cmd_list_exp(Store *st, char **parts, int nparts);

/* ranking.c */
void cmd_top_exp(Store *st, char **parts, int nparts);

/* analytics.c */
void cmd_stats(Store *st, char **parts, int nparts);

/* main.c */
int run_cli(void);

#endif
