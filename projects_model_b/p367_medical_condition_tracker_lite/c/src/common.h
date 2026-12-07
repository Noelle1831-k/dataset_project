#ifndef MEDICAL_TRACKER_COMMON_H
#define MEDICAL_TRACKER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 16
#define MAX_NAME_LEN 24
#define MAX_SYMPTOMS 64
#define MAX_CONDITIONS 100
#define MAX_JOURNAL 900
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 64
#define MAX_COMMAND_LEN 32

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
    char command[MAX_COMMAND_LEN];
    bool overflow;
} ParsedLine;

typedef struct {
    char name[MAX_NAME_LEN + 1];
    int64_t severity;
    int64_t minutes;
} Symptom;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    int64_t severity;
    int64_t duration;
    int64_t updates;
    int symptom_count;
    Symptom symptoms[MAX_SYMPTOMS];
} Condition;

typedef struct {
    Condition items[MAX_CONDITIONS];
    int count;
} Registry;

typedef struct {
    char operation[16];
    char id[MAX_ID_LEN + 1];
    bool before_valid;
    Condition before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    int64_t count;
    int64_t logs;
    int64_t minutes;
    int64_t severity_sum;
    int64_t high;
    int64_t moderate;
    int64_t low;
} Totals;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char name[MAX_NAME_LEN + 1];
    int64_t count;
    int64_t severity_sum;
    int64_t minutes;
} SymptomRollup;

ParsedLine *lex_tokenize(const char *raw, ParsedLine *out);
bool lex_parse_int(const char *token, int64_t *out);
bool lex_bounded_int(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_valid_identifier(const char *token, size_t max_len);
bool lex_expect_args(const ParsedLine *line, int count);
bool lex_equals_ci(const char *left, const char *right);

const char *dom_band(int64_t severity);
void dom_clone(const Condition *source, Condition *out);
bool dom_build(const char *id, const char *name, int64_t severity, int64_t duration,
               Condition *out);
bool dom_add_symptom(Condition *condition, const char *name, int64_t severity, int64_t minutes);
int64_t dom_symptom_severity_sum(const Condition *condition);
int64_t dom_symptom_minutes_sum(const Condition *condition);
int64_t dom_avg_symptom_x100(const Condition *condition);
int64_t dom_burden(const Condition *condition);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
Condition *reg_find(Registry *registry, const char *id);
const Condition *reg_find_const(const Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
bool reg_insert(Registry *registry, const Condition *condition);
bool reg_replace(Registry *registry, const Condition *condition);
bool reg_remove(Registry *registry, const char *id);
int reg_all_sorted(const Registry *registry, Condition **out);
Totals reg_totals(const Registry *registry);

void jrn_init(Journal *journal);
int jrn_count(const Journal *journal);
bool jrn_has_capacity(const Journal *journal);
bool jrn_record(Journal *journal, const char *operation, const char *id,
                const Condition *before);
StatusCode jrn_rewind(Journal *journal, Registry *registry, int steps);

void ops_init(Engine *engine);
void ops_register(Engine *engine, const char *id, const char *name, int64_t severity,
                  int64_t duration);
void ops_update(Engine *engine, const char *id, int64_t severity, int64_t duration);
void ops_log(Engine *engine, const char *id, const char *symptom, int64_t severity,
             int64_t minutes);
void ops_remove(Engine *engine, const char *id);
void ops_rollback(Engine *engine, int steps);

int srch_filter(Condition **records, int count, int64_t min_severity,
                int64_t min_duration, Condition **out);
int srch_rank_burden(Condition **records, int count, int top_k, Condition **out);
void srch_print_filter(const Registry *registry, int64_t min_severity, int64_t min_duration);

void met_print_report_all(const Registry *registry);
void met_print_report(const Condition *condition);

#endif
