#ifndef MOTION_COMMON_H
#define MOTION_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ATHLETES 96
#define MAX_SAMPLES 512
#define MAX_HISTORY 1024
#define MAX_TOKEN 64
#define MAX_LINE_TOKENS 6
#define LINE_CAP 192

#define ANGLE_MIN_VALUE 0
#define ANGLE_MAX_VALUE 180
#define TICK_MIN_VALUE 0
#define TICK_MAX_VALUE 1000000
#define SCORE_MAX_VALUE 10000
#define DEVIATION_SPAN 180
#define OVEREXTEND_LIMIT 45
#define LOW_SAMPLE_LIMIT 3
#define LEDGER_ENTRY_CAP 96

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    EC_NONE = 0,
    EC_SYNTAX,
    EC_ARG,
    EC_RANGE,
    EC_SPORT,
    EC_JOINT,
    EC_DUP_ID,
    EC_NO_ATHLETE,
    EC_TICK_ORDER,
    EC_ROLLBACK_RANGE,
    EC_UNKNOWN_CMD,
    EC_FULL
} ErrorCode;

typedef struct {
    int64_t tick;
    char joint[MAX_TOKEN];
    int64_t angle;
    int64_t deviation;
    int64_t accuracy;
} Sample;

typedef struct {
    char aid[MAX_TOKEN];
    char sport[MAX_TOKEN];
    int64_t last_tick;
    int sample_count;
    Sample samples[MAX_SAMPLES];
} Athlete;

typedef struct {
    Athlete athletes[MAX_ATHLETES];
    int count;
    int64_t sample_total;
} Registry;

typedef struct {
    char entries[MAX_HISTORY][LEDGER_ENTRY_CAP];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

typedef struct {
    int64_t samples;
    int64_t score;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t min_value;
    int64_t max_value;
    int64_t spread;
    char grade[MAX_TOKEN];
    char flags[MAX_TOKEN];
} Stats;

/* lexer.c */
const char *lex_err_text(int code);
int lex_split(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_parse_name(const char *text, size_t limit, char *out, size_t cap);
int lex_parse_word(const char *text, char *out, size_t cap);
int lex_parse_line(const char *line, char *command, char args[][MAX_TOKEN], int *argc);

/* domain.c */
bool dom_is_sport(const char *token);
bool dom_is_joint(const char *token);
const char *dom_grade_for(int64_t score);
int dom_target_angle(const char *joint, int64_t *out);
void dom_sample_accuracy(const char *joint, int64_t angle, int64_t *deviation, int64_t *accuracy);
int dom_build_athlete(Athlete *out, const char *aid, const char *sport);
int dom_append_sample(Athlete *athlete, int64_t tick, const char *joint, int64_t angle, int64_t *accuracy);
void dom_flags(const Athlete *athlete, char *out, size_t cap);

/* registry.c */
void reg_init(Registry *reg);
Athlete *reg_find(Registry *reg, const char *aid);
int reg_add(Registry *reg, const Athlete *athlete);
int reg_store_sample(Registry *reg, Athlete *athlete, int64_t tick, const char *joint, int64_t angle, int64_t *accuracy);
int reg_collect(Registry *reg, Athlete **out, int cap);
int reg_scored_count(Registry *reg);
bool reg_empty(Registry *reg);

/* journal.c */
void jrn_init(Journal *jrn);
int jrn_record(Journal *jrn, const char *command, char args[][MAX_TOKEN], int argc);
int jrn_truncate(Journal *jrn, int count);

/* metrics.c */
int64_t met_score(const Athlete *athlete);
int met_angles(const Athlete *athlete, int64_t *values, int cap);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
int64_t met_spread(const int64_t *values, int count);
void met_stats(const Athlete *athlete, Stats *stats);
void met_render_eval(const char *aid, const Stats *stats, char *out, size_t cap);
void met_render_report(const char *aid, const Stats *stats, char *out, size_t cap);
void met_render_row(const char *aid, const Stats *stats, char *out, size_t cap);
void met_render_rank(int position, const char *aid, int64_t score, char *out, size_t cap);

/* search.c */
int srch_resolve_sport(const char *token, char *out, size_t cap);
int64_t srch_score(const Athlete *athlete);
bool srch_passes(const Athlete *athlete, const char *sport, int64_t min_score);
int srch_filter(Registry *reg, const char *sport, int64_t min_score, Athlete **out, int cap);
int srch_leader(Registry *reg, int limit, Athlete **out, int cap);

/* ops.c */
void ops_init(Engine *eng);
int ops_register(Engine *eng, const char *aid, const char *sport, bool record);
int ops_capture(Engine *eng, const char *aid, int64_t tick, const char *joint, int64_t angle, bool record, int64_t *accuracy);
int ops_rollback(Engine *eng, int count, int *remaining);
int ops_rebuild(Engine *eng);
int ops_replay(Engine *eng, const char *command, char args[][MAX_TOKEN], int argc);

#endif
