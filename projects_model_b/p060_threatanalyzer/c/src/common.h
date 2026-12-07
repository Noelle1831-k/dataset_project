#ifndef THREAT_COMMON_H
#define THREAT_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_MAX 1024
#define JRN_MAX 2048
#define TOK_MAX 32
#define FIELD_MAX 16
#define PRED_MAX 16

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_BAD_VALUE,
               ST_EXISTS, ST_LOCKED, ST_RANGE, ST_SYNTAX } StatusCode;

enum { CMP_EQ = 0, CMP_GE, CMP_LE, CMP_GT, CMP_LT };

typedef struct {
    char id[8];
    int64_t severity;
    int64_t confidence;
    char source[8];
    char category[12];
    char status[8];
} DomThreat;

typedef struct {
    DomThreat items[REG_MAX];
    int count;
} Registry;

typedef enum { J_ADD, J_UPDATE, J_REMOVE } JKind;

typedef struct {
    JKind kind;
    int has_before;
    int has_after;
    DomThreat before;
    DomThreat after;
} JEntry;

typedef struct {
    JEntry entries[JRN_MAX];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

const char *st_name(StatusCode code);
int lex_tokenize(char *line, char **tokens, int max_tokens);
StatusCode lex_split_kv(char *token, char **key, char **value);
StatusCode lex_fields(char **tokens, int count, char **keys, char **values, int *out_count);
StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_id(const char *text);
StatusCode lex_comparison(char *token, char **key, int *op, char **value);

int64_t dom_risk(const DomThreat *threat);
StatusCode dom_make(DomThreat *threat, char **keys, char **values, int count);
StatusCode dom_apply(DomThreat *threat, const char *key, const char *value);
int dom_same(const DomThreat *left, const DomThreat *right);

void reg_init(Registry *reg);
DomThreat *reg_find(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const DomThreat *threat);
StatusCode reg_put(Registry *reg, const DomThreat *threat);
StatusCode reg_remove(Registry *reg, const char *id);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, JKind kind, const DomThreat *before, const DomThreat *after);
StatusCode jrn_pop(Journal *journal, JEntry *out);
int jrn_count(const Journal *journal);

void ops_init(Engine *engine);
StatusCode ops_register(Engine *engine, char **keys, char **values, int count);
StatusCode ops_update(Engine *engine, char **keys, char **values, int count);
StatusCode ops_remove(Engine *engine, char **keys, char **values, int count);
StatusCode ops_rollback(Engine *engine, char **keys, char **values, int count);

void met_print_threat(const DomThreat *threat);
void met_print_report(const Registry *reg, const Journal *journal);
void met_print_rank(int position, const DomThreat *threat, int64_t score);

StatusCode srch_filter(Registry *reg, char **tokens, int count);
StatusCode srch_leaderboard(Registry *reg, char **keys, char **values, int count);
#endif
