#ifndef PATIENT_COMMON_H
#define PATIENT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define PID_CAP 17
#define NAME_CAP 25
#define PLAN_CAP 10
#define STATUS_CAP 12
#define KIND_CAP 16
#define LINE_CAP 4097
#define PAIR_CAP 8
#define PAIR_KEY_CAP 24
#define PAIR_VALUE_CAP 256
#define MAX_TOP 50

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_SYNTAX,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_LOCKED,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

const char *status_code(StatusCode status);

typedef struct {
    char key[PAIR_KEY_CAP];
    char value[PAIR_VALUE_CAP];
} LexPair;

typedef struct {
    char command[20];
    LexPair pairs[PAIR_CAP];
    int pair_count;
} Lexed;

StatusCode lex_line(const char *line, Lexed *out);
const char *lex_find(const Lexed *lexed, const char *key);
bool lex_has(const Lexed *lexed, const char *key);
StatusCode lex_int(const Lexed *lexed, const char *key, int64_t low, int64_t high,
                   bool required, int64_t fallback, int64_t *out);
StatusCode lex_word(const Lexed *lexed, const char *key, const char *const *allowed,
                    int allowed_count, bool required, const char *fallback,
                    char *out, size_t cap);
StatusCode lex_require(const Lexed *lexed, const char *key, char *out, size_t cap);
StatusCode lex_reject_extra(const Lexed *lexed, const char *const *allowed, int count);

extern const char *const kStatusActive;
extern const char *const kStatusHold;
extern const char *const kStatusDischarged;
extern const char *const kKindMed;
extern const char *const kKindPt;
extern const char *const kKindAppt;
extern const char *const kPlans[3];
extern const char *const kKinds[3];
extern const char *const kStatuses[3];

typedef struct {
    int seq;
    char kind[KIND_CAP];
    int64_t points;
} Milestone;

typedef struct {
    char pid[PID_CAP];
    char name[NAME_CAP];
    char plan[PLAN_CAP];
    char status[STATUS_CAP];
    int64_t baseline;
    Milestone *milestones;
    int milestone_count;
    int milestone_cap;
} Patient;

void patient_free(Patient *patient);
Patient patient_clone(const Patient *source);
int64_t patient_weighted(const Patient *patient);
int64_t patient_score(const Patient *patient);
int64_t patient_adherence(const Patient *patient);
const char *patient_last_kind(const Patient *patient);
const char *patient_trend(const Patient *patient);
int64_t dom_weight(const char *kind);
bool dom_valid_name(const char *text);
StatusCode dom_build_patient(const char *pid, const char *name, const char *plan,
                             int64_t baseline, Patient *out);
StatusCode dom_add_milestone(Patient *patient, const char *kind, int64_t points);
StatusCode dom_change_status(Patient *patient, const char *status);

typedef struct {
    Patient **items;
    int count;
    int cap;
    int status_counts[3];
} Registry;

void reg_init(Registry *registry);
void reg_free(Registry *registry);
Patient *reg_get(Registry *registry, const char *pid);
StatusCode reg_require(Registry *registry, const char *pid, Patient **out);
StatusCode reg_insert(Registry *registry, const Patient *patient);
StatusCode reg_restore(Registry *registry, const Patient *snapshot);
void reg_remove(Registry *registry, const char *pid);
void reg_retally(Registry *registry);
Patient **reg_scan(Registry *registry, int *count);
int64_t reg_count_for(Registry *registry, const char *status);

typedef struct {
    int64_t seq;
    char pid[PID_CAP];
    char kind[KIND_CAP];
    bool has_prev;
    Patient prev;
} Event;

typedef struct {
    Event *events;
    int count;
    int cap;
    int archived;
    int64_t next_seq;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const char *pid, const char *kind, const Patient *prev);
int jrn_size(const Journal *journal);
bool jrn_empty(const Journal *journal);
int jrn_archived(const Journal *journal);
Event **jrn_last_for(const Journal *journal, const char *pid, int steps, int *count);
Event **jrn_last_global(const Journal *journal, int steps, int *count);
int jrn_drop(Journal *journal, Event **batch, int count);

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

StatusCode ops_register(OperationEngine *engine, const char *pid, const char *name,
                        const char *plan, int64_t baseline, char *out, size_t cap);
StatusCode ops_milestone(OperationEngine *engine, const char *pid, const char *kind,
                         int64_t points, char *out, size_t cap);
StatusCode ops_update(OperationEngine *engine, const char *pid, const char *status,
                      char *out, size_t cap);
StatusCode ops_report(OperationEngine *engine, const char *pid, char *out, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const char *pid, int64_t steps,
                        char *out, size_t cap);

typedef struct {
    const char *status;
    const char *plan;
    const char *kind;
    bool has_min;
    int64_t min_score;
} SearchFilter;

StatusCode srch_filter(Registry *registry, const SearchFilter *filter, const char *sort_key,
                       int64_t limit, Patient ***out, int *count);
StatusCode srch_leaderboard(Registry *registry, int64_t top_k, Patient ***out, int *count);
bool srch_matches(const Patient *patient, const SearchFilter *filter);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
const char *met_band(int64_t score);
void met_report(const Patient *patient, char *out, size_t cap);
void met_row(const Patient *patient, char *out, size_t cap);
void met_filter_header(int count, int64_t mean, int64_t median, int64_t maximum,
                       char *out, size_t cap);
void met_leaderboard_header(int count, int64_t mean, char *out, size_t cap);
void met_rank_line(int position, const Patient *patient, char *out, size_t cap);

#endif
