#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#ifndef SCHEDULE_COMMON_H
#define SCHEDULE_COMMON_H

#define LEX_MAX_TOKENS 16
#define LEX_TOKEN_MAX 256
#define LEX_MAX_PAIRS 8
#define LEX_KEY_MAX 32
#define LEX_VALUE_MAX 256
#define JRN_LIMIT 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_RANGE
} StatusCode;

typedef struct {
    int count;
    char items[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
} TokenList;

typedef struct {
    char key[LEX_KEY_MAX];
    char value[LEX_VALUE_MAX];
} Pair;

typedef struct {
    int ok;
    int count;
    Pair items[LEX_MAX_PAIRS];
    char error[96];
} PairSet;

typedef struct {
    int ok;
    int64_t value;
    char error[96];
} Decoded;

typedef struct {
    int ok;
    char value[LEX_TOKEN_MAX];
    char error[96];
} WordResult;

typedef struct {
    char tid[17];
    char tag[13];
    int64_t pri;
    int64_t dur;
    int64_t due;
} Task;

typedef struct {
    char tag[13];
    int64_t count;
} TagCount;

typedef struct {
    Task *tasks;
    int count;
    int cap;
    int64_t total_dur;
    int64_t pri_counts[6];
    TagCount *tags;
    int tag_count;
    int tag_cap;
} Registry;

typedef struct {
    Task *tasks;
    int count;
    int64_t revision;
} Snapshot;

typedef struct {
    Snapshot entries[JRN_LIMIT];
    int count;
} JournalLog;

typedef struct {
    char **items;
    int count;
    int cap;
} LineBuf;

typedef struct {
    int ok;
    char code[128];
    LineBuf lines;
} Outcome;

typedef struct {
    int has_pri_min;
    int has_due_max;
    int has_tag;
    int64_t pri_min;
    int64_t due_max;
    char tag[13];
} FilterSpec;

typedef struct {
    int count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t overdue;
    int64_t bands[4];
} Stats;

typedef struct {
    Registry registry;
    JournalLog journal;
    int64_t revision;
    int64_t alerts;
} OperationEngine;

int lex_split(const char *line, TokenList *out);
int lex_command(const TokenList *tokens, char *out, size_t cap);
int lex_parse_int(const char *raw, int64_t lo, int64_t hi, const char *name,
                  Decoded *out);
int lex_parse_word(const char *raw, const char *name, size_t limit,
                   WordResult *out);
int lex_parse_pairs(const TokenList *tokens, const char *const *allowed,
                    int allowed_n, PairSet *out);
const char *lex_pair_find(const PairSet *set, const char *key);

int dom_check(const Task *task, char *error, size_t cap);
int64_t dom_score(const Task *task);
const char *dom_band(const Task *task);
int dom_compare(const void *left, const void *right);
void dom_count_bands(const Task *tasks, int count, int64_t bands[4]);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
int reg_size(const Registry *reg);
int reg_has(const Registry *reg, const char *tid);
Task *reg_get(Registry *reg, const char *tid);
int reg_insert(Registry *reg, const Task *task);
int reg_replace(Registry *reg, const Task *task);
int reg_delete(Registry *reg, const char *tid, Task *removed);
Task *reg_all(const Registry *reg);
Task *reg_snapshot(const Registry *reg);
int reg_restore(Registry *reg, const Task *tasks, int count);
int64_t reg_total_duration(const Registry *reg);

void lb_init(LineBuf *buf);
void lb_push(LineBuf *buf, const char *text);
void lb_free(LineBuf *buf);
const char *met_render_error(const char *code, const char *detail);
Stats met_aggregate(const Task *tasks, int count);
void met_report(const Task *tasks, int count, LineBuf *out);

int srch_decode_filter(const PairSet *args, FilterSpec *spec, char *error,
                       size_t cap);
int srch_matches(const Task *task, const FilterSpec *spec);
Task *srch_filter(const Task *tasks, int count, const FilterSpec *spec,
                  int *out_count);
void srch_rank(Task *tasks, int count);
int srch_top_k(const Task *tasks, int count, int k, Task *out);
void srch_render_filter(const Task *hits, int count, LineBuf *out);

void jrn_init(JournalLog *journal);
void jrn_clear(JournalLog *journal);
int jrn_depth(const JournalLog *journal);
void jrn_record(JournalLog *journal, const Task *tasks, int count, int64_t revision);
int jrn_rollback(JournalLog *journal, int steps, Task **out, int *out_count,
                 int64_t *revision);

Outcome ops_add(OperationEngine *engine, const PairSet *args);
Outcome ops_update(OperationEngine *engine, const PairSet *args);
Outcome ops_remove(OperationEngine *engine, const PairSet *args);
Outcome ops_plan(OperationEngine *engine, const PairSet *args);
Outcome ops_rollback(OperationEngine *engine, const PairSet *args);

#endif
