#ifndef FITNESSMENTOR_COMMON_H
#define FITNESSMENTOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 32
#define MAX_PROFILES 256
#define MAX_EXERCISES 256
#define MAX_JOURNAL 1024
#define MAX_ARGS 7
#define MAX_LINE 256
#define MAX_OUTPUT_LINES 32
#define MAX_PLAN_ITEMS 6
#define INDEX_CAPACITY 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_NO_MATCH,
    ST_SYNTAX,
    ST_COMMAND
} StatusCode;

typedef struct {
    char user[MAX_ID + 1];
    char goal[16];
    int level;
    char equipment[16];
    int minutes;
    int64_t sessions;
    int64_t points;
    int64_t total_minutes;
    int64_t total_reps;
    int64_t total_effort;
    int64_t effort_hist[6];
    int64_t muscle_points[5];
    bool active;
} Profile;

typedef struct {
    char ex[MAX_ID + 1];
    char name[MAX_ID + 1];
    char muscle[16];
    char equipment[16];
    int level;
    int minutes;
    int intensity;
} Exercise;

typedef struct {
    char key[MAX_ID + 1];
    int slot;
    int state;
} IndexSlot;

typedef struct {
    IndexSlot slots[INDEX_CAPACITY];
} IdIndex;

typedef struct {
    Profile profiles[MAX_PROFILES];
    int profile_high;
    int profile_count;
    IdIndex profile_index;
    Exercise exercises[MAX_EXERCISES];
    int exercise_count;
    IdIndex exercise_index;
} Registry;

typedef struct {
    int kind;
    char user[MAX_ID + 1];
    bool had_old;
    Profile old_profile;
    int library_count;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char command[16];
    int arg_count;
    char keys[MAX_ARGS][16];
    char values[MAX_ARGS][64];
} ParsedLine;

typedef struct {
    int slot;
    Exercise exercise;
    int64_t score;
} PlanItem;

typedef struct {
    PlanItem items[MAX_PLAN_ITEMS];
    int count;
    int64_t total_minutes;
    int64_t total_score;
} PlanResult;

typedef enum { METRIC_POINTS = 0, METRIC_MINUTES, METRIC_SESSIONS } MetricKind;

typedef struct {
    int position;
    Profile profile;
    int64_t value;
} RankRow;

typedef struct {
    char lines[MAX_OUTPUT_LINES][MAX_LINE];
    int count;
} Output;

extern const char *const DOM_GOALS[3];
extern const char *const DOM_EQUIPMENT[5];
extern const char *const DOM_MUSCLES[5];
extern const char *const DOM_METRICS[3];

StatusCode lex_parse(const char *line, ParsedLine *out);
const char *lex_arg(const ParsedLine *line, const char *key);
StatusCode lex_require(const ParsedLine *line, const char *const *required, int count);
StatusCode lex_int(const ParsedLine *line, const char *key, int64_t low, int64_t high,
                   int64_t *out);
StatusCode lex_choice(const ParsedLine *line, const char *key,
                      const char *const *choices, int count, const char **out);
StatusCode lex_id(const ParsedLine *line, const char *key, size_t maximum, const char **out);
const char *lex_code_name(StatusCode code);

StatusCode dom_build_profile(const ParsedLine *line, Profile *out);
StatusCode dom_build_exercise(const ParsedLine *line, Exercise *out);
void dom_clone_profile(Profile *target, const Profile *source);
void dom_carry_totals(Profile *target, const Profile *source);
bool dom_is_compatible(const Profile *profile, const Exercise *exercise);
int dom_muscle_index(const char *muscle);
int dom_muscle_weight(const char *goal, const char *muscle);
int dom_metric_index(const char *metric);

void reg_init(Registry *registry);
Profile *reg_get_profile(Registry *registry, const char *user);
Exercise *reg_get_exercise(Registry *registry, const char *ex);
StatusCode reg_upsert_profile(Registry *registry, const Profile *profile);
bool reg_remove_profile(Registry *registry, const char *user);
StatusCode reg_add_exercise(Registry *registry, const Exercise *exercise);
void reg_truncate_exercises(Registry *registry, int count);
int reg_profile_count(const Registry *registry);
int reg_exercise_count(const Registry *registry);
int reg_collect_profiles(const Registry *registry, Profile *out, int capacity);

void jrn_init(Journal *journal);
void jrn_record_profile(Journal *journal, const Profile *profile, const char *user);
void jrn_record_library(Journal *journal, int count);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

int64_t srch_exercise_score(const Profile *profile, const Exercise *exercise);
PlanResult srch_build_plan(const Registry *registry, const Profile *profile);
int64_t srch_metric_value(const Profile *profile, MetricKind metric);
int srch_leaderboard(const Registry *registry, MetricKind metric, int limit, RankRow *rows);

void out_init(Output *output);
void out_add(Output *output, const char *text);
void met_report(Output *output, const Profile *profile);
void met_leaderboard(Output *output, const char *metric, const RankRow *rows, int count);

StatusCode ops_register(Registry *registry, Journal *journal, const ParsedLine *line,
                        Output *output);
StatusCode ops_add_exercise(Registry *registry, Journal *journal, const ParsedLine *line,
                            Output *output);
StatusCode ops_plan(Registry *registry, const ParsedLine *line, Output *output);
StatusCode ops_log(Registry *registry, Journal *journal, const ParsedLine *line,
                   Output *output);

#endif
