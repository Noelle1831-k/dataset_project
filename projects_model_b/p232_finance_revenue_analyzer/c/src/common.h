#ifndef REVENUE_COMMON_H
#define REVENUE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_SOURCES 128
#define MAX_PAIRS 16
#define MAX_LINE 512

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_ARG, ST_RANGE,
    ST_DUPLICATE, ST_NOT_FOUND, ST_STATE, ST_EMPTY
} StatusCode;

typedef struct {
    char id[33];
    char name[33];
    char category[16];
    int64_t target;
    int64_t revenue;
} Source;

typedef struct {
    Source items[MAX_SOURCES];
    int count;
} Registry;

typedef struct {
    Source items[MAX_SOURCES];
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    char key[33];
    char value[65];
} Pair;

typedef struct {
    char name[32];
    Pair pairs[MAX_PAIRS];
    int pair_count;
} Command;

typedef struct {
    Registry *reg;
    Journal journal;
} OperationEngine;

StatusCode lex_parse(const char *line, Command *out);
StatusCode lex_check(const Command *cmd, const char *const allowed[],
                     const char *const required[]);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_get(const Command *cmd, const char *key);
bool lex_has(const Command *cmd, const char *key);
const char *st_code(StatusCode status);

void dom_init(Source *source, const char *id, const char *name,
              const char *category, int64_t target);
StatusCode dom_build(const char *id, const char *name, const char *category,
                     int64_t target, Source *out);
void dom_clone(Source *dest, const Source *src);
int64_t dom_attainment(const Source *source);
bool dom_over_target(const Source *source);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Source *source);
int reg_find(const Registry *reg, const char *id);
int reg_remove(Registry *reg, const char *id);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);

void jrn_init(Journal *journal);
int jrn_remember(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, Registry *reg, int *remaining);
void jrn_free(Journal *journal);

int srch_compare(const void *left, const void *right);
int srch_filter(const Source *items, int count, const char *category,
                bool use_category, int64_t low, int64_t high,
                Source *out, int capacity);
int srch_best(const Source *items, int count);

void met_filter(const Source *rows, int count);
void met_report(const Source *sources, int count);

void ops_init(OperationEngine *engine, Registry *reg);
void ops_free(OperationEngine *engine);
StatusCode ops_execute(OperationEngine *engine, const Command *cmd);

#endif
