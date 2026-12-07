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
#include <errno.h>

#define MAX_ARGS 12
#define MAX_EXERCISES 2048
#define MAX_PLANS 512
#define MAX_SESSIONS 8192

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_STATE } StatusCode;
typedef struct { char ex_id[33]; char name[33]; char condition[33];
    int64_t level, reps, hold, impact; } Exercise;
typedef struct { char patient[33]; char ex_id[33]; int64_t days, goal; } Enrollment;
typedef struct { char patient[33]; char ex_id[33];
    int64_t reps, pain, adherence; } Session;
typedef struct { char key[33]; char value[40]; } Arg;
typedef struct { bool has_command; char command[40]; Arg args[MAX_ARGS];
    int argc; const char *error; } ParsedLine;
typedef struct { bool ok, present; int64_t value; const char *error; } IntResult;
typedef struct { bool ok, present; char value[33]; const char *error; } TextResult;

typedef struct {
    Exercise *exercises; size_t exercises_len, exercises_cap;
    Enrollment *plans; size_t plans_len, plans_cap;
    Session *sessions; size_t sessions_len, sessions_cap;
    int64_t total_sessions;
} Registry;

typedef struct { Registry *frames; size_t len, cap; int64_t transactions; } Journal;

typedef struct { bool found, empty; int64_t sessions, completion_bp, completion;
    int64_t adherence, pain_tenths, median_reps, p90_reps, outliers, score; } Stats;

ParsedLine lex_line(const char *line);
IntResult lex_int(const ParsedLine *line, const char *key, bool required,
    int64_t fallback, int64_t low, int64_t high);
TextResult lex_text(const ParsedLine *line, const char *key, bool required);
const char *chk_args(const ParsedLine *line, const char *const allowed[],
    int allowed_count, const char *const required[], int required_count);

bool dom_build_exercise(Exercise *out, const char *ex_id, const char *name,
    const char *condition, int64_t level, int64_t reps, int64_t hold,
    int64_t impact);
StatusCode dom_session_status(int64_t reps, int64_t pain, int64_t adherence);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_add_exercise(Registry *reg, const Exercise *item);
const Exercise *reg_get_exercise(const Registry *reg, const char *ex_id);
bool reg_add_plan(Registry *reg, const Enrollment *plan);
const Enrollment *reg_get_plan(const Registry *reg, const char *patient);
bool reg_add_session(Registry *reg, const Session *session);
int64_t reg_patient_sessions(const Registry *reg, const char *patient);
bool reg_clone(const Registry *source, Registry *dest);
void reg_restore(Registry *reg, Registry *frame);

bool jrn_record(Journal *journal, const Registry *reg);
const char *jrn_rollback(Journal *journal, Registry *reg, int64_t steps, char *out, size_t cap);
void jrn_free(Journal *journal);

const char *ops_define(Registry *reg, Journal *journal, const ParsedLine *line,
    char *out, size_t cap);
const char *ops_enroll(Registry *reg, Journal *journal, const ParsedLine *line,
    char *out, size_t cap);
const char *ops_log(Registry *reg, Journal *journal, const ParsedLine *line,
    char *out, size_t cap);
int ops_alert_count(const Registry *reg, const char *patient);

bool met_summarize(const Registry *reg, const char *patient, Stats *stats);
void met_format_patient(char *out, size_t cap, const char *patient,
    const Stats *stats, int alerts);
void met_format_rank(char *out, size_t cap, int64_t position,
    const char *patient, const Stats *stats);

void srch_filter(const Registry *reg, const ParsedLine *line);
void srch_leaderboard(const Registry *reg, const ParsedLine *line);
#endif
