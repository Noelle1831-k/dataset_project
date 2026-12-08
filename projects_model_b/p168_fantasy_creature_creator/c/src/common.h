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

#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 32
#define MAX_TEXT_LEN 16
#define MAX_LINE 4096
#define LINE_BUFFER 8192
#define MAX_ITEMS 256
#define JOURNAL_DEPTH 64
#define NAME_LEN 24
#define TIER_MIN 1
#define TIER_MAX 9
#define PATTERN_MAX 5
#define HUE_MAX 359
#define SCORE_CEILING 1000000000
#define SORT_SCORE 0
#define SORT_RARITY 1
#define SORT_GEN 2

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    ERR_NONE = 0,
    ERR_SYNTAX,
    ERR_ARG,
    ERR_RANGE,
    ERR_DUP,
    ERR_FULL,
    ERR_NOTFOUND,
    ERR_ROLLBACK
} ErrCode;

typedef struct {
    char key[MAX_TOKEN_LEN];
    char value[MAX_TOKEN_LEN];
} Field;

typedef struct {
    char verb[MAX_TOKEN_LEN];
    Field fields[MAX_TOKENS];
    int count;
} ParsedLine;

typedef struct {
    const char *name;
    int64_t base_hue;
    const char *favored;
} SpeciesInfo;

typedef struct {
    char cid[NAME_LEN];
    char name[NAME_LEN];
    char species[NAME_LEN];
    int64_t head;
    int64_t body;
    int64_t wings;
    int64_t tail;
    int64_t pattern;
    int64_t hue;
    int64_t gen;
} Creature;

typedef struct {
    Creature items[MAX_ITEMS];
    char order[MAX_ITEMS][NAME_LEN];
    int count;
} Snapshot;

typedef struct {
    Creature items[MAX_ITEMS];
    char order[MAX_ITEMS][NAME_LEN];
    int count;
    int capacity;
} Registry;

typedef struct {
    Snapshot entries[JOURNAL_DEPTH];
    int depth;
    int max_depth;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    const char *cid;
    const char *species;
    bool has_min;
    int64_t min_score;
    bool has_max;
    int64_t max_score;
    int sort_key;
    bool descending;
    int64_t limit;
} FilterOptions;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t min;
    int64_t max;
    int64_t outliers;
} MetStats;

typedef struct {
    char name[NAME_LEN];
    int64_t count;
} SpCount;

const char *err_name(ErrCode code);

ErrCode lex_parse_line(const char *raw, ParsedLine *out);
const char *lex_text(const ParsedLine *line, const char *key);
ErrCode lex_demand_int(const ParsedLine *line, const char *key, int64_t low,
                       int64_t high, int64_t *out);
ErrCode lex_opt_int(const ParsedLine *line, const char *key, int64_t low,
                    int64_t high, bool *present, int64_t *out);
ErrCode lex_demand_text(const ParsedLine *line, const char *key, const char **out);
ErrCode lex_opt_text(const ParsedLine *line, const char *key, const char **out);
bool lex_token_ok(const char *value);
ErrCode lex_require_keys(const ParsedLine *line, const char *const *allowed,
                         int allowed_count);

const SpeciesInfo *dom_species(const char *name);
bool dom_species_known(const char *name);
bool dom_part_known(const char *part);
int64_t dom_part_tier(const Creature *creature, const char *part);
void dom_raise_tier(Creature *creature, const char *part);
void dom_clone(Creature *dst, const Creature *src);
int64_t dom_symmetry_bp(const Creature *creature);
int64_t dom_hue_bp(const Creature *creature);
int64_t dom_power(const Creature *creature);
int64_t dom_rarity(const Creature *creature);
int64_t dom_score(const Creature *creature);
void dom_describe(const Creature *creature, char *out, size_t cap);

void reg_init(Registry *reg, int capacity);
bool reg_has(const Registry *reg, const char *cid);
Creature *reg_find(Registry *reg, const char *cid);
bool reg_full(const Registry *reg);
int reg_count(const Registry *reg);
void reg_add(Registry *reg, const Creature *creature);
bool reg_remove(Registry *reg, const char *cid);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *state);

void jrn_init(JournalLog *journal, int max_depth);
void jrn_record(JournalLog *journal, const Snapshot *state);
int jrn_depth(const JournalLog *journal);
int jrn_undo(JournalLog *journal, Registry *reg, int64_t steps);

ErrCode ops_create(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);
ErrCode ops_evolve(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);
ErrCode ops_remove(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);
ErrCode ops_rollback(OperationEngine *engine, const ParsedLine *line, char *out, size_t cap);

int srch_parse_sort(const char *name);
int srch_select(const Creature *items, int count, const FilterOptions *options,
                int *out_index, int out_cap);
int srch_leaderboard(const Creature *items, int count, int64_t k,
                     int *out_index, int out_cap);

void met_evaluate(const Creature *items, int count, MetStats *out);
int met_species_counts(const Creature *items, int count, SpCount *out, int cap);
void met_format(const MetStats *stats, const SpCount *counts, int count, char *out,
                size_t cap);

#endif
