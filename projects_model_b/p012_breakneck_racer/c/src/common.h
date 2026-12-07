#ifndef BREAKNECK_COMMON_H
#define BREAKNECK_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 12
#define LEX_MAX_KEY 16
#define LEX_MAX_VALUE 32
#define OUT_LINE 256
#define REG_MAX_CARS 64
#define REG_MAX_RESULTS 256
#define JRN_MAX_ACTIONS 512

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char code[16];
} Error;

typedef struct {
    char command[16];
    char keys[LEX_MAX_TOKENS][LEX_MAX_KEY];
    char values[LEX_MAX_TOKENS][LEX_MAX_VALUE];
    int count;
    bool blank;
} ParsedLine;

typedef struct {
    char car_id[16];
    int speed;
    int accel;
    int grip;
    int damage;
    int races;
    int dnf;
    int points;
    int best;
    int tune;
} Car;

typedef struct {
    char car_id[16];
    char track[16];
    char mode[8];
    int points;
    int ticks;
    int damage;
    char status[8];
} RaceResult;

typedef struct {
    Car cars[REG_MAX_CARS];
    bool used[REG_MAX_CARS];
    RaceResult results[REG_MAX_RESULTS];
    int result_count;
    int car_count;
} Registry;

typedef struct {
    char kind[12];
    char car_id[16];
    bool has_previous;
    Car previous;
    int result_count;
} JournalAction;

typedef struct {
    JournalAction actions[JRN_MAX_ACTIONS];
    int count;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} OpsEngine;

void lex_error(Error *err, const char *code);
bool lex_parse_line(const char *raw, ParsedLine *line, Error *err);
bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *out, Error *err);
bool lex_token(const char *raw, size_t low, size_t high, char *out, Error *err);
const char *lex_get(const ParsedLine *line, const char *key);
bool lex_has(const ParsedLine *line, const char *key);
bool lex_require(const ParsedLine *line, const char **required, int required_count,
                 const char **optional, int optional_count, Error *err);

bool dom_retired(const Car *car);
bool dom_build_car(const ParsedLine *line, Car *car, Error *err);
int64_t dom_track_signature(const char *track);
bool dom_build_result(const Car *car, const char *track, const char *mode,
                      RaceResult *result, int *new_damage, Error *err);
void dom_apply_result(Car *car, const RaceResult *result, int new_damage);

void reg_init(Registry *reg);
Car *reg_find(Registry *reg, const char *car_id);
bool reg_get(Registry *reg, const char *car_id, Car **out, Error *err);
bool reg_add(Registry *reg, const Car *car, Error *err);
void reg_remove(Registry *reg, const char *car_id);
void reg_restore(Registry *reg, const Car *car);
int reg_list(Registry *reg, Car *out);
void reg_truncate(Registry *reg, int count);
bool reg_append_result(Registry *reg, const RaceResult *result, Error *err);
int64_t reg_total_points(Registry *reg);
int64_t reg_total_races(Registry *reg);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *kind, const char *car_id,
                const Car *previous, int result_count);
int jrn_rollback(Journal *journal, int steps, Registry *reg, Error *err);

void ops_init(OpsEngine *ops, Registry *reg, Journal *journal);
bool ops_register(OpsEngine *ops, const ParsedLine *line, char *out, Error *err);
bool ops_tune(OpsEngine *ops, const ParsedLine *line, char *out, Error *err);
bool ops_race(OpsEngine *ops, const ParsedLine *line, char *out, Error *err);
const char *ops_assess(const Car *car);

bool srch_filter(Registry *reg, const ParsedLine *line, char lines[][OUT_LINE],
                 int *line_count, Error *err);
bool srch_leaderboard(Registry *reg, int top_k, const char *sort_key,
                      char lines[][OUT_LINE], int *line_count, Error *err);
void srch_order(Car *cars, int count, const char *sort_key);

void met_summary(Registry *reg, char *out);
int64_t met_total(Registry *reg);
int met_mean(Registry *reg);
int met_median(Registry *reg);

#endif
