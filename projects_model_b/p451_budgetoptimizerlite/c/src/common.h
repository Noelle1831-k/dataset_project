#ifndef BUDGET_COMMON_H
#define BUDGET_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 16
#define MAX_ENVELOPES 256
#define MAX_TOKENS 16
#define JOURNAL_CAPACITY 256
#define MIN_AMOUNT 1
#define MAX_AMOUNT 100000000
#define MIN_LIMIT 1
#define MAX_LIMIT 100000000
#define MAX_BPS 100000
#define NEAR_BPS 9000
#define FULL_BPS 10000
#define TOP_SIZE 3

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[MAX_ID_LEN + 1];
    int64_t limit;
    int64_t spent;
} Envelope;

typedef struct {
    Envelope items[MAX_ENVELOPES];
    size_t count;
} Registry;

typedef struct {
    Envelope items[MAX_ENVELOPES];
    size_t count;
    int64_t alerts;
} Snapshot;

typedef struct {
    Snapshot *frames;
    size_t capacity;
    size_t count;
    size_t start;
} JournalLog;

/* lexer.c */
size_t lex_split(char *line, char **tokens, size_t max_tokens);
bool lex_is_id(const char *token);
StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_known(const char *head);
bool lex_arity(const char *head, size_t nargs);
const char *lex_usage(const char *head);

/* domain.c */
int64_t dom_util_bps(const Envelope *env);
const char *dom_status(const Envelope *env);
int64_t dom_remaining(const Envelope *env);
bool dom_matches(const Envelope *env, const char *mode);
bool dom_is_mode(const char *token);
void dom_snapshot(const Registry *reg, int64_t alerts, Snapshot *out);
void dom_restore(Registry *reg, const Snapshot *snap, int64_t *alerts);

/* registry.c */
void reg_init(Registry *reg);
Envelope *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Envelope *env);
bool reg_drop(Registry *reg, const char *id);
size_t reg_count(const Registry *reg);
int64_t reg_total_limit(const Registry *reg);
int64_t reg_total_spent(const Registry *reg);
size_t reg_count_status(const Registry *reg, const char *status);
void reg_spent_values(const Registry *reg, int64_t *out);

/* journal.c */
bool jrn_init(JournalLog *journal, size_t capacity);
void jrn_free(JournalLog *journal);
void jrn_record(JournalLog *journal, const Registry *reg, int64_t alerts);
size_t jrn_depth(const JournalLog *journal);
void jrn_reset(JournalLog *journal);
bool jrn_rollback(JournalLog *journal, int64_t steps, const Snapshot **out);

/* ops.c */
StatusCode ops_register(Registry *reg, JournalLog *journal, int64_t *alerts,
                        const char *id, const char *limit_token);
StatusCode ops_spend(Registry *reg, JournalLog *journal, int64_t *alerts,
                     const char *id, const char *amount_token);
StatusCode ops_adjust(Registry *reg, JournalLog *journal, int64_t *alerts,
                      const char *id, const char *delta_token);
StatusCode ops_remove(Registry *reg, JournalLog *journal, int64_t *alerts,
                      const char *id);

/* search.c */
size_t srch_filter(const Registry *reg, const char *mode, int64_t min_bps,
                   int64_t max_bps, Envelope *out, size_t cap);
void srch_sort(Envelope *items, size_t n);
size_t srch_count_over(const Envelope *items, size_t n);
size_t srch_topk(const Envelope *items, size_t n, size_t k, Envelope *out, size_t cap);

/* metrics.c */
void met_err_bad_arg(const char *field);
void met_err_dup_id(const char *id);
void met_err_no_id(const char *id);
void met_err_unknown(const char *head);
void met_err_syntax(const char *usage);
int64_t met_floor_bps(int64_t spent, int64_t limit);
int64_t met_median(int64_t *values, size_t n);
int64_t met_percentile90(int64_t *values, size_t n);
void met_report(const Registry *reg, int64_t alerts);

#endif
