#ifndef SPORTS_SKILLS_COMMON_H
#define SPORTS_SKILLS_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ATOM 40
#define MAX_TOKENS 16
#define MAX_PAIRS 16
#define MAX_TOKEN 96
#define MAX_LINE 512

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX, ST_EXISTS, ST_UNKNOWN, ST_MEMORY
} StatusCode;

typedef struct {
    char text[MAX_TOKEN + 1];
} Token;

typedef struct {
    int count;
    Token items[MAX_TOKENS];
} TokenList;

typedef struct {
    char key[32];
    char value[MAX_TOKEN + 1];
} Pair;

typedef struct {
    int count;
    Pair items[MAX_PAIRS];
} KvList;

typedef struct {
    char sid[MAX_ATOM + 1];
    char name[MAX_ATOM + 1];
    char sport[MAX_ATOM + 1];
    int64_t level;
    int64_t target;
    int64_t reps;
    int64_t sessions;
    int64_t best;
    int64_t last;
} Skill;

typedef struct {
    Skill *items;
    size_t count;
    size_t cap;
} Registry;

typedef struct {
    Skill *items;
    size_t count;
} State;

typedef struct {
    State *states;
    size_t count;
    size_t cap;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    bool has_sport;
    char sport[MAX_ATOM + 1];
    bool has_level;
    int64_t level;
    bool has_min;
    int64_t minimum;
    char order[16];
} FilterSpec;

void lex_trim(char *text);
int lex_split(const char *line, TokenList *out);
StatusCode lex_decode_command(const char *line, char command[32], TokenList *args);
bool lex_split_kv(const TokenList *tokens, KvList *out);
const char *lex_kv_get(const KvList *kv, const char *key);
bool lex_parse_int(const char *text, int64_t *out);
bool lex_bounded_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_valid_atom(const char *text);

bool dom_valid_level(int64_t value);
bool dom_valid_target(int64_t value);
StatusCode dom_build_skill(const char *sid, const char *name, const char *sport,
                           int64_t level, int64_t target, Skill *out);

StatusCode reg_init(Registry *reg);
void reg_free(Registry *reg);
int reg_find(const Registry *reg, const char *sid);
StatusCode reg_add(Registry *reg, const Skill *record);
StatusCode reg_remove(Registry *reg, const char *sid);
size_t reg_count(const Registry *reg);
StatusCode reg_snapshot(const Registry *reg, State *out);
void reg_restore(Registry *reg, State *state);
void state_free(State *state);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, State state);
bool jrn_undo(Journal *journal, int64_t steps, State *out);
size_t jrn_count(const Journal *journal);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const TokenList *tokens);
StatusCode ops_log(OperationEngine *engine, const TokenList *tokens);
StatusCode ops_update(OperationEngine *engine, const TokenList *tokens);
StatusCode ops_remove(OperationEngine *engine, const TokenList *tokens);
StatusCode ops_rollback(OperationEngine *engine, const TokenList *tokens);

int64_t met_mastery(const Skill *record);
void met_print_filter(const Skill *rows, size_t count);
void met_print_board(const Skill *rows, size_t count);

void srch_filter(const Registry *reg, const FilterSpec *spec, Skill **rows, size_t *count);
void srch_leaderboard(const Registry *reg, int64_t limit, Skill **rows, size_t *count);

int cli_route(OperationEngine *engine, const char *command, const TokenList *tokens);
#endif
