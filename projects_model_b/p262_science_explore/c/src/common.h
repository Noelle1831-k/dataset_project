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
#include <stdarg.h>

#define MAX_ID_LEN 16
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 40
#define MAX_SESSIONS 160
#define MAX_TRIALS 12
#define JOURNAL_DEPTH 256
#define MAX_OUT_LINES 200
#define MAX_LINE_LEN 128
#define RANK_LIMIT 20

#define CALIBRATION_HIGH 10000
#define TRIAL_LOW (-1000)
#define TRIAL_HIGH 1000
#define ALERT_THRESHOLD 7000
#define ELITE_THRESHOLD 8000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUPLICATE } StatusCode;

typedef enum { DOM_PHYSICS = 0, DOM_CHEMISTRY, DOM_BIOLOGY, DOM_COUNT } DomId;
typedef enum {
    INS_MICROSCOPE = 0,
    INS_CALORIMETER,
    INS_TELESCOPE,
    INS_REACTOR,
    INS_SEQUENCER,
    INS_COUNT
} InsId;

typedef struct {
    StatusCode status;
    char code[20];
} Ctx;

typedef struct {
    char sid[MAX_ID_LEN + 1];
    DomId domain;
    InsId instrument;
    int64_t calibration;
    int64_t trials[MAX_TRIALS];
    int trial_count;
} Session;

typedef struct {
    Session sessions[MAX_SESSIONS];
    int count;
} LabState;

typedef struct {
    LabState state;
} Registry;

typedef struct {
    LabState *slots[JOURNAL_DEPTH];
    int head;
    int depth;
    int64_t seq;
    char last_action[12];
    char last_sid[MAX_ID_LEN + 1];
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} OperationEngine;

typedef struct {
    int count;
    int indices[MAX_SESSIONS];
} RowSet;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
    int count;
} OutLines;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    int64_t sessions;
    int64_t trials;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} ScoreStats;

/* lexer */
void lex_split(const char *line, TokenList *out);
int lex_bounded_int(const char *token, int64_t low, int64_t high,
                    const char *code, Ctx *ctx, int64_t *out);
int lex_ident(const char *token, Ctx *ctx, char *out);
int lex_keyword(const char *token, const char *const *allowed, int count,
                const char *code, Ctx *ctx, int *out_index);
int lex_expect(const TokenList *tokens, int arity, Ctx *ctx);

/* domain */
const char *dom_name(DomId id);
const char *dom_instrument_name(InsId id);
int dom_lookup_domain(const char *text, DomId *out);
int dom_lookup_instrument(const char *text, InsId *out);
int dom_policy_allows(DomId domain, InsId instrument);
int dom_build(const char *sid, DomId domain, InsId instrument, int64_t calibration,
              Session *out, Ctx *ctx);
int dom_check_trial(int64_t value, int trial_count, Ctx *ctx);
int64_t dom_median(const Session *session);
int64_t dom_spread(const Session *session);
int64_t dom_outliers(const Session *session);
int64_t dom_density_bonus(int trial_count);
const char *dom_classify(const Session *session, int64_t score);

/* registry */
void reg_init(Registry *reg);
Session *reg_find(Registry *reg, const char *sid);
int reg_add(Registry *reg, const Session *session, Ctx *ctx);
StatusCode reg_remove(Registry *reg, const char *sid);
int reg_count(const Registry *reg);
int64_t reg_total_trials(const Registry *reg);
int64_t reg_total_outliers(const Registry *reg);
void reg_counts(const Registry *reg, int64_t out[DOM_COUNT]);
void reg_write_state(const Registry *reg, LabState *out);
void reg_restore(Registry *reg, const LabState *state);

/* journal */
int jrn_init(Journal *jrn);
void jrn_free(Journal *jrn);
int jrn_record(Journal *jrn, const char *action, const char *sid,
               const LabState *state, Ctx *ctx);
int jrn_depth(const Journal *jrn);
int jrn_rollback(Journal *jrn, int steps, LabState *restored);
void jrn_clear(Journal *jrn);

/* ops */
int ops_register(OperationEngine *eng, const char *sid, DomId domain,
                 InsId instrument, int64_t calibration, OutLines *out, Ctx *ctx);
int ops_measure(OperationEngine *eng, const char *sid, int64_t value,
                OutLines *out, Ctx *ctx);
int ops_amend(OperationEngine *eng, const char *sid, int64_t index, int64_t value,
              OutLines *out, Ctx *ctx);
int ops_discard(OperationEngine *eng, const char *sid, OutLines *out, Ctx *ctx);
int ops_rollback(OperationEngine *eng, int64_t steps, OutLines *out, Ctx *ctx);

/* search */
void srch_scan(const Registry *reg, DomId domain, int64_t low, int64_t high,
               RowSet *out);
void srch_rank(const Registry *reg, int64_t limit, RowSet *out);

/* metrics */
int64_t met_stability(const Session *session);
int64_t met_activity(const Session *session);
int64_t met_score(const Session *session);
int64_t met_percentile_index(int64_t count, int64_t percent);
void met_rollup(const Registry *reg, ScoreStats *out);
void met_scan_row(OutLines *out, const Session *session);
void met_rank_row(OutLines *out, int position, const Session *session);
void met_stats(OutLines *out, const Registry *reg);
void out_init(OutLines *out);
void out_add(OutLines *out, const char *format, ...);

/* context helpers */
void ctx_init(Ctx *ctx);
int ctx_fail(Ctx *ctx, StatusCode status, const char *code);
bool ctx_ok(const Ctx *ctx);

#endif /* COMMON_H */
