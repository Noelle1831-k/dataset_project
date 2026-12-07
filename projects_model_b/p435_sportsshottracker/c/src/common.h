#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ATHLETES 64
#define MAX_SHOTS 1024
#define JOURNAL_LIMIT 64
#define ID_CAP 25
#define NAME_CAP 25
#define SPORT_CAP 16
#define TYPE_CAP 16
#define OUTCOME_CAP 16
#define ZONE_CAP 8
#define CMD_CAP 16
#define KEY_CAP 16
#define VALUE_CAP 64
#define ARG_CAP 32
#define LINE_CAP 256
#define MAX_LINES 64
#define SPORT_COUNT 3
#define SHOT_TYPE_COUNT 5
#define OUTCOME_COUNT 2
#define ZONE_COUNT 5
#define METRIC_COUNT 3
#define ALERT_MIN_ATTEMPTS 5
#define HOT_ACC_BPS 4000
#define COLD_ACC_BPS 3500
#define STREAK_LENGTH 3

typedef enum {
    ST_OK = 0,
    ST_BAD_SYNTAX,
    ST_BAD_ARG,
    ST_UNKNOWN_CMD,
    ST_DUP_ID,
    ST_DUP_SHOT,
    ST_NO_ATHLETE,
    ST_NO_SHOT,
    ST_RANGE,
    ST_ROLLBACK_EMPTY,
    ST_ROLLBACK_RANGE
} StatusCode;

typedef struct {
    char id[ID_CAP];
    char name[NAME_CAP];
    char sport[SPORT_CAP];
} Athlete;

typedef struct {
    int64_t shot_id;
    char athlete_id[ID_CAP];
    char shot_type[TYPE_CAP];
    int64_t dist;
    char outcome[OUTCOME_CAP];
} Shot;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Arg;

typedef struct {
    char command[CMD_CAP];
    Arg args[ARG_CAP];
    int count;
} Args;

typedef struct {
    Athlete athletes[MAX_ATHLETES];
    int athlete_count;
    Shot shots[MAX_SHOTS];
    int shot_count;
} Registry;

typedef struct {
    char label[16];
    Athlete *athletes;
    int athlete_count;
    Shot *shots;
    int shot_count;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpEngine;

typedef struct {
    char id[ID_CAP];
    char name[NAME_CAP];
    char sport[SPORT_CAP];
} RegisterResult;

typedef struct {
    int64_t shot;
    char athlete[ID_CAP];
    int64_t dist;
    char outcome[OUTCOME_CAP];
} LogResult;

typedef struct {
    int64_t shot;
    int64_t dist;
    char outcome[OUTCOME_CAP];
} UpdateResult;

typedef struct {
    int64_t shot;
    char athlete[ID_CAP];
} RemoveResult;

typedef struct {
    int64_t steps;
    int64_t shots;
    int64_t athletes;
} RollbackResult;

typedef struct {
    bool has_type;
    bool has_outcome;
    char type[TYPE_CAP];
    char outcome[OUTCOME_CAP];
    int64_t min_dist;
    int64_t max_dist;
} Filters;

typedef struct {
    char athlete_id[ID_CAP];
    char name[NAME_CAP];
    char sport[SPORT_CAP];
    int64_t attempts;
    int64_t made;
    int64_t acc_bps;
    int64_t rank;
} Entry;

typedef struct {
    int64_t attempts;
    int64_t made;
    int64_t missed;
    int64_t acc_bps;
    int64_t avg;
    int64_t median;
    int64_t p90;
    char hot[ZONE_CAP];
} Summary;

extern const char *const SPORTS[SPORT_COUNT];
extern const char *const SHOT_TYPES[SHOT_TYPE_COUNT];
extern const char *const OUTCOMES[OUTCOME_COUNT];
extern const char *const ZONES[ZONE_COUNT];
extern const char *const METRICS[METRIC_COUNT];

StatusCode lex_tokenize(const char *line, Args *args);
const char *lex_fetch(const Args *args, const char *key);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_id(const char *text, char *out, size_t cap);
StatusCode lex_decode_choice(const char *text, const char *const *allowed, int allowed_count,
                             char *out, size_t cap);
StatusCode lex_check_keys(const Args *args, const char *const *allowed, int allowed_count);
const char *lex_status_code(StatusCode status);

void dom_set_athlete(Athlete *athlete, const char *id, const char *name, const char *sport);
void dom_set_shot(Shot *shot, int64_t shot_id, const char *athlete_id, const char *shot_type,
                  int64_t dist, const char *outcome);
int dom_zone_index(int64_t dist);
const char *dom_zone_of(int64_t dist);
bool dom_is_made(const Shot *shot);

void reg_init(Registry *registry);
int reg_count_athletes(const Registry *registry);
int reg_count_shots(const Registry *registry);
bool reg_has_athlete(const Registry *registry, const char *athlete_id);
Athlete *reg_find_athlete(Registry *registry, const char *athlete_id);
StatusCode reg_add_athlete(Registry *registry, const Athlete *athlete);
Shot *reg_find_shot(Registry *registry, int64_t shot_id);
StatusCode reg_add_shot(Registry *registry, const Shot *shot);
StatusCode reg_replace_shot(Registry *registry, const Shot *shot);
StatusCode reg_remove_shot(Registry *registry, int64_t shot_id, Shot *out);
int reg_shots_for(const Registry *registry, const char *athlete_id, Shot *out, int cap);
int reg_all_athletes(const Registry *registry, Athlete *out, int cap);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record(Journal *journal, const char *label, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, int steps, Registry *registry, RollbackResult *out);

StatusCode ops_register(OpEngine *engine, const Args *args, RegisterResult *out);
StatusCode ops_log(OpEngine *engine, const Args *args, LogResult *out);
StatusCode ops_update(OpEngine *engine, const Args *args, UpdateResult *out);
StatusCode ops_remove(OpEngine *engine, const Args *args, RemoveResult *out);
StatusCode ops_rollback(OpEngine *engine, const Args *args, RollbackResult *out);
const char *ops_alert_for(const OpEngine *engine, const char *athlete_id);

StatusCode srch_parse_filters(const Args *args, Filters *filters);
bool srch_matches(const Shot *shot, const Filters *filters);
int srch_select(const Shot *shots, int count, const Filters *filters, Shot *out, int cap);
int srch_sort_distance(const Shot *shots, int count, Shot *out, int cap);
void srch_rank_athletes(Entry *entries, int count, const char *metric);
bool srch_parse_metric(const char *text, char *out, size_t cap);

int64_t met_lower_median(const int64_t *values, int count);
int64_t met_nearest_rank(const int64_t *values, int count, int percent);
void met_hot_zone(const Shot *shots, int count, char *out, size_t cap);
void met_summarize(const Shot *shots, int count, Summary *out);
void met_format_report(const Athlete *athlete, const Summary *stats, const char *alert,
                       char *out, size_t cap);
int met_format_leaderboard(const char *metric, const Entry *entries, int count,
                           char (*lines)[LINE_CAP], int cap);
void met_format_update(const UpdateResult *payload, char *out, size_t cap);

#endif
