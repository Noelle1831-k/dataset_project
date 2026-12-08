#ifndef P399_COMMON_H
#define P399_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PLANS 64
#define MAX_SESSIONS 256
#define MAX_JOURNAL 2000
#define MAX_TOKENS 12
#define TOKEN_CAP 32
#define ID_CAP 17
#define WORD_CAP 16
#define LINE_CAP 200
#define OUTPUT_ROWS 16

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUP_ID,
    ST_CAPACITY,
    ST_EMPTY,
    ST_JOURNAL_FULL
} StatusCode;

typedef struct {
    int seq;
    int sets;
    int reps;
    int load;
    int rpe;
    i64 volume;
    i64 strain;
} Session;

typedef struct {
    char id[ID_CAP];
    char sport[WORD_CAP];
    char goal[WORD_CAP];
    int weeks;
    int weekly;
    Session sessions[MAX_SESSIONS];
    int session_count;
} Plan;

typedef struct {
    Plan plans[MAX_PLANS];
    int count;
} Registry;

typedef struct {
    char action[WORD_CAP];
    char id[ID_CAP];
    int previous_weekly;
    char previous_goal[WORD_CAP];
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char rows[OUTPUT_ROWS][LINE_CAP];
    int count;
} OutputLines;

typedef struct {
    const Plan *plan;
    i64 value;
} RankRow;

typedef struct {
    int count;
    i64 volume;
    i64 strain;
    i64 average;
} PlanTotals;

extern const char *const DOM_SPORTS[4];
extern const char *const DOM_GOALS[3];
extern const char *const DOM_METRICS[3];

int lex_tokenize(char *line, char tokens[][TOKEN_CAP], int max_tokens);
int lex_parse_int(const char *text, i64 low, i64 high, i64 *out);
int lex_parse_id(const char *text, char *out);
int lex_parse_choice(const char *text, const char *const *allowed, int count,
                     char *out);
void lex_uppercase(char *text);

void dom_plan_init(Plan *plan, const char *id, const char *sport,
                   const char *goal, int weeks, int weekly);
void dom_make_session(int seq, int sets, int reps, int load, int rpe,
                      Session *out);
i64 dom_capacity(const Plan *plan);
const char *dom_status(const Plan *plan);
const char *dom_tip(const Plan *plan);

void reg_init(Registry *reg);
Plan *reg_find(Registry *reg, const char *id);
int reg_add(Registry *reg, const Plan *plan);
int reg_remove(Registry *reg, const char *id);
Plan *reg_at(Registry *reg, int index);
int reg_count(const Registry *reg);
void reg_clear(Registry *reg);

void jrn_init(Journal *journal);
int jrn_record(Journal *journal, const char *action, const char *id,
               int previous_weekly, const char *previous_goal);
int jrn_undo(Journal *journal, Registry *reg, char *action_out, char *id_out);
int jrn_depth(const Journal *journal);
int jrn_empty(const Journal *journal);

StatusCode ops_create(Registry *reg, Journal *journal, const char *id,
                      const char *sport, const char *goal, int weeks,
                      int weekly, OutputLines *out);
StatusCode ops_log(Registry *reg, Journal *journal, const char *id, int sets,
                   int reps, int load, int rpe, OutputLines *out);
StatusCode ops_adjust(Registry *reg, Journal *journal, const char *id,
                      int weekly, const char *goal, OutputLines *out);

PlanTotals met_plan_totals(const Plan *plan);
const Session *met_best_session(const Plan *plan);
void met_clear(OutputLines *out);
int met_add_text(OutputLines *out, const char *text);
void met_report(const Plan *plan, OutputLines *out);
void met_rank(const char *sport, const char *metric, const RankRow *rows,
              int count, OutputLines *out);

i64 srch_metric_value(const Plan *plan, const char *metric);
int srch_rank(Registry *reg, const char *sport, const char *metric, int limit,
              RankRow *rows, int capacity);
int srch_filter_sessions(const Plan *plan, i64 minimum_strain,
                         const Session **out, int capacity);
int srch_sport_count(Registry *reg, const char *sport);

#endif
