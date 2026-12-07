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

#define MAX_TARGETS 1000
#define MAX_TOKENS 20

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct { char code[16]; } Err;

typedef struct {
    char id[16];
    char zone[16];
    int64_t threat;
    int64_t stealth;
    int64_t bounty;
    char status[16];
} Target;

typedef struct {
    char cmd[24];
    char keys[MAX_TOKENS][24];
    char vals[MAX_TOKENS][64];
    int count;
} Tokens;

typedef struct {
    char **items;
    int count;
    int cap;
} Lines;

typedef struct {
    Target items[MAX_TARGETS];
    int count;
    int registered_total;
} Registry;

typedef struct {
    char ident[16];
    char op[16];
    int has_before;
    int has_after;
    Target before;
    Target after;
} JournalEntry;

typedef struct {
    JournalEntry items[MAX_TARGETS];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

void err_set(Err *err, const char *code);
int lex_parse(const char *line, Tokens *out, Err *err);
int lex_has(const Tokens *tokens, const char *key);
const char *lex_get(const Tokens *tokens, const char *key);
int lex_uint(const char *text, int64_t low, int64_t high, int64_t *out, Err *err);
int lex_signed(const char *text, int64_t low, int64_t high, int64_t *out, Err *err);
int lex_id(const char *text, char out[16], Err *err);
int lex_zone(const char *text, char out[16], Err *err);
int lex_choice(const char *text, const char *const choices[], char out[16], Err *err);
int lex_validate(const Tokens *tokens, const char *const required[], const char *const allowed[], Err *err);
void lex_upper(char *text);

void lines_init(Lines *lines);
int lines_push(Lines *lines, const char *text);
void lines_free(Lines *lines);

int dom_check(const Target *target, Err *err);
int dom_make(const char *id, const char *zone, int64_t threat, int64_t stealth,
             int64_t bounty, const char *status, Target *out, Err *err);
int dom_patch(const Target *before, int64_t dt, int64_t ds, int64_t db,
              const char *status, Target *out, Err *err);
void dom_canonical(const Target *target, char out[256]);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
int reg_index(const Registry *reg, const char *id);
const Target *reg_get(const Registry *reg, const char *id);
int reg_add(Registry *reg, const Target *target);
void reg_put(Registry *reg, const Target *target);
int reg_remove(Registry *reg, const char *id, Target *removed);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record(Journal *journal, const char *ident, const char *op,
                const Target *before, const Target *after);
int jrn_take(Journal *journal, int steps, JournalEntry batch[]);

void ops_init(Engine *engine);
int ops_register(Engine *engine, const Tokens *tokens, Lines *out, Err *err);
int ops_update(Engine *engine, const Tokens *tokens, Lines *out, Err *err);
int ops_remove(Engine *engine, const Tokens *tokens, Lines *out, Err *err);
int ops_rollback(Engine *engine, const Tokens *tokens, Lines *out, Err *err);

int srch_filter(const Registry *reg, const Tokens *tokens, Lines *out, Err *err);
int srch_leaderboard(const Registry *reg, const Tokens *tokens, Lines *out, Err *err);
int met_report(const Registry *reg, int journal_depth, Lines *out, Err *err);
#endif
