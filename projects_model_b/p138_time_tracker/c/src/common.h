#ifndef P138_COMMON_H
#define P138_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 7
#define MAX_TOKEN_LEN 30
#define MAX_ID_LEN 16
#define MAX_NAME_LEN 24
#define MAX_CATEGORY_LEN 16
#define MAX_TASKS 512
#define MAX_MINUTE 1000000LL
#define MAX_BUDGET 1000000LL
#define MAX_ROLLBACK 10000
#define MAX_LEADERBOARD 1000
#define MAX_JOURNAL 10000
#define OPS_OUT_CAP 131072

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_STATE,
    ST_RANGE,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    char category[MAX_CATEGORY_LEN + 1];
    int64_t budget;
    int64_t alert_at;
    int64_t actual;
    int sessions;
    bool running;
    int64_t started;
} Task;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Registry;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN + 1];
    int count;
} LexLine;

typedef struct {
    Task *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    int applied;
    bool has_target;
    Task *target;
    int target_count;
} RewindResult;

typedef struct {
    Registry *reg;
    Journal *jrn;
} OpsEngine;

StatusCode lex_split(const char *line, LexLine *out);
bool lex_parse_i64(const char *token, int64_t limit, int64_t *out);
bool lex_valid_id(const char *token);
bool lex_valid_category(const char *token);
bool lex_valid_name(const char *token);
bool lex_upper_command(const char *token);

void dom_init_task(Task *task, const char *id, const char *name,
                   const char *category, int64_t budget, int64_t alert_at);
bool dom_valid_registration(const char *id, const char *name,
                            const char *category, int64_t budget,
                            int64_t alert_at);
bool dom_is_alert(const Task *task);
const char *dom_status(const Task *task);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
Task *reg_find(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Task *task);
bool reg_remove(Registry *reg, const char *id);
void reg_restore(Registry *reg, const Task *items, int count);
int reg_active_count(const Registry *reg);
int reg_alert_count(const Registry *reg);

void jrn_init(Journal *jrn);
bool jrn_record(Journal *jrn, const Registry *reg);
void jrn_rewind(Journal *jrn, int requested, RewindResult *out);
int jrn_size(const Journal *jrn);
void jrn_free(Journal *jrn);

void srch_filter(const Registry *reg, const char *selector, Task **out,
                 int *out_count);
void srch_rank(Task **items, int count);
void srch_top(Task **items, int count, int limit, Task **out,
              int *out_count);
int srch_scan_alerts(Task **items, int count);

int64_t met_util_bp(int64_t actual, int64_t budget);
const char *met_error_tag(StatusCode status);
void met_report_line(const Task *task, char *out, size_t cap);
void met_summary_line(const Registry *reg, char *out, size_t cap);
void met_rank_line(int position, const Task *task, char *out, size_t cap);
void met_header_line(const char *selector, int shown, char *out, size_t cap);

StatusCode ops_register(OpsEngine *engine, const LexLine *line, char *out,
                        size_t cap);
StatusCode ops_start(OpsEngine *engine, const LexLine *line, char *out,
                     size_t cap);
StatusCode ops_stop(OpsEngine *engine, const LexLine *line, char *out,
                    size_t cap);
StatusCode ops_remove(OpsEngine *engine, const LexLine *line, char *out,
                      size_t cap);
StatusCode ops_rollback(OpsEngine *engine, const LexLine *line, char *out,
                        size_t cap);
StatusCode ops_report(OpsEngine *engine, const LexLine *line, char *out,
                      size_t cap);
StatusCode ops_leaderboard(OpsEngine *engine, const LexLine *line, char *out,
                           size_t cap);
StatusCode ops_handle(OpsEngine *engine, const LexLine *line, char *out,
                      size_t cap);

#endif
