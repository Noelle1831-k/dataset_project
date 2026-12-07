#ifndef CONQUEST_COMMON_H
#define CONQUEST_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_WORDS 12
#define WORD_LEN 32
#define HISTORY_MAX 1000
#define C_ID_MIN 1
#define C_ID_MAX 99999
#define C_GARRISON_MAX 1000000
#define C_RESOURCE_MAX 1000000
#define C_TECH_MAX 5000
#define C_OWNER_MAX 2
#define C_TROOP_MIN 1
#define C_TROOP_MAX 200000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { LEX_OK = 0, LEX_SYNTAX, LEX_RANGE, LEX_EMPTY } LexStatus;

typedef struct {
    char words[MAX_WORDS][WORD_LEN];
    int count;
} TokenList;

typedef struct {
    int64_t pid;
    char terrain[8];
    int64_t owner;
    int64_t garrison;
    int64_t resource;
    int64_t tech;
} Province;

typedef struct {
    Province *items;
    size_t count;
    size_t cap;
} Registry;

typedef struct {
    Province *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    size_t count;
    size_t cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    int ok;
    const char *code;
    char line[192];
} OpResult;

typedef struct {
    bool has_owner;
    bool has_terrain;
    bool has_min_garrison;
    bool has_max_garrison;
    bool has_min_resource;
    bool has_max_resource;
    bool has_min_tech;
    bool has_max_tech;
    int64_t owner;
    char terrain[8];
    int64_t min_garrison;
    int64_t max_garrison;
    int64_t min_resource;
    int64_t max_resource;
    int64_t min_tech;
    int64_t max_tech;
} FilterSpec;

typedef struct {
    int64_t garrison;
    int64_t resource;
    int64_t tech;
} Totals;

LexStatus lex_tokenize(const char *line, TokenList *out);
void lex_uppercase(char *word);
LexStatus lex_bounded_int(const char *token, int64_t low, int64_t high,
                          int64_t *out);
LexStatus lex_split_pair(const char *token, char *key, char *value);

const char *dom_decode_terrain(const char *token, char *out);
const char *dom_build_province(int64_t pid, const char *terrain,
                               int64_t garrison, int64_t resource,
                               int64_t tech, int64_t owner, Province *out);
int64_t dom_score(const Province *province);
int64_t dom_multiplier(const char *terrain);
bool dom_troops_ok(int64_t troops);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_contains(const Registry *reg, int64_t pid);
bool reg_add(Registry *reg, const Province *province);
Province *reg_require(Registry *reg, int64_t pid, StatusCode *status);
bool reg_capture(Registry *reg, Snapshot *snapshot);
bool reg_restore(Registry *reg, const Snapshot *snapshot);
void snapshot_free(Snapshot *snapshot);
void reg_owner_rollup(const Registry *reg, int64_t rows[3][2]);
Totals reg_totals(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, Registry *registry);
int jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                 size_t *depth);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
void ops_register(OperationEngine *engine, const TokenList *tokens,
                  OpResult *result);
void ops_muster(OperationEngine *engine, const TokenList *tokens,
                OpResult *result);
void ops_march(OperationEngine *engine, const TokenList *tokens,
               OpResult *result);

const char *srch_decode_filter(const TokenList *tokens, int first,
                               FilterSpec *spec);
bool srch_matches(const Province *province, const FilterSpec *spec);
int srch_render_filter(Registry *registry, const TokenList *tokens, int first,
                       const char **error);
void srch_top(const Registry *registry, size_t limit, Province **out,
              size_t *count);

void met_render_report(Registry *registry, const Province *ranked,
                       size_t ranked_count);

#endif
