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

#define MAX_MONEY 1000000000000LL
#define MAX_HISTORY 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_SYNTAX,
    ST_TYPE,
    ST_INTERNAL
} StatusCode;

const char *st_code(StatusCode status);

typedef struct {
    char key[16];
    char value[64];
} Field;

typedef struct {
    char command[16];
    Field fields[8];
    size_t field_count;
} ParsedLine;

StatusCode lex_parse(const char *line, ParsedLine *out, bool *present);
const char *lex_value(const ParsedLine *parsed, const char *key);
StatusCode lex_require(const ParsedLine *parsed, const char *const *allowed,
                       size_t allowed_count, const char *const *required,
                       size_t required_count);
StatusCode lex_int(const ParsedLine *parsed, const char *key, int64_t minimum,
                   int64_t maximum, int64_t *out);
StatusCode lex_int_default(const ParsedLine *parsed, const char *key, int64_t minimum,
                           int64_t maximum, int64_t fallback, int64_t *out);
StatusCode lex_id(const ParsedLine *parsed, char *out, size_t capacity);
StatusCode lex_category(const ParsedLine *parsed, char *out, size_t capacity);
StatusCode lex_enum(const ParsedLine *parsed, const char *key,
                    const char *const *choices, size_t choice_count,
                    char *out, size_t capacity);

typedef struct {
    char kind[8];
    char category[21];
    int64_t amount;
} Transaction;

typedef struct {
    char id[25];
    int64_t income;
    int64_t goal;
    Transaction *records;
    size_t record_count;
    size_t record_capacity;
} Plan;

void dom_plan_init(Plan *plan, const char *id, int64_t income, int64_t goal);
void dom_plan_free(Plan *plan);
void dom_plan_clone(const Plan *source, Plan *target);
void dom_add_record(Plan *plan, const char *kind, const char *category, int64_t amount);
int64_t dom_savings_credit(int64_t remaining, int64_t goal);
const char *dom_status(int64_t income, int64_t expenses, int64_t goal, int64_t credit);

typedef struct {
    Plan *plans;
    size_t count;
    size_t capacity;
    int64_t next_sequence;
} Registry;

typedef struct {
    Registry snapshot;
    int64_t revision;
    char label[16];
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
    int64_t revision;
} Journal;

typedef struct {
    char **lines;
    size_t count;
    size_t capacity;
} LineBuffer;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

void reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const char *id, int64_t income, int64_t goal);
Plan *reg_find(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *registry, Registry *out);
void reg_restore(Registry *registry, const Registry *snapshot);
int64_t reg_take_sequence(Registry *registry);
size_t reg_record_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *registry, const char *label);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        int *restored, int64_t *revision);

void lb_init(LineBuffer *buffer);
void lb_free(LineBuffer *buffer);
StatusCode lb_push(LineBuffer *buffer, const char *format, ...);

int64_t met_metric(const Plan *plan, const char *metric);
StatusCode met_report(const Plan *plan, LineBuffer *out);

StatusCode srch_rank(const Registry *registry, const ParsedLine *parsed, LineBuffer *out);

StatusCode ops_register(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out);
StatusCode ops_record(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out);
StatusCode ops_update(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out);
StatusCode ops_remove(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out);
StatusCode ops_report(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out);
StatusCode ops_rank(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out);
StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *parsed, LineBuffer *out);

#endif
