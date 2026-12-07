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

#define BP_SCALE 10000LL
#define ALERT_LOW 5000LL
#define ALERT_HIGH 9000LL
#define MAX_AMOUNT 10000000LL
#define MAX_TARGET 10000000LL
#define MAX_DUE_DAY 1000000LL
#define MAX_VALUE_LEN 24
#define MAX_ID_LEN 24
#define MAX_CATEGORY_LEN 24
#define MAX_FIELDS 8
#define MAX_GOALS 128
#define MAX_TXNS 512
#define MAX_CATEGORIES 48
#define JRN_CAPACITY 96
#define MAX_LINE 4096

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_TYPE,
    ST_RANGE,
    ST_UNKNOWN,
    ST_DUP,
    ST_NOT_FOUND,
    ST_NO_HISTORY,
    ST_EMPTY
} StatusCode;

const char *st_token(StatusCode code);

typedef struct {
    char key[16];
    char value[32];
} Field;

typedef struct {
    char verb[32];
    Field fields[MAX_FIELDS];
    int field_count;
} ParsedLine;

/* lexer: strict token decoding */
StatusCode lex_parse_line(const char *line, ParsedLine *out);
StatusCode lex_parse_int(const char *text, int64_t *out);
StatusCode lex_need_int(const ParsedLine *line, const char *key, int64_t *out);
StatusCode lex_opt_int(const ParsedLine *line, const char *key, int64_t *out,
                       bool *present);
StatusCode lex_need_str(const ParsedLine *line, const char *key, char *out, size_t cap);
StatusCode lex_opt_str(const ParsedLine *line, const char *key, char *out, size_t cap,
                       bool *present);
bool lex_has_field(const ParsedLine *line, const char *key);
bool lex_reject_extra(const ParsedLine *line, const char *allowed[], int count);

/* domain: entity invariants */
typedef struct {
    char id[MAX_ID_LEN + 1];
    int64_t target_cents;
    int64_t funded_cents;
    int64_t due_day;
    int64_t seq;
} DomGoal;

int64_t dom_scale_bp(int64_t funded, int64_t target);
int64_t dom_gap(int64_t funded, int64_t target);
const char *dom_status(int64_t bp);
StatusCode dom_validate_id(const char *value);
StatusCode dom_validate_category(const char *value);
StatusCode dom_validate_amount(int64_t value, bool allow_zero);
StatusCode dom_validate_target(int64_t value);
StatusCode dom_validate_due(int64_t value);
StatusCode dom_validate_status(const char *value);
StatusCode dom_build_goal(const char *id, int64_t target, int64_t due, int64_t seq,
                          DomGoal *out);

/* registry: indexed repository */
typedef struct {
    char kind[8];
    int64_t amount;
    char category[MAX_CATEGORY_LEN + 1];
} RegTxn;

typedef struct {
    char name[MAX_CATEGORY_LEN + 1];
    int64_t income;
    int64_t expense;
} RegCategory;

typedef struct {
    DomGoal goals[MAX_GOALS];
    char order[MAX_GOALS][MAX_ID_LEN + 1];
    int goal_count;
    RegTxn txns[MAX_TXNS];
    char txn_ids[MAX_TXNS][MAX_ID_LEN + 1];
    int txn_count;
    RegCategory categories[MAX_CATEGORIES];
    int category_count;
    int64_t income_cents;
    int64_t expense_cents;
    int64_t next_seq;
} Registry;

void reg_init(Registry *reg);
int reg_find_goal(const Registry *reg, const char *goal_id);
bool reg_has_txn(const Registry *reg, const char *txn_id);
StatusCode reg_check_goal_slot(const Registry *reg);
StatusCode reg_check_txn_slot(const Registry *reg);
StatusCode reg_check_category_slot(const Registry *reg, const char *category);
StatusCode reg_add_goal(Registry *reg, const char *goal_id, int64_t target,
                        int64_t due, int *index_out);
StatusCode reg_add_txn(Registry *reg, const char *txn_id, int64_t amount,
                       const char *category, const char *kind);
int64_t reg_net(const Registry *reg);
int reg_goal_count(const Registry *reg);
int reg_complete_count(const Registry *reg);
void reg_top_expense(const Registry *reg, const char **name, int64_t *amount);
void reg_summarize(const Registry *reg, int64_t *sum_target, int64_t *sum_funded,
                   int64_t *sum_gap, int64_t *values, int *value_count);

/* journal: ring of registry snapshots */
typedef struct {
    Registry *slots;
    int capacity;
    int count;
    int start;
} Journal;

Journal *jrn_create(int capacity);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *reg);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *restored);

/* search: filtering, ordering and rendering */
typedef struct {
    int indices[MAX_GOALS];
    int visible;
    int selected;
} Board;

bool srch_key_known(const char *sort_key);
StatusCode srch_build_board(const Registry *reg, const char *sort_key, int64_t top,
                            bool has_status, const char *status, bool has_min_bp,
                            int64_t min_bp, Board *out);
void srch_print_board(const Registry *reg, const char *sort_key, int64_t top,
                      const Board *board);

/* metrics: rollups and formatters */
int64_t met_mean_floor(const int64_t *values, int count);
int64_t met_median_floor(const int64_t *values, int count);
int64_t met_percent_of(int64_t bp);
void met_income(const char *txn_id, int64_t amount, int64_t total_income, int64_t net);
void met_expense(const char *txn_id, int64_t amount, int64_t total_expense, int64_t net);
void met_goal(const DomGoal *goal);
void met_fund(const DomGoal *goal, int64_t amount);
void met_alert(const char *goal_id, int64_t threshold);
void met_report(const DomGoal *goal);
void met_summary(const Registry *reg);
void met_rollback(int64_t steps, int64_t restored, int goal_count, int64_t net);

/* ops: stateful command engine */
typedef struct {
    Registry reg;
    Journal *journal;
} OpsEngine;

StatusCode ops_init(OpsEngine *eng);
void ops_free(OpsEngine *eng);
StatusCode ops_dispatch(OpsEngine *eng, const ParsedLine *line);

#endif /* COMMON_H */
