#ifndef SOCIALSKILL_COMMON_H
#define SOCIALSKILL_COMMON_H

#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SKILL_COUNT 4
#define MAX_USERS 128
#define MAX_ARGS 4
#define MAX_TOKENS 12
#define MAX_LINES 64
#define LINE_SIZE 160
#define MAX_SNAPSHOTS 100
#define DEFAULT_GOAL 100
#define MAX_TOTAL 1000
#define BASIS 10000

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_ARGS,
    ST_VALUE,
    ST_RANGE,
    ST_EXISTS,
    ST_NOUSER,
    ST_EMPTY,
    ST_LIMIT,
    ST_HISTORY,
    ST_CMD
} StatusCode;

typedef struct User {
    char uid[25];
    char name[33];
    char focus[16];
    i64 points[SKILL_COUNT];
    i64 goals[SKILL_COUNT];
} User;

typedef struct Registry {
    User users[MAX_USERS];
    int count;
    i64 mutations;
} Registry;

typedef struct Snapshot {
    User users[MAX_USERS];
    int count;
} Snapshot;

typedef struct Journal {
    Snapshot slots[MAX_SNAPSHOTS];
    int len;
    int start;
} Journal;

typedef struct Args {
    char *keys[MAX_ARGS];
    char *values[MAX_ARGS];
    int count;
} Args;

typedef struct Lines {
    char text[MAX_LINES][LINE_SIZE];
    int count;
} Lines;

typedef struct OperationEngine {
    Registry *registry;
    Journal *journal;
} OperationEngine;

extern const char *const SKILL_NAMES[SKILL_COUNT];

const char *st_code(StatusCode status);
int lex_tokenize(char *line, char **tokens, int capacity);
char *args_get(const Args *args, const char *key);
int lex_parse_pairs(char **tokens, int ntokens, const char *const *required,
                    int nrequired, const char *const *optional, int noptional,
                    Args *args, StatusCode *status);
int lex_int(const char *raw, i64 *value, StatusCode *status);
int lex_id(const char *raw);
int lex_name(const char *raw);

int dom_skill_index(const char *raw);
void dom_create_user(User *user, const char *uid, const char *name, int focus);
i64 dom_skill_pct(i64 points, i64 goal);
i64 dom_total_points(const User *user);
i64 dom_total_goal(const User *user);
const char *dom_level(i64 total);
int dom_weakest_index(const User *user, i64 *pct);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *uid);
int reg_has(const Registry *registry, const char *uid);
User *reg_get(Registry *registry, const char *uid, StatusCode *status);
const User *reg_at(const Registry *registry, const char *uid, StatusCode *status);
StatusCode reg_add(Registry *registry, const User *user);
int reg_count(const Registry *registry);
i64 reg_total_points(const Registry *registry);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Registry *registry);
i64 jrn_rollback(Journal *journal, Registry *registry, i64 steps, StatusCode *status);

void out_addf(Lines *lines, const char *format, ...);
StatusCode ops_register(OperationEngine *engine, const Args *args, Lines *lines);
StatusCode ops_practice(OperationEngine *engine, const Args *args, Lines *lines);
StatusCode ops_goal(OperationEngine *engine, const Args *args, Lines *lines);
StatusCode ops_rollback(OperationEngine *engine, const Args *args, Lines *lines);

i64 srch_compatibility(const User *left, const User *right);
StatusCode srch_leaderboard(const Registry *registry, int skill, int limit, Lines *lines);
StatusCode srch_match(const Registry *registry, const char *uid, Lines *lines);

StatusCode met_report(const Registry *registry, const char *uid, Lines *lines);

#endif
