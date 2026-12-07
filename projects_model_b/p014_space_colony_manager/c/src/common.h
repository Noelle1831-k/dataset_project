#ifndef COLONY_COMMON_H
#define COLONY_COMMON_H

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

#define MAX_STRUCTURES 32
#define MAX_HISTORY 700
#define MAX_EVENTS 8
#define MAX_LEX_ARGS 8
#define MAX_LINES 128
#define LINE_TEXT 160
#define ERR_TEXT 128
#define NAME_TEXT 24
#define KIND_TEXT 16
#define CMD_TEXT 48
#define PLANET_TEXT 12

typedef long long i64;
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    const char *name;
    i64 credits;
    i64 alloy;
    i64 food;
    i64 research;
    i64 pop;
    i64 morale;
} PlanetSpec;

typedef struct {
    const char *name;
    i64 credits;
    i64 alloy;
} BuildSpec;

typedef struct {
    int id;
    char kind[KIND_TEXT];
    int level;
} Structure;

typedef struct {
    char name[NAME_TEXT];
    char planet[PLANET_TEXT];
    i64 credits;
    i64 alloy;
    i64 food;
    i64 research;
    i64 pop;
    i64 morale;
    int turn;
    int built;
    int upgraded;
    int rollbacks;
    int alerts;
    int shortages;
    int overcrowded;
} ColonyState;

typedef struct {
    ColonyState state;
    Structure structures[MAX_STRUCTURES];
    int structure_count;
} Snapshot;

typedef struct {
    Structure items[MAX_STRUCTURES];
    int count;
    int next_id;
} Registry;

typedef struct {
    i64 seq;
    int turn;
    char action[KIND_TEXT];
    char detail[40];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    size_t event_count;
    Snapshot history[MAX_HISTORY];
    size_t history_count;
} Journal;

typedef struct {
    bool ready;
    ColonyState state;
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    bool blank;
    bool valid;
    char command[CMD_TEXT];
    int argc;
    char keys[MAX_LEX_ARGS][KIND_TEXT];
    char values[MAX_LEX_ARGS][64];
} LexResult;

typedef struct {
    char text[ERR_TEXT];
} Error;

typedef struct {
    int count;
    char lines[MAX_LINES][LINE_TEXT];
} LineBuffer;

void lines_reset(LineBuffer *out);
void lines_add(LineBuffer *out, const char *format, ...);
void err_clear(Error *err);
void err_set(Error *err, const char *code, const char *detail);
bool err_failed(const Error *err);

bool lex_parse_line(const char *text, LexResult *result);
bool lex_parse_int(const char *text, i64 low, i64 high, i64 *out);
bool lex_has(const LexResult *result, const char *key);
const char *lex_value(const LexResult *result, const char *key);
void lex_lower(char *text);
void lex_upper(char *text);

const PlanetSpec *dom_planet(const char *name);
const BuildSpec *dom_build(const char *kind);
void dom_state_init(ColonyState *state, const char *name, const char *planet);
bool dom_valid_name(const char *name);
i64 dom_structure_output(const char *kind, int level, const char *planet);
void dom_label(const Structure *item, char *out, size_t size);

void reg_init(Registry *reg);
void reg_restore(Registry *reg, const Structure *rows, int count);
const Structure *reg_get(const Registry *reg, const char *label);
Structure *reg_add(Registry *reg, const char *kind, int level);
int reg_count_kind(const Registry *reg, const char *kind);
i64 reg_capacity(const Registry *reg);
void reg_snapshot(const Registry *reg, Structure *rows, int *count);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, int turn, const char *action, const char *detail);
void jrn_push(Journal *journal, const Snapshot *snap);
bool jrn_rewind(Journal *journal, int steps, Snapshot *out);
int jrn_recent(const Journal *journal, Event *out, int limit);
i64 jrn_event_count(const Journal *journal);

void ops_init_engine(OperationEngine *engine);
bool ops_init_colony(OperationEngine *engine, const LexResult *args,
                     LineBuffer *out, Error *err);
bool ops_build(OperationEngine *engine, const LexResult *args,
               LineBuffer *out, Error *err);
bool ops_upgrade(OperationEngine *engine, const LexResult *args,
                 LineBuffer *out, Error *err);
bool ops_step(OperationEngine *engine, const LexResult *args,
              LineBuffer *out, Error *err);
bool ops_rollback(OperationEngine *engine, const LexResult *args,
                  LineBuffer *out, Error *err);

bool srch_filter(const Registry *reg, const char *planet,
                 const LexResult *args, LineBuffer *out, Error *err);
void met_render(const OperationEngine *engine, LineBuffer *out);

#endif
