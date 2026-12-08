#ifndef SPEED_RACER_COMMON_H
#define SPEED_RACER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[16];
    char vehicle[16];
    char setup[16];
    int speed;
    int accel;
    int handling;
    int64_t points;
    int64_t races;
    int64_t best_ms;
} Racer;

typedef struct {
    char key[20];
    char value[40];
} Arg;

typedef struct {
    char verb[16];
    Arg args[12];
    int argc;
} CommandLine;

typedef struct {
    Racer *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    char label[16];
    Racer *before;
    int count;
} Frame;

typedef struct {
    Frame *frames;
    int count;
    int capacity;
} Journal;

extern const char *const DOM_VEHICLES[3];
extern const int DOM_VEHICLE_BONUS[3][3];
extern const char *const DOM_SETUPS[3];
extern const int DOM_SETUP_BONUS[3][3];
extern const char *const DOM_TRACKS[3];
extern const int DOM_TRACK_WEIGHTS[3][4];
extern const char *const DOM_WEATHERS[3];

StatusCode lex_parse_line(const char *line, CommandLine *command);
bool lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out);
bool lex_valid_id(const char *value, char *out, size_t size);
bool lex_choice(const char *value, const char *const *allowed, int count, char *out, size_t size);
bool lex_require(const CommandLine *command, const char *const *required, int req_count,
                 const char *const *optional, int opt_count);
const char *lex_value(const CommandLine *command, const char *key);
const char *lex_status_name(StatusCode status);

void dom_effective(const Racer *racer, int effective[3]);
bool dom_build_racer(const char *id, const char *vehicle, int speed, int accel,
                     int handling, Racer *racer);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_count(const Registry *registry);
StatusCode reg_add(Registry *registry, const Racer *racer);
Racer *reg_find(Registry *registry, const char *id);
Racer *reg_snapshot(Registry *registry, int *count);
void reg_restore(Registry *registry, const Racer *records, int count);

StatusCode ops_register(Registry *registry, const CommandLine *command);
StatusCode ops_tune(Registry *registry, const CommandLine *command);
StatusCode ops_race(Registry *registry, const CommandLine *command);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *label, Racer *before, int count);
int jrn_size(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

StatusCode srch_filter(Registry *registry, const CommandLine *command);
StatusCode srch_leaderboard(Registry *registry, int64_t top);

int64_t met_simulate(const Racer *racer, const char *track, const char *weather);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
int met_outliers(const int64_t *values, int count);
StatusCode met_report(Registry *registry, const char *racer_id);

#endif
