#ifndef SNIPER_COMMON_H
#define SNIPER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 15
#define SNIPER_LINE_MAX 512
#define SNIPER_ARG_MAX 8
#define ARG_KEY_MAX 12
#define ARG_VALUE_MAX 64
#define MAX_TARGETS 128
#define MAX_SNAPSHOTS 256
#define RES_MAX_LINES 130
#define RES_LINE_MAX 160
#define ERROR_MAX 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    TS_ACTIVE = 0,
    TS_ELIMINATED = 1
} TargetState;

typedef enum {
    MS_ACTIVE = 0,
    MS_FAILED = 1,
    MS_COMPLETED = 2
} MissionState;

typedef struct {
    char key[ARG_KEY_MAX + 1];
    char value[ARG_VALUE_MAX + 1];
} Arg;

typedef struct {
    char command[16];
    Arg args[SNIPER_ARG_MAX];
    int argc;
} LexLine;

typedef struct {
    int count;
    char lines[RES_MAX_LINES][RES_LINE_MAX];
} Response;

typedef struct {
    char ident[ID_MAX + 1];
    int64_t distance;
    int64_t threat;
    int64_t priority;
    int64_t armor;
    int64_t hp;
    int64_t shots;
    int64_t best;
    TargetState state;
} Target;

typedef struct {
    bool initialized;
    int64_t difficulty;
    int64_t wind;
    int64_t visibility;
    int64_t ammo;
    int64_t seed;
    int64_t shots;
    int64_t hits;
    int64_t misses;
    int64_t kills;
    int64_t score;
    int64_t exposure;
    MissionState state;
} Mission;

typedef struct {
    Target items[MAX_TARGETS];
    int count;
    int64_t added;
    int64_t eliminated;
} Registry;

typedef struct {
    char label[16];
    Mission mission;
    Registry registry;
} Snapshot;

typedef struct {
    Snapshot snaps[MAX_SNAPSHOTS];
    int head;
    int count;
} Journal;

typedef struct {
    Mission mission;
    Registry registry;
    Journal journal;
} Engine;

StatusCode lex_parse_line(const char *raw, LexLine *line, char *err, size_t err_cap);
StatusCode lex_parse_integer(const char *text, int64_t *value, char *err, size_t err_cap);
const char *lex_find(const LexLine *line, const char *key);
StatusCode lex_require_int(const LexLine *line, const char *key, int64_t low,
                           int64_t high, int64_t *value, char *err, size_t err_cap);
StatusCode lex_optional_int(const LexLine *line, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *value,
                            char *err, size_t err_cap);
StatusCode lex_require_text(const LexLine *line, const char *key, size_t limit,
                            const char **value, char *err, size_t err_cap);
StatusCode lex_optional_text(const LexLine *line, const char *key,
                             const char *fallback, size_t limit,
                             const char **value, char *err, size_t err_cap);
StatusCode lex_ensure_keys(const LexLine *line, const char *const *allowed, int count,
                           char *err, size_t err_cap);
StatusCode lex_require_no_args(const LexLine *line, char *err, size_t err_cap);

bool dom_valid_ident(const char *text);
int64_t dom_max_hp(int64_t armor);
StatusCode dom_build_target(const char *ident, int64_t distance, int64_t threat,
                            int64_t priority, int64_t armor, Target *target,
                            char *err, size_t err_cap);
int64_t dom_ident_checksum(const char *ident);
const char *dom_target_label(TargetState state);
const char *dom_mission_label(MissionState state);
Mission dom_make_mission(void);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Target *target, char *err, size_t err_cap);
Target *reg_find(Registry *registry, const char *ident);
Target *reg_require(Registry *registry, const char *ident, char *err, size_t err_cap);
int reg_active_count(const Registry *registry);
int reg_total(const Registry *registry);
void reg_mark_eliminated(Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *label, const Mission *mission,
                const Registry *registry);
StatusCode jrn_undo(Journal *journal, Mission *mission, Registry *registry,
                    char *label, size_t label_cap, char *err, size_t err_cap);

void ops_engine_init(Engine *engine);
StatusCode ops_initialize(Engine *engine, const LexLine *line, Response *response,
                          char *err, size_t err_cap);
StatusCode ops_add_target(Engine *engine, const LexLine *line, Response *response,
                          char *err, size_t err_cap);
StatusCode ops_engage(Engine *engine, const LexLine *line, Response *response,
                      char *err, size_t err_cap);
StatusCode ops_undo(Engine *engine, const LexLine *line, Response *response,
                    char *err, size_t err_cap);
StatusCode ops_report(const Engine *engine, const LexLine *line, Response *response,
                      char *err, size_t err_cap);

StatusCode srch_execute(const Registry *registry, const LexLine *line,
                        Response *response, char *err, size_t err_cap);

void out_add_line(Response *response, const char *line);
void met_render_row(char *buffer, size_t cap, const char *prefix, const Target *target);
StatusCode met_summarize(const Registry *registry, const LexLine *line,
                         Response *response, char *err, size_t err_cap);

#endif
