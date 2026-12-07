#ifndef SPEED_MASTER_COMMON_H
#define SPEED_MASTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SM_ID_MAX 16
#define SM_KEY_MAX 16
#define SM_VAL_MAX 64
#define SM_LINE_MAX 1024
#define SM_MAX_PAIRS 16
#define SM_LINE_BUF 64

#define SM_POWER_LOW 1
#define SM_POWER_HIGH 2000
#define SM_GRIP_LOW 0
#define SM_GRIP_HIGH 10000
#define SM_LENGTH_LOW 100
#define SM_LENGTH_HIGH 100000
#define SM_CORNERS_LOW 1
#define SM_CORNERS_HIGH 200
#define SM_PAR_LOW 1000
#define SM_PAR_HIGH 600000
#define SM_TIME_LOW 1000
#define SM_TIME_HIGH 900000
#define SM_BOOST_LOW 0
#define SM_BOOST_HIGH 10
#define SM_K_LOW 1
#define SM_K_HIGH 50
#define SM_STEPS_LOW 1
#define SM_STEPS_HIGH 100

typedef enum {
  ST_OK = 0,
  ST_BAD_SYNTAX,
  ST_BAD_ARG,
  ST_BAD_TYPE,
  ST_RANGE,
  ST_DUPLICATE,
  ST_NOT_FOUND,
  ST_EMPTY,
  ST_STATE
} StatusCode;

typedef struct {
  char key[SM_KEY_MAX + 1];
  char value[SM_VAL_MAX + 1];
} Pair;

typedef struct {
  char id[SM_ID_MAX + 1];
  char klass[8];
  int64_t power;
  int64_t grip;
} Car;

typedef struct {
  char id[SM_ID_MAX + 1];
  int64_t length;
  int64_t corners;
  int64_t par;
} Track;

typedef struct {
  char car[SM_ID_MAX + 1];
  char track[SM_ID_MAX + 1];
  int64_t time;
  int64_t boost;
  int64_t clean;
} Lap;

typedef struct {
  Car *cars;
  int car_count;
  int car_cap;
  Track *tracks;
  int track_count;
  int track_cap;
  Lap *laps;
  int lap_count;
  int lap_cap;
} Registry;

typedef struct {
  Registry *items;
  int count;
  int cap;
} Journal;

typedef struct {
  char *items[SM_LINE_BUF];
  int count;
} LineBuf;

typedef struct {
  char car[SM_ID_MAX + 1];
  int64_t best;
  int laps;
} RankEntry;

typedef struct {
  int64_t count;
  int64_t avg;
  int64_t median;
  int64_t p90;
  int64_t best;
} Stats;

typedef struct {
  int64_t cars;
  int64_t tracks;
  int64_t laps;
  int64_t clean;
} Counts;

StatusCode lex_decode(const char *line, char *command, Pair *pairs, int *pair_count);
StatusCode lex_parse_int(const char *raw, int64_t *value);
StatusCode lex_parse_id(const char *raw, char *out);
StatusCode lex_require(const Pair *pairs, int pair_count, const char *const *keys,
                       int key_count, const char **values);
StatusCode lex_bounded(int64_t value, int64_t low, int64_t high, int64_t *out);
const char *lex_error_code(StatusCode status);

StatusCode dom_classify(const char *raw, char *out);
Car dom_make_car(const char *id, const char *klass, int64_t power, int64_t grip);
Track dom_make_track(const char *id, int64_t length, int64_t corners, int64_t par);
Lap dom_make_lap(const char *car, const char *track, int64_t time, int64_t boost,
                 int64_t clean);
const char *dom_tier_for(int64_t score);
int64_t dom_form_score(const Car *car, int64_t clean_laps, int64_t boost_total);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_has_car(const Registry *reg, const char *id);
bool reg_has_track(const Registry *reg, const char *id);
StatusCode reg_add_car(Registry *reg, const Car *car);
StatusCode reg_add_track(Registry *reg, const Track *track);
StatusCode reg_add_lap(Registry *reg, const Lap *lap);
const Car *reg_find_car(const Registry *reg, const char *id);
const Track *reg_find_track(const Registry *reg, const char *id);
int reg_count_laps_of_car(const Registry *reg, const char *car_id, const char *track_id);
int reg_car_lap_count(const Registry *reg, const char *car_id);
void reg_counts(const Registry *reg, Counts *out);
StatusCode reg_copy(Registry *dst, const Registry *src);
void reg_restore(Registry *reg, const Registry *snap);

StatusCode jrn_init(Journal *journal, int capacity);
void jrn_free(Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *reg);
int jrn_depth(const Journal *journal);
StatusCode jrn_target(const Journal *journal, int steps, Registry *out);
StatusCode jrn_rewind(Journal *journal, int steps);

StatusCode ops_register(Registry *reg, Journal *journal, const Pair *pairs, int pair_count,
                        LineBuf *out);
StatusCode ops_track(Registry *reg, Journal *journal, const Pair *pairs, int pair_count,
                     LineBuf *out);
StatusCode ops_lap(Registry *reg, Journal *journal, const Pair *pairs, int pair_count,
                   LineBuf *out);
StatusCode ops_form(const Registry *reg, const Pair *pairs, int pair_count, LineBuf *out);

StatusCode srch_rank(const Registry *reg, const char *track_id, int64_t limit,
                     RankEntry *entries, int *entry_count);
StatusCode srch_format_rank(const Registry *reg, const char *track_id,
                            const RankEntry *entries, int entry_count, LineBuf *out);

void met_summarise(const int64_t *times, int count, Stats *out);
StatusCode met_format_report(const Registry *reg, LineBuf *out);
void met_format_form(char *buffer, size_t cap, const char *car_id, int64_t score,
                     const char *tier, int64_t laps);

void lb_clear(LineBuf *out);
void lb_push(LineBuf *out, const char *text);

#endif
