#ifndef COACH_COMMON_H
#define COACH_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PLAYERS 12
#define MAX_RECORDS 1000
#define MAX_TOKENS 24
#define MAX_FIELDS 16
#define TOKEN_LEN 64

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char text[TOKEN_LEN];
} Token;

typedef struct {
    Token items[MAX_TOKENS];
    int count;
} Tokens;

typedef struct {
    char key[20];
    char value[40];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char id[13];
    int role;
    int pos;
    int res;
    int goal;
} Player;

typedef struct {
    char action[12];
    char reason[20];
} Advice;

typedef struct {
    Player items[MAX_PLAYERS];
    int count;
} Registry;

typedef enum { JRN_REGISTER = 1, JRN_UPDATE, JRN_REMOVE } JournalKind;

typedef struct {
    int kind;
    bool has_before;
    bool has_after;
    Player before;
    Player after;
} JournalRecord;

typedef struct {
    JournalRecord items[MAX_RECORDS];
    int count;
} Journal;

typedef struct {
    Player player;
    int64_t score;
} Ranked;

typedef struct {
    Ranked items[MAX_PLAYERS];
    int shown;
    int total;
} BoardResult;

typedef struct {
    int count;
    int64_t mean;
    int64_t median;
    int64_t max_score;
    int64_t used;
} Summary;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t budget;
    int64_t target;
    bool active;
} OperationEngine;

bool lex_split(const char *line, Tokens *tokens);
bool lex_parse(const Tokens *tokens, Fields *fields);
bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_id(const char *text);
const char *lex_field(const Fields *fields, const char *key);
bool lex_keys(const Fields *fields, const char *const required[], int required_count,
              const char *const optional[], int optional_count);

bool dom_make(const char *id, int role, int pos, int res, int goal, Player *out);
int64_t dom_score(const Player *player, int64_t target);
const char *dom_status(const Player *player, int64_t target);
Advice dom_advise(const Player *player, int64_t target);
void dom_changed(const Player *player, int pos, int res, int goal, Player *out);

void reg_clear(Registry *registry);
const Player *reg_get(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const Player *player);
void reg_put(Registry *registry, const Player *player);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int64_t reg_total_resources(const Registry *registry);

void jrn_clear(Journal *journal);
void jrn_log(Journal *journal, JournalKind kind, const Player *before, const Player *after);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

void srch_top_k(const Registry *registry, int64_t target, int limit, int role,
                int64_t min_score, BoardResult *board);
Summary met_summarize(const BoardResult *board, int64_t total_resources, int64_t budget);
void met_print_header(int total, int shown, const Summary *summary);
void met_print_rows(const BoardResult *board, int64_t target);

StatusCode ops_init(OperationEngine *engine, const Fields *fields);
StatusCode ops_register(OperationEngine *engine, const Fields *fields);
StatusCode ops_update(OperationEngine *engine, const Fields *fields);
StatusCode ops_remove(OperationEngine *engine, const Fields *fields);
StatusCode ops_evaluate(OperationEngine *engine, const Fields *fields);
StatusCode ops_rollback(OperationEngine *engine, const Fields *fields);
StatusCode ops_leaderboard(OperationEngine *engine, const Fields *fields);

#endif
