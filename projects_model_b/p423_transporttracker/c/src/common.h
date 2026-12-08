#ifndef TRANSPORT_COMMON_H
#define TRANSPORT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define LEX_MAX_TOKENS 16
#define LEX_TOKEN_MAX 32
#define OUT_MAX_LINES 600
#define OUT_LINE_MAX 128

#define MAX_VEHICLES 512
#define MAX_JOURNAL 4096
#define ID_MAX 25
#define MODE_MAX 8
#define ROUTE_MAX 17

#define SCORE_BASE 10000
#define LOAD_DIVISOR 4
#define DELAY_FACTOR 4
#define DELAY_PENALTY_CAP 4000
#define DELAY_ALERT_SEC 300
#define MIN_STOP_INDEX 0
#define MAX_STOP_INDEX 999
#define MIN_DELAY_SEC (-600)
#define MAX_DELAY_SEC 3600
#define CAP_MIN 1
#define CAP_MAX 200
#define MAX_ROLLBACK 1000000
#define RANK_MIN 1
#define RANK_MAX 200
#define FILTER_MAX_PAIRS 3

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_EXISTS,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char vid[ID_MAX];
    char mode[MODE_MAX];
    char route[ROUTE_MAX];
    int64_t capacity;
    int64_t stop_index;
    int64_t delay_sec;
    int64_t passengers;
} Vehicle;

typedef struct {
    Vehicle items[MAX_VEHICLES];
    int count;
    int64_t mode_counts[3];
} Registry;

typedef struct {
    char vid[ID_MAX];
    int had_before;
    Vehicle before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int len;
} Journal;

typedef struct {
    char mode[MODE_MAX];
    char status[8];
    char route[ROUTE_MAX];
    int has_min;
    int has_max;
    int64_t min_score;
    int64_t max_score;
} Filter;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
} Out;

void dom_copy(char *dst, size_t cap, const char *src);

/* lexer.c */
StatusCode lex_split(const char *line, char (*tokens)[LEX_TOKEN_MAX], int *count);
int lex_is_int(const char *token);
StatusCode lex_parse_int(const char *token, int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_parse_word(const char *token, size_t lo_len, size_t hi_len,
                          char *out, size_t cap);
StatusCode lex_parse_pairs(char (*tokens)[LEX_TOKEN_MAX], int argc,
                           const char **allowed, int allowed_count,
                           int min_pairs, int max_pairs,
                           char keys[][LEX_TOKEN_MAX], char vals[][LEX_TOKEN_MAX],
                           int *pair_count);

/* domain.c */
int dom_mode_index(const char *mode);
const char *dom_mode_name(int idx);
const char *dom_status_of(const Vehicle *vehicle);
int64_t dom_load_penalty(const Vehicle *vehicle);
int64_t dom_delay_penalty(const Vehicle *vehicle);
int64_t dom_score_of(const Vehicle *vehicle);
Vehicle dom_make_vehicle(const char *vid, const char *mode, const char *route,
                         int64_t capacity);
int dom_passengers_fit(const Vehicle *vehicle, int64_t passengers);

/* registry.c */
void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *vid);
StatusCode reg_add(Registry *reg, const Vehicle *vehicle);
StatusCode reg_replace(Registry *reg, const Vehicle *vehicle);
StatusCode reg_drop(Registry *reg, const char *vid);
int64_t reg_mode_count(const Registry *reg, int mode_idx);
int64_t reg_total_passengers(const Registry *reg);
int reg_sorted(const Registry *reg, const Vehicle **out, int max);

/* journal.c */
void jrn_init(Journal *log);
StatusCode jrn_record(Journal *log, const char *vid, const Vehicle *before);
int64_t jrn_remaining(const Journal *log);
int64_t jrn_replay(Journal *log, Registry *reg, int64_t limit);

/* ops.c */
StatusCode ops_register(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                        int argc, Out *out);
StatusCode ops_update(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                      int argc, Out *out);
StatusCode ops_remove(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                      int argc, Out *out);
StatusCode ops_rollback(Registry *reg, Journal *log, char (*args)[LEX_TOKEN_MAX],
                        int argc, Out *out);

/* search.c */
StatusCode srch_parse_filter(char (*args)[LEX_TOKEN_MAX], int argc, Filter *filter);
int srch_matches(const Vehicle *vehicle, const Filter *filter);
StatusCode srch_render_filter(const Registry *reg, char (*args)[LEX_TOKEN_MAX],
                              int argc, Out *out);
StatusCode srch_render_leaderboard(const Registry *reg, char (*args)[LEX_TOKEN_MAX],
                                   int argc, Out *out);

/* metrics.c */
void met_out_init(Out *out);
void met_add(Out *out, const char *fmt, ...);
int64_t met_trunc_div(int64_t total, int64_t count);
int64_t met_average(const int64_t *values, int n);
int64_t met_median_x2(const int64_t *values, int n);
int64_t met_p90(const int64_t *values, int n);
int64_t met_outliers(const int64_t *values, int n);
StatusCode met_render_report(const Registry *reg, Out *out);

#endif
