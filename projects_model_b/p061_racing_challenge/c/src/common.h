#ifndef RACING_COMMON_H
#define RACING_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PARAMS 8
#define KEY_CAP 32
#define VALUE_CAP 64
#define ID_CAP 17
#define NAME_CAP 8
#define STATUS_CAP 9
#define LINE_CAP 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_RANGE,
    ST_UNKNOWN,
    ST_SYNTAX
} StatusCode;

typedef struct {
    int count;
    char keys[MAX_PARAMS][KEY_CAP];
    char values[MAX_PARAMS][VALUE_CAP];
} Params;

typedef struct {
    char id[ID_CAP];
    char track[NAME_CAP];
    char vehicle[NAME_CAP];
    int64_t skill;
    int64_t fuel;
    int64_t boost;
    int64_t progress;
    char status[STATUS_CAP];
    int64_t elapsed;
    int64_t finish_tick;
} Racer;

typedef struct {
    Racer *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Racer *racers;
    size_t count;
    int64_t tick;
} Frame;

typedef struct {
    Frame *frames;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t tick;
} Engine;

const char *lex_status_text(StatusCode code);
StatusCode lex_tokenize(const char *line, char *command, Params *params);
StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_id(const char *raw, const char **out);
StatusCode lex_parse_choice(const char *raw, const char *const *choices, int count,
                            const char **out);
StatusCode lex_require(const Params *params, const char *const *keys, int count);
StatusCode lex_reject_extra(const Params *params, const char *const *allowed, int count);
const char *lex_value(const Params *params, const char *key);

StatusCode dom_make_racer(const char *id, const char *track, const char *vehicle,
                          int64_t skill, int64_t fuel, int64_t boost, Racer *out);
bool dom_invariant(const Racer *racer);
bool dom_is_active(const Racer *racer);
int64_t dom_tick_power(Racer *racer);
void dom_advance_one(Racer *racer, int64_t tick);
void dom_format_racer(const Racer *racer, char *out, size_t cap);

StatusCode reg_init(Registry *reg);
void reg_free(Registry *reg);
void reg_clear(Registry *reg);
StatusCode reg_add(Registry *reg, const Racer *racer);
Racer *reg_get(Registry *reg, const char *id);
bool reg_contains(const Registry *reg, const char *id);
StatusCode reg_remove(Registry *reg, const char *id, Racer *removed);
size_t reg_count(const Registry *reg);
size_t reg_active_count(const Registry *reg);
size_t reg_finished_count(const Registry *reg);
StatusCode reg_snapshot(const Registry *reg, Racer **out, size_t *count);
StatusCode reg_replace(Registry *reg, const Racer *items, size_t count);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_clear(Journal *journal);
StatusCode jrn_record(Journal *journal, const Racer *racers, size_t count, int64_t tick);
size_t jrn_size(const Journal *journal);
StatusCode jrn_restore(Journal *journal, size_t steps, Frame *out);

StatusCode ops_init(Engine *engine);
void ops_free(Engine *engine);
StatusCode ops_register(Engine *engine, const Params *params);
StatusCode ops_tune(Engine *engine, const Params *params);
StatusCode ops_advance(Engine *engine, const Params *params);
StatusCode ops_remove(Engine *engine, const Params *params);
StatusCode ops_rollback(Engine *engine, const Params *params);

StatusCode srch_leaderboard(Registry *registry, const Params *params);
StatusCode met_report(Registry *registry, const Params *params, int64_t tick);

#endif
