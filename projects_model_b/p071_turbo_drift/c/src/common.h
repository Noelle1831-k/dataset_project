#ifndef TURBO_DRIFT_COMMON_H
#define TURBO_DRIFT_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TD_MAX_CARS 256
#define TD_MAX_FIELDS 16
#define TD_ALERT_SCORE 1500
#define TD_MAX_WEIGHT 100

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_DUPLICATE, ST_NOT_FOUND,
    ST_EMPTY, ST_SYNTAX, ST_UNKNOWN_COMMAND
} StatusCode;

const char *status_text(StatusCode status);

typedef struct {
    char key[24];
    char value[64];
} Field;

typedef struct {
    char command[32];
    Field fields[TD_MAX_FIELDS];
    int count;
} Lexed;

typedef struct {
    char id[20];
    char name[20];
    int64_t power;
    int64_t grip;
    int64_t weight;
    int64_t runs;
    int64_t total;
    int64_t best;
    int64_t tunes;
    bool alert;
} Car;

typedef struct {
    Car cars[TD_MAX_CARS];
    int count;
    int64_t runs;
} Registry;

typedef struct {
    Car cars[TD_MAX_CARS];
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int depth;
    int capacity;
} Journal;

typedef struct { char car[20]; char name[20]; } RegisterResult;
typedef struct { char car[20]; int64_t power; int64_t grip; } TuneResult;
typedef struct { char car[20]; int64_t score; int64_t best; int64_t runs; } RunResult;
typedef struct { int64_t rank; char car[20]; int64_t best; int64_t total; int64_t runs; } RankRow;
typedef struct {
    int64_t cars; int64_t runs; int64_t best; int64_t total;
    int64_t mean; int64_t median; int64_t p90; int64_t alerts;
} Metrics;

int lex_tokenize(const char *line, Lexed *out, StatusCode *status);
int64_t lex_decode_int(const char *text, StatusCode *status);
const char *lex_get(const Lexed *line, const char *key);
StatusCode lex_require(const Lexed *line, const char *const *required, int nreq,
                       const char *const *optional, int nopt);
StatusCode lex_decode_text(const char *text, char *out, size_t out_size, size_t max_len);

Car dom_make_car(const char *id, const char *name, int64_t power, int64_t grip, int64_t weight);
int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_drift_score(int64_t power, int64_t grip, int64_t weight,
                        int64_t angle, int64_t combo, int64_t speed);
StatusCode dom_build_car(const Lexed *line, Car *out);
void dom_apply_tune(Car *car, int64_t power_delta, int64_t grip_delta);
void dom_record_run(Car *car, int64_t score);

void reg_init(Registry *reg);
bool reg_add(Registry *reg, const Car *car);
Car *reg_get(Registry *reg, const char *car_id);
const Car *reg_get_const(const Registry *reg, const char *car_id);
bool reg_has(const Registry *reg, const char *car_id);
int reg_count(const Registry *reg);
void reg_note_run(Registry *reg);
int64_t reg_run_count(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_destroy(Journal *journal);
bool jrn_capture(Journal *journal, const Registry *reg);
int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t steps, StatusCode *status);

StatusCode ops_register(Registry *reg, Journal *journal, const Lexed *line, RegisterResult *out);
StatusCode ops_tune(Registry *reg, Journal *journal, const Lexed *line, TuneResult *out);
StatusCode ops_run(Registry *reg, Journal *journal, const Lexed *line, RunResult *out);

int srch_leaderboard(const Registry *reg, int64_t limit, int64_t min_score,
                     const char *car_id, RankRow *rows);
void met_evaluate(const Registry *reg, Metrics *metrics);
void met_render_report(const Metrics *metrics, char *buffer, size_t size);
void met_render_rank(const RankRow *row, char *buffer, size_t size);
#endif
