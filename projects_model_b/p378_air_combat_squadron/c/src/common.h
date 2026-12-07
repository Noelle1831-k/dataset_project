#ifndef SQUADRON_COMMON_H
#define SQUADRON_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_UNITS 128
#define MAX_SNAPSHOTS 32
#define NAME_LEN 16
#define TOKEN_MAX 12

typedef enum { ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_NOT_FOUND, ST_DUP,
    ST_FUEL, ST_AMMO, ST_DOWN, ST_ROLLBACK, ST_UNKNOWN } StatusCode;

typedef struct {
    char ident[NAME_LEN];
    char role[NAME_LEN];
    char status[NAME_LEN];
    int64_t hp;
    int64_t fuel;
    int64_t ammo;
    int64_t score;
    int64_t sorties;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int count;
    int64_t operations;
    int64_t sorties;
    int64_t rollbacks;
} Registry;

typedef struct {
    Registry snaps[MAX_SNAPSHOTS];
    int depth;
    char labels[MAX_SNAPSHOTS][12];
} Journal;

typedef struct {
    Registry repo;
    Journal journal;
} Engine;

int lex_split(char *line, char **tokens, int max_tokens);
int lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_name(const char *text, char out[NAME_LEN], int upper);
int lex_ident(const char *text, char out[NAME_LEN]);
int lex_role(const char *text, char out[NAME_LEN]);
int lex_status(const char *text, char out[NAME_LEN]);
int lex_filter_pair(const char *token, char key[NAME_LEN], char val[NAME_LEN]);

StatusCode dom_build_unit(const char *ident, const char *role, int64_t hp,
    int64_t fuel, int64_t ammo, Unit *out);
void dom_refresh(Unit *unit);
int64_t dom_engage(Unit *unit, int64_t threat);
void dom_supply(Unit *unit, int64_t fuel, int64_t ammo);

void reg_init(Registry *reg);
Unit *reg_find(Registry *reg, const char *ident);
int reg_add(Registry *reg, const Unit *unit);
int reg_ordered(Registry *reg, Unit **rows, int max_rows);
void reg_counts(Registry *reg, int64_t out[3]);
void reg_clone(Registry *dst, const Registry *src);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Registry *reg, const char *label);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps);

StatusCode ops_deploy(Registry *reg, Journal *journal, char **args, int nargs);
StatusCode ops_engage(Registry *reg, Journal *journal, char **args, int nargs);
StatusCode ops_supply(Registry *reg, Journal *journal, char **args, int nargs);

void srch_filter(Registry *reg, const char *role, const char *status,
    int has_score, int64_t min_score);
void srch_leaderboard(Registry *reg, int64_t limit);
void srch_render(const Unit *unit);

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
} Summary;

Summary met_summarize(int64_t *values, int count);
void met_report(Registry *reg);
const char *met_status_code(StatusCode status);
#endif
