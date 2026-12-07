#ifndef CUSTOMFIT_COMMON_H
#define CUSTOMFIT_COMMON_H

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

#define MAX_LINE 512
#define MAX_USERS 64
#define MAX_SESSIONS 7
#define MAX_ARGS 16
#define MAX_OUTPUT 64
#define JOURNAL_CAP 64
#define MAX_ID 16
#define MAX_ROUTINE 96

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_FIELD,
    ST_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    const char *code;
    const char *name;
    const char *focus;
    int min_level;
    int equipment;
    int load;
} Exercise;

typedef struct {
    int day;
    int minutes;
    int64_t load;
    char routine[MAX_ROUTINE];
} Session;

typedef struct {
    bool exists;
    char plan_id[8];
    int revision;
    int n_sessions;
    Session sessions[MAX_SESSIONS];
    int rest_days;
    int weekly_minutes;
    int64_t total_load;
} Plan;

typedef struct {
    char id[MAX_ID + 1];
    int level;
    char goal[32];
    int days;
    int minutes;
    char equipment[16];
    int adherence;
    int revision;
    bool used;
    Plan plan;
} User;

typedef struct {
    User users[MAX_USERS];
    int n_users;
    int next_plan;
} Registry;

typedef struct {
    Registry registry;
} Snapshot;

typedef struct {
    Snapshot entries[JOURNAL_CAP];
    int count;
} Journal;

typedef struct {
    char key[32];
    char value[256];
} Arg;

typedef enum { LK_BLANK, LK_COMMAND, LK_ERROR } LineKind;

typedef struct {
    LineKind kind;
    char command[32];
    Arg args[MAX_ARGS];
    int n_args;
    char code[16];
} ParsedLine;

typedef struct {
    char lines[MAX_OUTPUT][MAX_LINE];
    int count;
} LineSink;

typedef struct {
    Registry repo;
    Journal *journal;
} OperationEngine;

void linebuf_add(LineSink *sink, const char *format, ...);

void lex_parse(const char *text, ParsedLine *out);
bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *value);
bool lex_choice(const char *raw, const char *const *choices, int count, char *out, size_t cap);
bool lex_valid_id(const char *raw);
const char *lex_arg(const ParsedLine *line, const char *key);

const Exercise *dom_catalog(int *count);
const Exercise *dom_find(const char *code);
int dom_equipment_rank(const char *equipment);
int dom_seed(const char *user_id);
int dom_eligible(const char *goal, int level, const char *equipment,
                 Exercise *out, int capacity);
void dom_build_user(User *user, const char *id, int level, const char *goal,
                    int days, int minutes, const char *equipment, int adherence);
StatusCode dom_build_plan(User *user, const char *plan_id, Plan *plan);

void reg_init(Registry *registry);
User *reg_get(Registry *registry, const char *id);
bool reg_has(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const User *user);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
void reg_snapshot(const Registry *registry, Registry *copy);
void reg_restore(Registry *registry, const Registry *snapshot);

Journal *jrn_create(void);
void jrn_destroy(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
void ops_execute(OperationEngine *engine, const ParsedLine *line, LineSink *sink);

void srch_filter(Registry *registry, const ParsedLine *line, LineSink *sink);
void srch_leaderboard(Registry *registry, const ParsedLine *line, LineSink *sink);
void met_report(Registry *registry, const ParsedLine *line, LineSink *sink);

#endif
