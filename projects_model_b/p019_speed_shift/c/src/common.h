#ifndef P019_COMMON_H
#define P019_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 12
#define MAX_TOKENS 10
#define MAX_CARS 64
#define MAX_RACES 16
#define MAX_ENTRANTS 8
#define MAX_CSV 8
#define MAX_LINES 96
#define LINE_LEN 160
#define MAX_JOURNAL 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char rows[MAX_LINES][LINE_LEN];
    int count;
} Lines;

typedef struct {
    char id[ID_MAX + 1];
    int64_t top;
    int64_t accel;
    int64_t grip;
} Car;

typedef struct {
    char id[ID_MAX + 1];
    int64_t top;
    int64_t accel;
    int64_t grip;
    int64_t gear;
    int64_t speed;
    int64_t dist;
    int64_t laps;
    int64_t tick;
    int finished;
} Entrant;

typedef struct {
    char id[ID_MAX + 1];
    int64_t laps;
    int64_t track;
    int64_t tick;
    char order[MAX_ENTRANTS][ID_MAX + 1];
    int order_count;
    Entrant entrants[MAX_ENTRANTS];
    int entrant_count;
} Race;

typedef struct {
    Car cars[MAX_CARS];
    int car_count;
    Race races[MAX_RACES];
    int race_count;
} Registry;

typedef struct {
    char race[ID_MAX + 1];
    char car[ID_MAX + 1];
    int64_t tick;
    Entrant entrants[MAX_ENTRANTS];
    int entrant_count;
} JournalEntry;

typedef struct {
    int count;
} Journal;

typedef struct {
    int64_t speed;
    int64_t dist;
    int64_t gear;
} Advance;

void lines_reset(Lines *out);
void lines_add(Lines *out, const char *fmt, ...);
void err_add(Lines *out, const char *code);

int lex_tokenize(char *line, char **tokens, int max_tokens);
int lex_valid_id(const char *text);
int lex_decode_int(const char *text, int64_t *out);
int lex_decode_bounded(const char *text, int64_t lo, int64_t hi, int64_t *out);
int lex_split_csv(char *text, char **items, int max_items);

int64_t dom_gear_cap(int64_t top, int64_t gear);
Car dom_build_car(const char *id, int64_t top, int64_t accel, int64_t grip);
Entrant dom_build_entrant(const Car *car);
int64_t dom_effective_cap(const Entrant *car, int64_t gear);
Advance dom_advance(const Entrant *car, int64_t gear);
int64_t dom_laps_for(int64_t dist, int64_t track);

void reg_init(Registry *reg);
int reg_add_car(Registry *reg, const Car *car);
Car *reg_find_car(Registry *reg, const char *id);
int reg_has_car(const Registry *reg, const char *id);
int reg_add_race(Registry *reg, const Race *race);
Race *reg_find_race(Registry *reg, const char *id);
Entrant *reg_entrant(Race *race, const char *id);
int reg_car_count(const Registry *reg);

void jrn_init(Journal *jrn);
int jrn_record(Journal *jrn, const char *race, const char *car, int64_t tick, const Race *race_src);
int jrn_rewind(Journal *jrn, const char *race_id, JournalEntry *out);
int jrn_depth(const Journal *jrn);

int srch_collect(const Registry *reg, int64_t min_top, int64_t min_grip, Car *out, int cap);
void srch_render_filter(const Registry *reg, int64_t min_top, int64_t min_grip, Lines *out);
int srch_standings(const Race *race, Entrant *out, int cap);
void srch_render_board(const Race *race, int64_t limit, Lines *out);

int64_t met_mean(const int64_t *vals, int n);
int64_t met_upper_median(const int64_t *vals, int n);
int met_values(const Race *race, int64_t *out, int cap);
void met_render_stats(const Race *race, Lines *out);

StatusCode ops_register(Registry *reg, char **tokens, int ntok, Lines *out);
StatusCode ops_race(Registry *reg, char **tokens, int ntok, Lines *out);
StatusCode ops_shift(Registry *reg, Journal *jrn, char **tokens, int ntok, Lines *out);
StatusCode ops_rollback(Registry *reg, Journal *jrn, char **tokens, int ntok, Lines *out);

StatusCode cli_dispatch(Registry *reg, Journal *jrn, char **tokens, int ntok, Lines *out);
int cli_run(void);

#endif
