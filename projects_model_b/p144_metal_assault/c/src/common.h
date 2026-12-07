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

#define LEX_TOKEN_MAX 32
#define LEX_MAX_TOKENS 12
#define MAX_UNITS 512
#define MAX_JOURNAL 4096
#define ID_MAX 16

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_INT, ST_RANGE, ST_BAD_ID, ST_BAD_ROLE,
    ST_DUP_ID, ST_FULL, ST_NOT_FOUND, ST_SAME_ID, ST_KIA,
    ST_TARGET_DOWN, ST_UNKNOWN, ST_BAD_FIELD, ST_BAD_VALUE, ST_EMPTY
} StatusCode;

typedef struct {
    char eid[ID_MAX + 1];
    char role[8];
    int64_t hp;
    int64_t atk;
    int64_t kills;
    int status;
} Unit;

typedef struct {
    Unit items[MAX_UNITS];
    int count;
    int64_t capacity;
} Registry;

typedef struct {
    int64_t capacity;
    int n;
    Unit *rows;
} Snapshot;

typedef struct {
    Snapshot *items;
    int size;
    int cap;
} Journal;

typedef struct {
    Registry repo;
    Journal journal;
} Engine;

int lex_split(char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens);
StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_valid_id(const char *text);
bool lex_role(const char *text, char *role);
StatusCode lex_key_value(const char *token, char *key, char *value);
const char *lex_status_name(StatusCode code);

int64_t dom_role_bonus(const char *role);
bool dom_make_unit(Unit *unit, const char *eid, const char *role,
                   int64_t hp, int64_t atk);
int64_t dom_score(const Unit *unit);
void dom_apply_damage(Unit *unit, int64_t damage);
const char *dom_status_name(const Unit *unit);

void reg_clear(Registry *reg, int64_t capacity);
Unit *reg_find(Registry *reg, const char *eid);
bool reg_add(Registry *reg, const Unit *unit);
bool reg_remove(Registry *reg, const char *eid);
int reg_count(const Registry *reg);
int64_t reg_capacity(const Registry *reg);
bool reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);
void reg_counts(const Registry *reg, int *total, int *active, int *kia);

void jrn_clear(Journal *journal);
bool jrn_record(Journal *journal, const Registry *reg);
int jrn_remaining(const Journal *journal);
int jrn_undo(Journal *journal, Registry *reg, int64_t steps);
void jrn_free(Journal *journal);

StatusCode ops_register(Engine *engine, const char *eid, const char *role,
                        int64_t hp, int64_t atk, char *out, size_t out_size);
StatusCode ops_engage(Engine *engine, const char *attacker, const char *target,
                      int64_t power, char *out, size_t out_size);
StatusCode ops_remove(Engine *engine, const char *eid, char *out, size_t out_size);
int jrn_safe_take(Journal *journal, Registry *reg, int64_t steps);
void ops_init(Engine *engine, int64_t capacity);
void ops_free(Engine *engine);

int srch_filter(const Unit *units, int n, const char *role, Unit *out, int max);
void srch_sort(Unit *units, int n);
int srch_top(Unit *units, int n, int64_t limit);
int srch_compare(const void *left, const void *right);

int64_t met_mean(int64_t total, int64_t count);
int64_t met_median(const Unit *units, int n);
void met_report(Unit *units, int n, int64_t top);
#endif
