#ifndef EMPIRE_COMMON_H
#define EMPIRE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define EMP_MAX_ID 16
#define EMP_MAX_TYPE 16
#define EMP_MAX_BUILDINGS 24
#define EMP_MAX_LEVEL 3
#define EMP_MAX_TURNS 10
#define EMP_MAX_KEYS 8
#define EMP_MAX_HISTORY 64
#define EMP_MAX_RESOURCE 1000000000LL
#define EMP_MAX_ARMY 500000LL

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
    ST_STATE, ST_CONFLICT, ST_LIMIT, ST_RESOURCE, ST_UNKNOWN
} StatusCode;

typedef struct {
    int64_t gold;
    int64_t food;
    int64_t score;
    int64_t food_yield;
    int64_t gold_yield;
} BuildSpec;

typedef struct {
    char id[EMP_MAX_ID];
    char type[EMP_MAX_TYPE];
    int level;
    int64_t built_turn;
} Building;

typedef struct {
    int64_t turn;
    int64_t gold;
    int64_t food;
    int64_t army;
    Building buildings[EMP_MAX_BUILDINGS];
    int nbuild;
    int64_t raids;
    int64_t wins;
    int64_t losses;
    int64_t alerts;
} Snapshot;

typedef struct {
    int active;
    int64_t turn;
    int64_t gold;
    int64_t food;
    int64_t army;
    Building buildings[EMP_MAX_BUILDINGS];
    int nbuild;
    int64_t raids;
    int64_t wins;
    int64_t losses;
    int64_t alerts;
} Registry;

typedef struct {
    Snapshot snaps[EMP_MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    char key[25];
    char value[41];
} Token;

typedef struct {
    char command[24];
    Token tokens[EMP_MAX_KEYS];
    int ntoken;
    char error[16];
    int blank;
} ParsedLine;

typedef struct {
    StatusCode code;
    char text[256];
} OpResult;

int lex_parse(const char *line, ParsedLine *out);
const char *lex_value(const ParsedLine *line, const char *key);
bool lex_uint(const ParsedLine *line, const char *key, int64_t minimum,
              int64_t maximum, int64_t *out);
bool lex_uint_default(const ParsedLine *line, const char *key, int64_t minimum,
                      int64_t maximum, int64_t fallback, int64_t *out);
bool lex_keys_only(const ParsedLine *line, const char *const *allowed, int nallowed);

bool dom_valid_id(const char *value);
bool dom_valid_type(const char *value);
BuildSpec dom_spec(const char *kind);
int64_t dom_building_score(const Building *building);
int64_t dom_raid_defense(const char *target);

void reg_reset(Registry *reg, int64_t gold, int64_t food, int64_t army);
Building *reg_lookup(Registry *reg, const char *build_id);
Building *reg_add(Registry *reg, const char *build_id, const char *kind);
int reg_count(const Registry *reg);
int reg_type_count(const Registry *reg, const char *kind);
int reg_barracks_count(const Registry *reg);
int reg_total_levels(const Registry *reg);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_load(Registry *reg, const Snapshot *snap);

void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const Snapshot *snap);
bool jrn_take(Journal *journal, int steps, Snapshot *out);

void ops_mark(Registry *reg, Journal *journal);
OpResult ops_init(Registry *reg, Journal *journal, const ParsedLine *line);
OpResult ops_build(Registry *reg, Journal *journal, const ParsedLine *line);
OpResult ops_recruit(Registry *reg, Journal *journal, const ParsedLine *line);
OpResult ops_raid(Registry *reg, Journal *journal, const ParsedLine *line);
OpResult ops_step(Registry *reg, Journal *journal, const ParsedLine *line);
OpResult ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line);

int srch_filter(const Registry *reg, const char *kind, int min_level,
                Building *out, int capacity);
int srch_rank(const Registry *reg, int top, Building *out, int capacity);
int srch_range(const Registry *reg, int low_level, int high_level,
               Building *out, int capacity);

typedef struct {
    int count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int high;
    int64_t score;
    int64_t power;
} Metrics;

Metrics met_compute(const Registry *reg);
void met_state(const Registry *reg, char *out, size_t size);
void met_stats(const Registry *reg, char *out, size_t size);
void met_filter(const Registry *reg, const char *kind, int min_level,
                char *out, size_t size);
void met_rank(const Registry *reg, int top, char *out, size_t size);
const char *ops_error(StatusCode code);
#endif
