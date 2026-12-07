#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 16
#define TEXT_MAX 64
#define TOKEN_MAX 128
#define MAX_TOKENS 16
#define MAX_PAIRS 8
#define MAX_JOBS 512
#define MAX_HISTORY 1024
#define LINE_MAX_LEN 2048

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char id[ID_MAX + 1];
    char src[TEXT_MAX];
    char dest[TEXT_MAX];
    char freq[16];
    int64_t size;
    int64_t priority;
    char status[16];
    int64_t runs;
    int64_t failures;
    int64_t bytes;
    char last[8];
} Job;

typedef struct {
    char *key;
    char *value;
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    int count;
} PairSet;

typedef struct {
    bool has_freq;
    bool has_dest;
    bool has_status;
    bool has_min;
    bool has_max;
    char freq[16];
    char dest[TEXT_MAX];
    char status[16];
    int64_t min_size;
    int64_t max_size;
} Bounds;

typedef struct {
    Job jobs[MAX_JOBS];
    int count;
    int64_t registers;
    int64_t removals;
} Registry;

typedef struct {
    char op[16];
    Job *rows;
    int count;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_HISTORY];
    int depth;
} JournalLog;

typedef struct {
    Registry *reg;
    JournalLog *jrn;
} OpEngine;

typedef struct {
    int64_t n;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p95;
    int64_t outliers;
} Stats;

void err_set(const char *code);
const char *err_get(void);
void err_clear(void);

int lex_tokenize(char *line, char **tokens, int cap);
StatusCode lex_pairs(char **tokens, int ntok, PairSet *set);
const char *lex_value(const PairSet *set, const char *key);
bool lex_has(const PairSet *set, const char *key);
StatusCode lex_require(const PairSet *set, const char *const *keys, int count);
StatusCode lex_reject(const PairSet *set, const char *const *allowed, int count);
StatusCode lex_int(const char *text, int64_t lo, int64_t hi, const char *code,
                   int64_t *out);
StatusCode lex_check_id(const char *text);

StatusCode dom_check_freq(const char *freq);
int64_t dom_freq_weight(const char *freq);
StatusCode dom_check_size(int64_t value);
StatusCode dom_check_priority(int64_t value);
bool dom_valid_status(const char *status);
int64_t dom_score(const Job *job);
StatusCode dom_make_job(Job *job, const char *id, const char *src, const char *dest,
                        const char *freq, int64_t size, int64_t priority);
void dom_settle(Job *job);
void dom_bump(Job *job);

void reg_init(Registry *reg);
Job *reg_find(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Job *job);
StatusCode reg_remove(Registry *reg, const char *id);
void reg_snapshot(const Registry *reg, Job **rows, int *count);
void reg_restore(Registry *reg, const Job *rows, int count);

void jrn_init(JournalLog *jrn);
StatusCode jrn_record(JournalLog *jrn, const char *op, Job *rows, int count);
StatusCode jrn_replay(JournalLog *jrn, int steps, Job **rows, int *count);
const char *jrn_last(const JournalLog *jrn);
void jrn_free(JournalLog *jrn);

StatusCode ops_register(OpEngine *eng, const PairSet *pairs, char *out, size_t cap);
StatusCode ops_update(OpEngine *eng, const PairSet *pairs, char *out, size_t cap);
StatusCode ops_remove(OpEngine *eng, const PairSet *pairs, char *out, size_t cap);
StatusCode ops_run(OpEngine *eng, const PairSet *pairs, char *out, size_t cap);
StatusCode ops_rollback(OpEngine *eng, const PairSet *pairs, char *out, size_t cap);

bool srch_match(const Job *job, const Bounds *bounds);
int srch_filter(const Registry *reg, const Bounds *bounds, Job *out, int cap);
bool srch_rank_before(const Job *left, const Job *right);
int srch_leaderboard(const Registry *reg, int64_t top, Job *out, int cap);

void met_summarize(const Job *jobs, int count, Stats *stats);
int met_render_job(const Job *job, char *out, size_t cap);
int met_render_rank(int position, const Job *job, char *out, size_t cap);
int met_render_inspect(const Job *job, char *out, size_t cap);
int met_render_report_jobs(const Stats *stats, char *out, size_t cap);
int met_render_report_status(const Registry *reg, char *out, size_t cap);
int met_render_report_bytes(const Stats *stats, char *out, size_t cap);
int met_render_report_sizes(const Stats *stats, char *out, size_t cap);
int met_render_report_journal(const JournalLog *jrn, char *out, size_t cap);

#endif
