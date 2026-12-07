#ifndef OFFICE_COMMON_H
#define OFFICE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define MAX_TOKEN 64
#define MAX_TOKENS 16
#define MAX_FIELDS 6
#define MAX_WORKSPACES 512
#define MAX_JOURNAL 1024
#define MAX_OUTPUT_LINES 520
#define MAX_OUTPUT_LINE 160
#define MAX_IDENT 32

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ID,
    ST_BAD_INT,
    ST_BAD_FIELD,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_ROLLBACK_RANGE,
    ST_UNKNOWN,
    ST_CAPACITY
} StatusCode;

typedef struct {
    char wid[MAX_IDENT + 1];
    char zone[MAX_IDENT + 1];
    int seats;
    int occupied;
} Workspace;

typedef struct {
    char key[MAX_IDENT + 1];
    char value[MAX_IDENT + 1];
} KeyValue;

typedef struct {
    Workspace items[MAX_WORKSPACES];
    int count;
} Registry;

typedef struct {
    char wid[MAX_IDENT + 1];
    bool has_before;
    Workspace before;
    char action[16];
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry *reg;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    int count;
    int64_t seats;
    int64_t occupied;
} Totals;

typedef struct {
    bool has_zone;
    char zone[MAX_IDENT + 1];
    bool has_min_util;
    int64_t min_util;
    bool has_max_util;
    int64_t max_util;
    bool has_min_seats;
    int64_t min_seats;
    bool has_max_seats;
    int64_t max_seats;
} FilterCriteria;

typedef struct {
    int64_t values[MAX_WORKSPACES];
    int count;
} Metrics;

typedef struct {
    char lines[MAX_OUTPUT_LINES][MAX_OUTPUT_LINE];
    int count;
    bool stop;
} HandleResult;

StatusCode lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int *count);
StatusCode lex_valid_identifier(const char *value);
StatusCode lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_key_values(char tokens[][MAX_TOKEN], int start, int end,
                                KeyValue *fields, int *out_count);

StatusCode dom_create(const char *wid, const char *zone, int seats, int occupied,
                      Workspace *out);
StatusCode dom_checked_seats(int64_t value, int *out);
StatusCode dom_checked_occupied(int64_t value, int seats, int *out);
int64_t dom_utilization_bps(const Workspace *workspace);
void dom_render(const Workspace *workspace, char *buffer, size_t size);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
bool reg_contains(const Registry *reg, const char *wid);
StatusCode reg_get(const Registry *reg, const char *wid, Workspace *out);
StatusCode reg_add(Registry *reg, const Workspace *workspace);
StatusCode reg_replace(Registry *reg, const Workspace *workspace);
StatusCode reg_remove(Registry *reg, const char *wid, Workspace *out);
int reg_ordered(const Registry *reg, Workspace *out, int capacity);
Totals reg_totals(const Registry *reg);

void jrn_init(JournalLog *journal);
StatusCode jrn_record(JournalLog *journal, const char *wid,
                      const Workspace *before, const char *action);
int jrn_remaining(const JournalLog *journal);
StatusCode jrn_pop(JournalLog *journal, JournalEntry *out);
int jrn_tail(const JournalLog *journal, JournalEntry *out, int capacity);
void jrn_clear(JournalLog *journal);

void ops_init(OperationEngine *engine, Registry *reg, JournalLog *journal);
StatusCode ops_register(OperationEngine *engine, const char *wid, const char *zone,
                        const char *seats_token, const char *occupied_token,
                        Workspace *out);
StatusCode ops_update(OperationEngine *engine, const char *wid,
                      const KeyValue *fields, int field_count, Workspace *out);
StatusCode ops_remove(OperationEngine *engine, const char *wid, Workspace *out);
StatusCode ops_rollback(OperationEngine *engine, int steps, int *done);

void srch_init_criteria(FilterCriteria *criteria);
StatusCode srch_validate(const KeyValue *fields, int count, FilterCriteria *criteria);
int srch_filter(const Workspace *records, int count, const FilterCriteria *criteria,
                Workspace *out, int capacity);
int srch_leaderboard(const Workspace *records, int count, int limit,
                     Workspace *out, int capacity);

void met_compute(const Workspace *records, int count, Metrics *metrics);
int64_t met_mean(const Metrics *metrics);
int64_t met_median(const Metrics *metrics);
int64_t met_p90(const Metrics *metrics);
void met_alerts(const Metrics *metrics, int *over, int *under);
void met_render_report(const Metrics *metrics, const Totals *totals,
                       char *buffer, size_t size);

StatusCode handle_line(const char *line, Registry *registry, OperationEngine *engine,
                       HandleResult *result);
const char *status_text(StatusCode code);

#endif
