#ifndef GUNNER_COMMON_H
#define GUNNER_COMMON_H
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

#define MAX_ENEMIES 8
#define MAX_PAIRS 8
#define MAX_LINES 32
#define MAX_LINE 240

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_RANGE,
    ST_NOT_INIT,
    ST_ALREADY_INIT,
    ST_NOT_FOUND,
    ST_DEAD,
    ST_AMMO,
    ST_SCORE,
    ST_EMPTY,
    ST_COMMAND
} StatusCode;

typedef struct {
    char key[20];
    char value[40];
} Pair;

typedef struct {
    bool present;
    bool valid;
    char command[20];
    Pair pairs[MAX_PAIRS];
    int pair_count;
} Request;

typedef struct {
    i64 eid;
    char kind[12];
    i64 x;
    i64 y;
    i64 hp;
    i64 max_hp;
    i64 bounty;
    char status[8];
} Enemy;

typedef struct {
    bool initialized;
    i64 level;
    i64 hp;
    i64 max_hp;
    i64 ammo;
    i64 score;
    i64 x;
    i64 y;
    i64 turn;
    i64 kills;
    i64 moves;
    i64 upgrades;
    i64 damage_dealt;
    i64 damage_level;
    i64 armor_level;
    i64 mag_level;
} RunState;

typedef struct {
    Enemy items[MAX_ENEMIES];
    int count;
    int positions[100];
} Registry;

typedef struct {
    RunState state;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} Snapshot;

typedef struct {
    Snapshot *items;
    size_t count;
    size_t capacity;
    i64 rollbacks;
} Journal;

typedef struct {
    StatusCode status;
    char lines[MAX_LINES][MAX_LINE];
    int count;
} Result;

typedef struct {
    RunState state;
    Registry registry;
    Journal journal;
} OperationEngine;

const char *st_code(StatusCode status);
void res_init(Result *result);
void res_fail(Result *result, StatusCode status);
void res_add(Result *result, const char *text);
void res_addf(Result *result, const char *format, ...);

char *lex_trim(char *text);
void lex_lower(char *text);
bool lex_decode_int(const char *text, i64 low, i64 high, i64 *out);
const char *req_get(const Request *request, const char *key);
bool req_validate(const Request *request, const char **required, int required_count,
                  const char **optional, int optional_count);
void lex_parse_request(const char *line, Request *request);

void dom_fresh_state(i64 level, i64 hp, i64 ammo, i64 score, RunState *state);
int dom_spawn(i64 level, Enemy *out, int *count);
i64 dom_clamp(i64 value, i64 low, i64 high);
bool dom_direction(const char *name, i64 *dx, i64 *dy);
bool dom_weapon(const char *name, i64 *base, i64 *cost);
bool dom_is_ability(const char *name);
i64 dom_upgrade_level(const RunState *state, const char *ability);
i64 dom_upgrade_cost(const char *ability, i64 level);
bool dom_apply_upgrade(RunState *state, const char *ability, i64 *new_level);

void reg_replace(Registry *registry, const Enemy *enemies, int count);
Enemy *reg_get(Registry *registry, i64 eid);
int reg_alive(Registry *registry, Enemy **out, int capacity);
int reg_dead(Registry *registry, Enemy **out, int capacity);
int reg_count_status(const Registry *registry, const char *status);
i64 reg_hp_total(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
bool jrn_record(Journal *journal, const RunState *state, const Registry *registry);
bool jrn_undo(Journal *journal, RunState *state, Enemy *enemies, int *enemy_count);
void jrn_free(Journal *journal);

void ops_engine_init(OperationEngine *engine);
Result ops_init(OperationEngine *engine, const Request *request);
Result ops_move(OperationEngine *engine, const Request *request);
Result ops_engage(OperationEngine *engine, const Request *request);
Result ops_upgrade(OperationEngine *engine, const Request *request);
Result ops_rollback(OperationEngine *engine, const Request *request);

Result srch_query(const RunState *state, Registry *registry, const Request *request);
Result met_report(const RunState *state, Registry *registry, const Journal *journal);
void met_enemy_line(const Enemy *enemy, char *buffer, size_t size);
i64 met_median(const i64 *values, int count);
i64 met_percentile(const i64 *values, int count, i64 percent);

#endif
