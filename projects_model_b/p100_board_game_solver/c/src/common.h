#ifndef BOARD_SOLVER_COMMON_H
#define BOARD_SOLVER_COMMON_H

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

#define MAX_UNITS 64
#define ID_CAP 10
#define TEAM_CAP 6
#define MAX_ARGS 8
#define MAX_RESPONSE_LINES 65
#define RESPONSE_LINE_CAP 160

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_FULL
} StatusCode;

typedef struct {
    int64_t rows;
    int64_t cols;
    int64_t budget;
    int64_t limit;
    int64_t goal_r;
    int64_t goal_c;
    int64_t energy;
    int64_t tick;
    char claimed_by[ID_CAP];
    char claimed_team[TEAM_CAP];
    bool ready;
} World;

typedef struct {
    char uid[ID_CAP];
    char team[TEAM_CAP];
    int64_t r;
    int64_t c;
    int64_t power;
    int64_t cost;
    int64_t moves;
    int64_t claimed;
} Unit;

typedef struct {
    World world;
    Unit units[MAX_UNITS];
    size_t count;
} Snapshot;

typedef struct {
    bool blank;
    char command[16];
    char keys[MAX_ARGS][16];
    char values[MAX_ARGS][64];
    int arg_count;
    const char *err;
} Parsed;

typedef struct {
    const char *err;
    int count;
    char lines[MAX_RESPONSE_LINES][RESPONSE_LINE_CAP];
} Response;

typedef struct {
    Unit items[MAX_UNITS];
    size_t count;
} Registry;

typedef struct {
    Snapshot *items;
    size_t count;
    size_t capacity;
    size_t cursor;
} Journal;

typedef struct {
    World world;
    Registry registry;
    Journal journal;
} OperationEngine;

void res_init(Response *response);
void res_error(Response *response, const char *code);
bool res_add(Response *response, const char *format, ...);

void lex_parse_line(const char *line, Parsed *out);
bool lex_has(const Parsed *parsed, const char *key);
const char *lex_get(const Parsed *parsed, const char *key);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_parse_word(const char *text, char *out, size_t capacity);
bool lex_parse_team(const char *text, char *out, size_t capacity);
const char *lex_check_required(const Parsed *parsed, const char *const *keys, size_t count);
const char *lex_check_allowed(const Parsed *parsed, const char *const *keys, size_t count);

World dom_default_world(void);
bool dom_in_bounds(const World *world, int64_t r, int64_t c);
int64_t dom_score(const Unit *unit, const World *world);
StatusCode dom_validate_unit(const Unit *unit);

void reg_init(Registry *registry);
void reg_clear(Registry *registry);
bool reg_add(Registry *registry, const Unit *unit);
Unit *reg_get(Registry *registry, const char *uid);
const Unit *reg_get_const(const Registry *registry, const char *uid);
bool reg_occupied(const Registry *registry, int64_t r, int64_t c, const char *ignore);
size_t reg_ordered(const Registry *registry, Unit *out);
size_t reg_snapshot(const Registry *registry, Unit *out);
void reg_restore(Registry *registry, const Unit *units, size_t count);
size_t reg_count(const Registry *registry);
size_t reg_team_count(const Registry *registry, const char *team);

void jrn_init(Journal *journal);
void jrn_reset(Journal *journal, const Snapshot *snapshot);
bool jrn_record(Journal *journal, const Snapshot *snapshot);
size_t jrn_available(const Journal *journal);
const char *jrn_undo(Journal *journal, size_t steps, Snapshot *out);
void jrn_free(Journal *journal);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
void ops_snapshot(const OperationEngine *engine, Snapshot *out);
void ops_restore(OperationEngine *engine, const Snapshot *snapshot);
void ops_initialize(OperationEngine *engine, const Parsed *parsed, Response *response);
void ops_add(OperationEngine *engine, const Parsed *parsed, Response *response);
void ops_move(OperationEngine *engine, const Parsed *parsed, Response *response);
void ops_undo(OperationEngine *engine, const Parsed *parsed, Response *response);

void srch_filter(OperationEngine *engine, const Parsed *parsed, Response *response);
void srch_rank(OperationEngine *engine, const Parsed *parsed, Response *response);
int64_t met_median(int64_t *values, size_t count);
void met_report(OperationEngine *engine, const Parsed *parsed, Response *response);
void met_unit_report(OperationEngine *engine, const Parsed *parsed, Response *response);

#endif
