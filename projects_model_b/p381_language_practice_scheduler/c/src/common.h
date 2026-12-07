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

#define LEX_MAX_TOKENS 16
#define LEX_TOKEN_LEN 32
#define NAME_LEN 16
#define STATUS_LEN 12
#define ERR_LEN 24

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char code[ERR_LEN];
} Err;

typedef struct {
    int64_t sid;
    char lang[NAME_LEN];
    char skill[NAME_LEN];
    int64_t minutes;
    int64_t difficulty;
    char status[STATUS_LEN];
    int64_t actual;
    int64_t score;
    int64_t logs;
} Session;

typedef struct {
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_LEN];
    int count;
} TokenVec;

typedef struct {
    Session *items;
    int count;
    int capacity;
} Registry;

typedef enum { JRN_REGISTER = 1, JRN_LOG = 2, JRN_REMOVE = 3 } JrnKind;

typedef struct {
    JrnKind kind;
    int64_t sid;
    int has_snapshot;
    Session snapshot;
} JrnEntry;

typedef struct {
    JrnEntry *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

typedef struct {
    int64_t count;
    int64_t planned;
    int64_t actual;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t best;
    int64_t completed;
} MetricBundle;

void err_set(Err *err, const char *code);
void err_print(const Err *err);
bool err_has(const Err *err);

StatusCode lex_split(const char *line, TokenVec *out, Err *err);
StatusCode lex_require_arity(const TokenVec *tv, int expected, Err *err);
StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *out, Err *err);
StatusCode lex_ident(const char *token, char *out, size_t cap, Err *err);
StatusCode lex_skill(const char *token, char *out, size_t cap, Err *err);
StatusCode lex_command(const char *token, char *out, size_t cap, Err *err);

const char *const *dom_skills(int *count);
StatusCode dom_build_session(int64_t sid, const char *lang, const char *skill,
                             int64_t minutes, int64_t difficulty,
                             Session *out, Err *err);
StatusCode dom_apply_log(Session *session, int64_t minutes, int64_t score, Err *err);
int64_t dom_pace_bps(const Session *session);
int dom_overrun(const Session *session);
void dom_row(const Session *session, char *buf, size_t cap);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
StatusCode reg_add(Registry *reg, const Session *session, Err *err);
StatusCode reg_restore(Registry *reg, const Session *session, Err *err);
StatusCode reg_replace(Registry *reg, const Session *session, Err *err);
Session *reg_find(Registry *reg, int64_t sid);
StatusCode reg_require(Registry *reg, int64_t sid, Session **out, Err *err);
StatusCode reg_remove(Registry *reg, int64_t sid, Err *err);
int reg_count(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record_register(Journal *journal, int64_t sid, Err *err);
StatusCode jrn_record_snapshot(Journal *journal, JrnKind kind,
                               const Session *snapshot, Err *err);
StatusCode jrn_undo(Journal *journal, Registry *registry, int64_t steps,
                    int64_t *undone, Err *err);
int jrn_size(const Journal *journal);

StatusCode ops_register(Engine *engine, const TokenVec *tv, Err *err);
StatusCode ops_log(Engine *engine, const TokenVec *tv, Err *err);
StatusCode ops_remove(Engine *engine, const TokenVec *tv, Err *err);

StatusCode srch_decode_filter(const TokenVec *tv, char *skill_out, size_t cap,
                              int64_t *min_minutes, int64_t *min_score, Err *err);
StatusCode srch_filter(Registry *registry, const char *skill,
                       int64_t min_minutes, int64_t min_score, Err *err);
StatusCode srch_leaderboard(Registry *registry, int64_t k, Err *err);

StatusCode met_report(Registry *registry, const char *lang, Err *err);
StatusCode met_summarize(Registry *registry, const char *lang,
                         MetricBundle *bundle, Err *err);

#endif
