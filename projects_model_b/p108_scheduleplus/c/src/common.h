#ifndef SCHEDULEPLUS_COMMON_H
#define SCHEDULEPLUS_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SCHED_CAP 256
#define PAIR_CAP 24
#define ID_CAP 16
#define TITLE_CAP 32
#define TAG_CAP 24
#define KEY_CAP 24
#define VAL_CAP 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_DUP,
    ST_RANGE
} StatusCode;

typedef enum {
    FLOW_PENDING = 0,
    FLOW_ACTIVE,
    FLOW_DONE
} FlowMode;

typedef struct {
    char id[ID_CAP];
    char title[TITLE_CAP];
    char tag[TAG_CAP];
    int dur;
    int pri;
    int start;
    int progress;
} Task;

typedef struct {
    Task items[SCHED_CAP];
    int count;
} Registry;

typedef struct {
    char keys[PAIR_CAP][KEY_CAP];
    char vals[PAIR_CAP][VAL_CAP];
    int count;
} PairMap;

typedef struct {
    Registry state;
    char kind[8];
    int seq;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int len;
    int cap;
    int seq;
} Journal;

int lex_split(char *text, char *tokens[], int max_tokens);
void lex_upper(char *text);
StatusCode lex_integer(const char *raw, long long low, long long high, long long *out);
StatusCode lex_pairs(char *tokens[], int count, const char *const *allowed, int allowed_count,
                    PairMap *out);
const char *pair_get(const PairMap *map, const char *key);
bool pair_has(const PairMap *map, const char *key);
bool lex_id(const char *value);
bool lex_label(const char *value, size_t limit);
const char *lex_code(StatusCode code);

FlowMode dom_flow(const Task *task);
const char *dom_flow_name(FlowMode flow);
StatusCode dom_build(Task *task, const char *id, const char *title, int dur, int pri, int start,
                     const char *tag);
StatusCode dom_progress(Task *task, int progress);
void dom_render(const Task *task, char *out, size_t size);

int reg_find(const Registry *reg, const char *id);
StatusCode reg_insert(Registry *reg, const Task *task);
StatusCode reg_remove(Registry *reg, const char *id);
int reg_count(const Registry *reg);
void reg_all(const Registry *reg, Task *out, int *out_count);
void reg_ranked(const Registry *reg, Task *out, int *out_count);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *snapshot);
void reg_totals(const Registry *reg, long long *planned, long long *span);

StatusCode jrn_init(Journal *log);
StatusCode jrn_record(Journal *log, const char *kind, const Registry *reg);
int jrn_depth(const Journal *log);
StatusCode jrn_rollback(Journal *log, int steps, Registry *reg, int *remaining);
void jrn_free(Journal *log);

const char *const *ops_add_keys(void);
const char *const *ops_update_keys(void);
const char *const *ops_id_keys(void);
const char *const *ops_rollback_keys(void);
int ops_add_key_count(void);
StatusCode ops_add(Registry *reg, Journal *log, const PairMap *pairs);
StatusCode ops_update(Registry *reg, Journal *log, const PairMap *pairs);
StatusCode ops_remove(Registry *reg, Journal *log, const PairMap *pairs);
StatusCode ops_inspect(const Registry *reg, const PairMap *pairs);
StatusCode ops_rollback(Registry *reg, Journal *log, const PairMap *pairs);

StatusCode srch_filter(const Registry *reg, const PairMap *pairs);
StatusCode srch_plan(const Registry *reg);

long long met_mean(const int *values, int count);
long long met_median(const int *values, int count);
long long met_p90(const int *values, int count);
StatusCode met_report(const Registry *reg);

#endif
