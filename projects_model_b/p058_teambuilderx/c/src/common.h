#ifndef TEAMBUILDERX_COMMON_H
#define TEAMBUILDERX_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define MAX_LINE 1024
#define MAX_PLAYERS 160
#define MAX_JOURNAL 640
#define OUT_SIZE 1024
#define TOP_TEXT 256
#define TEAM_BUDGET 100000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_BAD_TYPE,
    ST_BAD_SYNTAX,
    ST_RANGE,
    ST_UNKNOWN,
    ST_DUPLICATE,
    ST_FUNDS,
    ST_NO_ROSTER
} StatusCode;

typedef struct {
    char ident[16];
    char sport[16];
    char role[16];
    int64_t rating;
    int64_t salary;
    int64_t sessions;
} Athlete;

typedef struct {
    int64_t budget;
    Athlete players[MAX_PLAYERS];
    int count;
} Registry;

typedef struct {
    int64_t budget;
    Athlete players[MAX_PLAYERS];
    int count;
} Snapshot;

typedef struct {
    Snapshot snapshots[MAX_JOURNAL];
    int depth;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    int64_t count;
    int64_t salary;
    int64_t sessions;
    int64_t average;
    int64_t median;
    int64_t maximum;
} Summary;

StatusCode lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int *count);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *value);
StatusCode lex_parse_word(const char *text, size_t low, size_t high, char *word);
StatusCode lex_require_sport(const char *text);
StatusCode lex_require_role(const char *text);

int64_t dom_train(Athlete *athlete, int64_t delta);
StatusCode dom_build(char tokens[][MAX_TOKEN], int count, Athlete *athlete);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *ident);
Athlete *reg_get(Registry *registry, const char *ident);
StatusCode reg_add(Registry *registry, const Athlete *athlete);
bool reg_remove(Registry *registry, const char *ident);
int reg_count(const Registry *registry);
int reg_all(const Registry *registry, Athlete *out);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t count);

StatusCode ops_sign(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out);
StatusCode ops_train(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out);
StatusCode ops_trade(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out);
StatusCode ops_match(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out);
StatusCode ops_rollback(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out);
StatusCode ops_report(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out);
StatusCode ops_dispatch(Engine *engine, const char *command,
                        char tokens[][MAX_TOKEN], int count, char *out);

int srch_filter_sport(const Athlete *players, int count, const char *sport, Athlete *out);
int srch_rank_top(const Athlete *players, int count, size_t limit, Athlete *out);

void met_summarize(const Athlete *players, int count, Summary *summary);
void met_render(const Athlete *players, int count, const Athlete *ranked, int ranked_count,
                int64_t budget, const char *scope, char *out);

#endif
