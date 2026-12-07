#ifndef FC_COMMON_H
#define FC_COMMON_H
#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXERCISES 96
#define MAX_CLIENTS 96
#define MAX_SESSIONS 64
#define HISTORY_DEPTH 16
#define MAX_TOKENS 12
#define MAX_OUT_LINES 128
#define MAX_OUT_LEN 512

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_KEY, ST_DUP_KEY, ST_MISSING, ST_TOO_MANY, ST_BAD_ARG,
    ST_RANGE, ST_DUP, ST_NOT_FOUND, ST_NOT_ELIGIBLE, ST_NO_EXERCISES, ST_NO_HISTORY,
    ST_UNKNOWN_CMD, ST_LIMIT
} StatusCode;

const char *st_code(StatusCode code);

typedef struct {
    char key[16];
    char value[32];
} Token;

typedef struct {
    char command[32];
    Token tokens[MAX_TOKENS];
    int ntokens;
} Line;

typedef struct {
    char items[MAX_OUT_LINES][MAX_OUT_LEN];
    int count;
} Lines;

StatusCode lex_line(const char *text, Line *line);
const char *lex_value(const Line *line, const char *key);
StatusCode lex_require(const Line *line, const char *needed, const char *optional);
StatusCode lex_int(const Line *line, const char *key, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const Line *line, const char *key, char *out, size_t cap);
StatusCode lex_enum(const Line *line, const char *key, const char *const names[], int count, int *out);

typedef enum { MUS_CHEST, MUS_BACK, MUS_LEGS, MUS_CORE, MUS_ARMS, MUS_CARDIO, MUS_COUNT } Muscle;
typedef enum { GOAL_STRENGTH, GOAL_FATLOSS, GOAL_ENDURANCE, GOAL_MOBILITY, GOAL_COUNT } Goal;
typedef enum { EQ_NONE, EQ_DB, EQ_BAR, EQ_MACH, EQ_CARDIO, EQ_ANY } Equip;

extern const char *const MUSCLE_NAMES[MUS_COUNT];
extern const char *const GOAL_NAMES[GOAL_COUNT];
extern const char *const EQUIP_NAMES[6];

typedef struct {
    char id[16];
    char name[24];
    Muscle muscle;
    int level;
    Equip equip;
    int dur;
} Exercise;

typedef struct {
    char id[16];
    Goal goal;
    int level;
    Equip equip;
    int minutes;
    int64_t sessions[MAX_SESSIONS];
    int nsessions;
    int count;
    int64_t total;
    int64_t best;
    int64_t muscles[MUS_COUNT];
    bool has_plan;
    int plan_weeks;
    int plan_days;
    int64_t plan_total;
} Client;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int nex;
    Client clients[MAX_CLIENTS];
    int nclients;
} Registry;

typedef struct {
    Registry state;
    int step;
} Snapshot;

typedef struct {
    Snapshot items[HISTORY_DEPTH + 1];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal journal;
    int step;
} Engine;

StatusCode dom_build_exercise(const Line *line, Exercise *out);
StatusCode dom_build_client(const Line *line, Client *out);
bool dom_compatible(const Client *client, const Exercise *exercise);
const char *dom_muscle_name(Muscle muscle);
const char *dom_goal_name(Goal goal);
const char *dom_equip_name(Equip equip);
int dom_focus_cycle(Goal goal, const Muscle **out);
void dom_prescription(Goal goal, int *sets, int *reps);

Exercise *reg_find_exercise(Registry *reg, const char *id);
Client *reg_find_client(Registry *reg, const char *id);
int reg_exercise_count(const Registry *reg);
int reg_client_count(const Registry *reg);
int64_t reg_total_volume(const Registry *reg);

StatusCode jrn_push(Journal *journal, const Registry *state, int step);
StatusCode jrn_pop(Journal *journal, Snapshot *out);

StatusCode ops_register(Engine *eng, const Line *line, Lines *out);
StatusCode ops_addex(Engine *eng, const Line *line, Lines *out);
StatusCode ops_removeex(Engine *eng, const Line *line, Lines *out);
StatusCode ops_plan(Engine *eng, const Line *line, Lines *out);
StatusCode ops_log(Engine *eng, const Line *line, Lines *out);
StatusCode ops_rollback(Engine *eng, const Line *line, Lines *out);

StatusCode srch_render(const Registry *reg, const Line *line, Lines *out);
StatusCode srch_board(const Registry *reg, const Line *line, Lines *out);
StatusCode met_render(const Client *client, Lines *out);

void out_reset(Lines *out);
void out_add(Lines *out, const char *fmt, ...);
#endif
