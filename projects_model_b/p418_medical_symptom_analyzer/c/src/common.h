#ifndef P418_COMMON_H
#define P418_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define P418_MAX_ID 25
#define P418_MAX_NAME 25
#define P418_MAX_SYMS 8
#define P418_MAX_SYM_LEN 13
#define P418_MAX_RECORDS 256
#define P418_JOURNAL_CAP 64
#define P418_MAX_TOKENS 24
#define P418_MAX_LINE 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_LIMIT,
    ST_SYNTAX,
    ST_VALUE,
    ST_BAD_FIELD,
    ST_BAD_RANGE
} StatusCode;

typedef struct {
    char id[P418_MAX_ID];
    char name[P418_MAX_NAME];
    int acuity;
    int weight;
    int nsyms;
    char syms[P418_MAX_SYMS][P418_MAX_SYM_LEN];
} Condition;

typedef struct {
    Condition items[P418_MAX_RECORDS];
    int n;
} Registry;

typedef struct {
    Registry frames[P418_JOURNAL_CAP];
    int n;
} Journal;

typedef struct {
    char key[16];
    char *value;
} Field;

/* lexer */
int lex_tokenize(char *line, char *tokens[], int max_tokens);
bool lex_valid_id(const char *text);
bool lex_valid_name(const char *text);
bool lex_valid_symptom(const char *text);
bool lex_decode_bound(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_decode_symptoms(const char *text, char out[][P418_MAX_SYM_LEN], int *out_n);
StatusCode lex_decode_fields(char *tokens[], int ntok, Field out[], int *out_n);

/* domain */
int dom_risk_index(int acuity, int weight);
const char *dom_risk_band(int risk);
int dom_condition_risk(const Condition *cond);
const char *dom_condition_band(const Condition *cond);
void dom_copy(Condition *dst, const Condition *src);
bool dom_has_symptom(const Condition *cond, const char *symptom);

/* registry, always ordered by id */
void reg_init(Registry *reg);
int reg_count(const Registry *reg);
int reg_find(const Registry *reg, const char *id);
Condition *reg_at(Registry *reg, int index);
const Condition *reg_cat(const Registry *reg, int index);
bool reg_add(Registry *reg, const Condition *cond);
bool reg_replace(Registry *reg, const Condition *cond);
bool reg_remove(Registry *reg, const char *id);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *frame);
int reg_symptom_union(const Registry *reg, char out[][P418_MAX_SYM_LEN], int max);

/* journal */
void jrn_init(Journal *jrn);
int jrn_depth(const Journal *jrn);
void jrn_record(Journal *jrn, const Registry *reg);
int jrn_rollback(Journal *jrn, Registry *reg, int steps);
void jrn_clear(Journal *jrn);

/* operations */
StatusCode ops_register(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out);
StatusCode ops_update(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out);
StatusCode ops_remove(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out);
StatusCode ops_rollback(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out);

/* search */
StatusCode srch_analyze(Registry *reg, char *args[], int nargs, FILE *out);
StatusCode srch_filter(Registry *reg, char *args[], int nargs, FILE *out);

/* metrics */
void met_report(Registry *reg, FILE *out);

#endif
