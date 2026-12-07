#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_USERS 64
#define MAX_LOGS 1024
#define MAX_SNAPS 512
#define MAX_PAIRS 8
#define MIN_GOAL 240
#define MAX_GOAL 720

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_FIELD, ST_RANGE,
    ST_EXISTS, ST_NOT_FOUND, ST_EMPTY, ST_ROLLBACK, ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[32];
    char value[80];
} Pair;

typedef struct {
    char command[16];
    Pair pairs[MAX_PAIRS];
    int npairs;
} Parsed;

typedef struct {
    char uid[17];
    int bed;
    int wake;
    int goal;
    int quality;
    int caffeine;
    int exercise;
    int logs;
    int last_date;
} User;

typedef struct {
    char uid[17];
    int date;
    int quality;
    int caffeine;
    int exercise;
} Log;

typedef struct {
    User users[MAX_USERS];
    int nusers;
    Log logs[MAX_LOGS];
    int nlogs;
    int version;
} Registry;

typedef struct {
    Registry state;
} Snapshot;

typedef struct {
    Snapshot snaps[MAX_SNAPS];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

const char *st_code(StatusCode status);
bool lex_blank(const char *line);
StatusCode lex_parse(const char *line, Parsed *out);
StatusCode lex_int(const char *text, int64_t *value);
StatusCode lex_range(const char *text, int64_t low, int64_t high, int64_t *value);
StatusCode lex_require(const Parsed *parsed, const char *required[], int nreq,
                       const char *allowed[], int nallow);
StatusCode lex_user(const char *text, char out[17]);
Pair *lex_pair(const Parsed *parsed, const char *key);

StatusCode dom_hhmm(const char *text, int *value);
void dom_hhmm_text(int value, char out[5]);
StatusCode dom_date(const char *text, int *value);
int dom_duration(int bed, int wake);
int dom_habit(int caffeine, int exercise);
int dom_score(const User *user);
const char *dom_advice(const User *user);
User dom_user(const char *uid, int bed, int wake, int goal);
Log dom_log(const char *uid, int date, int quality, int caffeine, int exercise);

void reg_init(Registry *registry);
User *reg_find(Registry *registry, const char *uid);
bool reg_add(Registry *registry, const User *user);
bool reg_remove(Registry *registry, const char *uid);
void reg_log(Registry *registry, const Log *entry);
void reg_copy(Registry *dst, const Registry *src);

void jrn_init(Journal *journal, Registry *registry);
void jrn_capture(Journal *journal, const Registry *registry);
bool jrn_available(const Journal *journal, int version);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int *version);

StatusCode ops_register(Engine *engine, const Parsed *parsed);
StatusCode ops_log(Engine *engine, const Parsed *parsed);
StatusCode ops_update(Engine *engine, const Parsed *parsed);
StatusCode ops_remove(Engine *engine, const Parsed *parsed);
StatusCode ops_rollback(Engine *engine, const Parsed *parsed);

StatusCode srch_query(Registry *registry, const Parsed *parsed);
StatusCode met_report(Registry *registry, const Parsed *parsed);

#endif
