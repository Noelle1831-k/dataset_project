#ifndef PIXEL_WARRIOR_COMMON_H
#define PIXEL_WARRIOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define MAX_LINE 1024
#define MAX_TOKENS 12
#define MAX_ARGS 8
#define KEY_LEN 32
#define VAL_LEN 64
#define NAME_LEN 16
#define WEAPON_LEN 16
#define LINE_LEN 256
#define MAX_OUT 72
#define MAX_ENEMIES 16
#define MAX_UPGRADE 9
#define CLEAR_BOUNTY 100

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[KEY_LEN];
    char value[VAL_LEN];
} ArgPair;

typedef struct {
    char command[32];
    ArgPair args[MAX_ARGS];
    int argc;
    bool empty;
    bool bad_syntax;
} ParsedLine;

typedef struct {
    char lines[MAX_OUT][LINE_LEN];
    int count;
} Output;

typedef struct {
    int64_t id;
    char name[NAME_LEN];
    int64_t hp;
    int64_t max_hp;
    int64_t def;
    int64_t damage;
    bool alive;
} Enemy;

typedef struct {
    int64_t level;
    char weapon[WEAPON_LEN];
    int64_t score;
    int64_t kills;
    int64_t turn;
    int64_t atk;
    int64_t def;
    int64_t spd;
} RunState;

typedef struct {
    Enemy items[MAX_ENEMIES];
    int count;
} Registry;

typedef struct {
    RunState state;
    Enemy items[MAX_ENEMIES];
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    RunState state;
    bool armed;
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    int64_t min_hp;
    char status[8];
    char sort[8];
    int64_t limit;
} FilterSpec;

void out_init(Output *out);
void out_add(Output *out, const char *fmt, ...);
void out_error(Output *out, const char *code);

void lex_split(const char *line, ParsedLine *out);
bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *value);
const char *lex_get(const ParsedLine *line, const char *key);
bool lex_exactly(const ParsedLine *line, const char **required, int req_count,
                 const char **optional, int opt_count);

int64_t dom_weapon_bonus(const char *weapon);
bool dom_is_stat(const char *stat);
int64_t dom_wave_size(int64_t level);
const char *dom_enemy_name(int64_t eid);
Enemy dom_make_enemy(int64_t eid, int64_t level);
int64_t dom_upgrade_cost(int64_t level);
int64_t dom_resolve_damage(int64_t power, const char *weapon, int64_t atk_level, int64_t defense);
int64_t dom_kill_bonus(int64_t max_hp);
int64_t dom_hp_pool(int64_t level);

void reg_reset(Registry *reg, int64_t level);
void reg_load(Registry *reg, const Enemy *items, int count);
Enemy *reg_get(Registry *reg, int64_t eid);
void reg_snapshot(const Registry *reg, Enemy *out, int *count);
int reg_alive_count(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_dispose(Journal *journal);
void jrn_clear(Journal *journal);
bool jrn_record(Journal *journal, const RunState *state, const Registry *registry);
bool jrn_rollback(Journal *journal, int64_t steps, Snapshot *out);

void ops_init(OperationEngine *eng);
void ops_dispose(OperationEngine *eng);
void ops_init_run(OperationEngine *eng, const ParsedLine *line, Output *out);
void ops_engage(OperationEngine *eng, const ParsedLine *line, Output *out);
void ops_upgrade(OperationEngine *eng, const ParsedLine *line, Output *out);
void ops_rollback(OperationEngine *eng, const ParsedLine *line, Output *out);

bool srch_parse_filter(const ParsedLine *line, FilterSpec *spec);
int srch_select(Registry *reg, const FilterSpec *spec, const Enemy **out, int cap);
int srch_leaderboard(const Registry *reg, const Enemy **out, int top);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_p90(const int64_t *values, int count);
void met_report(const OperationEngine *eng, const Enemy **ranked, int ranked_count, Output *out);

#endif
