#ifndef EXPENSE_COMMON_H
#define EXPENSE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 16
#define CATEGORY_MAX 24
#define AMOUNT_MAX 100000000LL
#define BUDGET_MAX 1000000000LL
#define CAPACITY_MAX 2000
#define ARG_LIMIT 8

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DOMAIN,
    ST_CONFLICT,
    ST_LIMIT,
    ST_ROLLBACK
} StatusCode;

typedef struct {
    char id[ID_MAX + 1];
    char category[CATEGORY_MAX + 1];
    int64_t amount;
    int essential;
} Expense;

typedef struct {
    Expense *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Expense *items;
    size_t count;
    int64_t budget;
} Snapshot;

typedef struct {
    Snapshot *rows;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t essential;
    int64_t optional;
    int64_t over;
    int64_t budget;
    const char *status;
} Summary;

typedef struct {
    char category[CATEGORY_MAX + 1];
    int64_t total;
    int64_t records;
} CategoryRow;

typedef struct {
    char command[24];
    char *args[ARG_LIMIT];
    size_t argc;
} Command;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t budget;
} OperationEngine;

const char *dom_code_name(StatusCode code);
const char *dom_budget_status(int64_t total, int64_t budget);
StatusCode dom_make_expense(const char *id, const char *category,
                            int64_t amount, int essential, Expense *out);

bool lex_decode(char *line, Command *out);
bool lex_valid_name(const char *text, size_t maximum);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
size_t lex_arity(const Command *cmd);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
size_t reg_size(const Registry *reg);
Expense *reg_find(const Registry *reg, const char *id);
bool reg_add(Registry *reg, const Expense *expense);
bool reg_put(Registry *reg, const Expense *expense);
bool reg_remove(Registry *reg, const char *id);
Expense *reg_snapshot(const Registry *reg, size_t *count);
void reg_restore(Registry *reg, Expense *items, size_t count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_depth(const Journal *journal);
bool jrn_remember(Journal *journal, const Registry *reg, int64_t budget);
bool jrn_rollback(Journal *journal, int steps, Expense **items,
                  size_t *count, int64_t *budget);

Expense *srch_filter(const Registry *reg, const char *category,
                     int64_t low, int64_t high, size_t *count);
CategoryRow *srch_rank(const Registry *reg, int limit, size_t *count);

Summary met_calculate(const Registry *reg, int64_t budget);
void met_print_record(FILE *out, const Expense *item);
void met_print_filter(FILE *out, const Expense *rows, size_t count);
void met_print_leaderboard(FILE *out, const CategoryRow *rows, size_t count);
void met_print_report(FILE *out, const Registry *reg, int64_t budget);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
StatusCode ops_execute(OperationEngine *engine, const Command *cmd, FILE *out);

#endif
