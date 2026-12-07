#ifndef ROUTINE_COMMON_H
#define ROUTINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SLOTS 28
#define MAX_ROUTINES 64
#define MAX_JOURNAL 64
#define MAX_ARGS 16
#define ARG_KEY_LEN 24
#define ARG_VALUE_LEN 48
#define ERR_CODE_LEN 24
#define LINE_LIMIT 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[17];
    char name[17];
    int64_t target;
    int64_t priority;
    int64_t days_mask;
    int64_t logs[SLOTS];
} Routine;

typedef struct {
    Routine items[MAX_ROUTINES];
    int count;
    int64_t version;
} Registry;

typedef Registry Snapshot;

typedef struct {
    Snapshot items[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char key[ARG_KEY_LEN];
    char value[ARG_VALUE_LEN];
} Arg;

typedef struct {
    char command[24];
    Arg args[MAX_ARGS];
    int count;
} ParsedCommand;

typedef struct {
    bool ok;
    char code[ERR_CODE_LEN];
    char id[17];
    int64_t version;
} OpResult;

typedef struct {
    char id[17];
    char name[17];
    char days[32];
    char status[16];
    int64_t target;
    int64_t priority;
    int64_t logged;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t met;
    int64_t scheduled;
    int64_t adherence;
    int64_t streak;
    int64_t score;
} Metrics;

typedef struct {
    Metrics rows[MAX_ROUTINES];
    int count;
} MetricsList;

/* lexer.c */
int lex_parse_line(const char *line, ParsedCommand *out, char *err);
int lex_parse_int(const char *raw, int64_t low, int64_t high,
                  int64_t *out, char *err);
int lex_parse_id(const char *raw, char *out, char *err);
int lex_parse_name(const char *raw, char *out, char *err);
int lex_parse_days(const char *raw, int64_t *out, char *err);
int lex_require(const ParsedCommand *cmd, const char *const *keys, int count,
                char *err);
int lex_reject_unknown(const ParsedCommand *cmd, const char *const *allowed,
                       int count, char *err);
const char *lex_arg(const ParsedCommand *cmd, const char *key);

/* domain.c */
StatusCode dom_build_routine(const char *id, const char *name, int64_t target,
                             int64_t priority, int64_t days_mask, Routine *out);
bool dom_is_scheduled(int64_t days_mask, int slot);
int64_t dom_scheduled_count(int64_t days_mask);
void dom_days_label(int64_t days_mask, char *out);
const char *dom_status_for(int64_t logged, int64_t adherence);

/* registry.c */
Routine *reg_find(Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
void reg_add(Registry *registry, const Routine *routine);
bool reg_remove(Registry *registry, const char *id);
int64_t reg_bump_version(Registry *registry);
void reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snapshot);

/* journal.c */
void jrn_record(Journal *journal, const Registry *registry);
int jrn_depth(const Journal *journal);
bool jrn_rollback(Journal *journal, Registry *registry, int64_t *version);

/* ops.c */
void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
OpResult ops_register(OperationEngine *engine, const char *id, const char *name,
                      int64_t target, int64_t priority, int64_t days_mask);
OpResult ops_log(OperationEngine *engine, const char *id, int64_t slot,
                 int64_t minutes);
OpResult ops_update(OperationEngine *engine, const char *id, bool has_target,
                    int64_t target, bool has_priority, int64_t priority,
                    bool has_days, int64_t days_mask);
OpResult ops_remove(OperationEngine *engine, const char *id);
OpResult ops_rollback(OperationEngine *engine);

/* metrics.c */
Metrics met_evaluate(const Routine *routine);
int64_t met_value(const Metrics *metrics, const char *metric);
void met_format_report(const Metrics *metrics, char *out, size_t cap);
void met_format_header(const char *metric, int count, char *out, size_t cap);
void met_format_rank(int rank, const Metrics *metrics, const char *metric,
                     char *out, size_t cap);

/* search.c */
void srch_eligible(const Registry *registry, const char *metric, int64_t minimum,
                   bool has_priority, int64_t priority, MetricsList *out);
void srch_leaderboard(const Registry *registry, const char *metric, int64_t limit,
                      bool has_priority, int64_t priority, int64_t minimum,
                      MetricsList *out);

#endif
