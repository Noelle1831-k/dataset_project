#ifndef SALES_COMMON_H
#define SALES_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_DEALS 128
#define MAX_NAME 16
#define MAX_TOKEN 64
#define MAX_TOKENS 24
#define MAX_FIELDS 10
#define MAX_KEY 16
#define MAX_VALUE 48
#define JOURNAL_CAP 1024
#define MAX_LINES 64
#define MAX_LINE 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP_ID,
    ST_LIMIT,
    ST_BAD_STATE,
    ST_SYNTAX
} StatusCode;

typedef enum {
    DEAL_OPEN = 0,
    DEAL_CLOSED = 1,
    DEAL_REFUNDED = 2
} DealStatus;

typedef struct {
    char id[MAX_NAME + 1];
    char rep[MAX_NAME + 1];
    char region[8];
    int64_t amount;
    int units;
    int status;
} Deal;

typedef struct {
    Deal deals[MAX_DEALS];
    int count;
    int64_t revenue;
    int64_t units;
} Registry;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    int seq;
    char kind[12];
    char target[MAX_NAME + 1];
    Registry state;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_CAP];
    int count;
    int seq;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} Engine;

typedef struct {
    char rep[MAX_NAME + 1];
    int64_t revenue;
    int deals;
} Row;

typedef struct {
    int has_region;
    int has_status;
    char region[8];
    char status[12];
    int64_t low;
    int64_t high;
    int sort_key;
    int descending;
    int limit;
} Criteria;

extern const char *const kRegions[4];
extern const char *const kStatuses[3];

const char *status_code_text(StatusCode code);
const char *dom_status_name(int status);

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
StatusCode lex_split(char tokens[][MAX_TOKEN], int count, char *verb, int *arg_start);
StatusCode lex_fields(char tokens[][MAX_TOKEN], int start, int count, Fields *out);
StatusCode lex_require(const Fields *fields, const char *const *required, int required_count);
const char *lex_value(const Fields *fields, const char *key);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_name(const char *raw, char *out);
StatusCode lex_choice(const char *raw, const char *const *allowed, int count, char *out);

StatusCode dom_build(const Fields *fields, Deal *out);
void dom_clone(const Deal *source, Deal *target);
StatusCode dom_assert_status(const Deal *deal, int expected);
int dom_region_index(const char *region);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Deal *deal);
StatusCode reg_get(Registry *reg, const char *deal_id, Deal **out);
Deal *reg_find(Registry *reg, const char *deal_id);
int reg_size(const Registry *reg);
int reg_count_status(const Registry *reg, int status);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *state);
void reg_credit(Registry *reg, const Deal *deal);
void reg_debit(Registry *reg, const Deal *deal);
int64_t reg_revenue(const Registry *reg);
int64_t reg_units(const Registry *reg);

void jrn_init(JournalLog *journal);
void jrn_record(JournalLog *journal, const char *kind, const char *target,
                const Registry *snapshot);
int jrn_depth(const JournalLog *journal);
int jrn_seq(const JournalLog *journal);
StatusCode jrn_parse_depth(const Fields *fields, int *out);
StatusCode jrn_rollback(JournalLog *journal, int steps, Registry *out, int *undone,
                        int *seq);

StatusCode ops_register(Engine *engine, const Fields *fields, char *reply, size_t cap);
StatusCode ops_close(Engine *engine, const Fields *fields, char *reply, size_t cap);
StatusCode ops_refund(Engine *engine, const Fields *fields, char *reply, size_t cap);
StatusCode ops_inspect(Engine *engine, const Fields *fields, char *reply, size_t cap);
StatusCode ops_rollback(Engine *engine, const Fields *fields, char *reply, size_t cap);

StatusCode srch_parse(const Fields *fields, Criteria *out);
StatusCode srch_select(const Registry *reg, const Fields *fields, Deal *out, int *count,
                       int max_out);
StatusCode srch_leaderboard(const Registry *reg, const Fields *fields, Row *out, int *count,
                            int max_rows);

void met_format_deal(const Deal *deal, char *out, size_t cap);
int met_report(const Registry *reg, char lines[][MAX_LINE], int max_lines);
int met_selection(const Deal *deals, int count, char lines[][MAX_LINE], int max_lines);
int met_leaderboard(const Row *rows, int count, char lines[][MAX_LINE], int max_lines);

#endif
