#ifndef BUDGET_COMMON_H
#define BUDGET_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_CAP 25
#define CAT_CAP 17
#define ARG_CAP 8
#define TOKEN_MAX 32
#define LINE_CAP 2048

typedef int64_t i64;

#define LIMIT_MAX 1000000000LL
#define AMOUNT_MAX 1000000000LL
#define USAGE_MAX 1000000LL
#define UNDER_CEIL 8000LL
#define NEAR_CEIL 10000LL
#define OUTLIER_FLOOR 15000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_EXISTS,
    ST_SYNTAX
} StatusCode;

typedef enum { STATE_UNDER = 0, STATE_NEAR, STATE_OVER } BudgetState;
typedef enum { JK_CREATE = 0, JK_SPEND, JK_UPDATE, JK_REMOVE } JournalKind;

typedef struct {
    char id[ID_CAP];
    char category[CAT_CAP];
    i64 limit;
    i64 spent;
    bool active;
} Budget;

typedef struct {
    Budget *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    JournalKind kind;
    char id[ID_CAP];
    i64 value;
    Budget snapshot;
    bool has_snapshot;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    const char *key;
    const char *value;
} ArgEntry;

typedef struct {
    ArgEntry entries[ARG_CAP];
    int count;
} ArgMap;

const char *status_code(StatusCode status);
void print_error(StatusCode status);
int lex_tokenize(char *line, char **tokens, int capacity);
void lex_upper(char *text);
bool lex_parse_id(const char *text, char *output, size_t capacity);
bool lex_parse_category(const char *text, char *output, size_t capacity);
bool lex_parse_i64(const char *text, i64 maximum, i64 *output);
bool lex_parse_args(char **tokens, int count, const char **allowed,
                    int allowed_count, ArgMap *output);
const char *arg_get(const ArgMap *args, const char *key);
bool arg_has(const ArgMap *args, const char *key);

i64 dom_usage_bp(const Budget *budget);
BudgetState dom_state_for(i64 bp);
const char *dom_state_name(BudgetState state);
bool dom_parse_state(const char *text, BudgetState *state);
void dom_print_row(const Budget *budget);

bool reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Budget *budget);
Budget *reg_get(Registry *registry, const char *id);
void reg_erase(Registry *registry, const char *id);
bool reg_mark_removed(Registry *registry, const char *id);
bool reg_restore(Registry *registry, const Budget *snapshot);
Budget **reg_active(Registry *registry, size_t *count);
i64 reg_removed_count(const Registry *registry);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, JournalKind kind, const char *id,
                i64 value, const Budget *snapshot);
size_t jrn_remaining(const Journal *journal);
bool jrn_rollback(Registry *registry, Journal *journal, i64 count,
                  StatusCode *status);

void ops_create(Engine *engine, char **tokens, int count);
void ops_spend(Engine *engine, char **tokens, int count);
void ops_update(Engine *engine, char **tokens, int count);
void ops_remove(Engine *engine, char **tokens, int count);
void ops_rollback(Engine *engine, char **tokens, int count);

void srch_filter(Registry *registry, char **tokens, int count);
void met_report(Registry *registry);

#endif
