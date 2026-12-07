#ifndef CITY_SPRINT_COMMON_H
#define CITY_SPRINT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_RACERS 64
#define ID_LEN 16
#define COMMAND_LEN 20
#define PAIR_MAX 8
#define KEY_LEN 24
#define VALUE_LEN 40
#define ERROR_LEN 24
#define LINE_LEN 512
#define JOURNAL_CAP 128

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { CAR_VIPER = 0, CAR_PHANTOM, CAR_COMET, CAR_TITAN } CarKind;
typedef enum { RS_READY = 0, RS_RACED, RS_PENALTY, RS_BANNED } RacerStatus;
typedef enum { WEATHER_DRY = 0, WEATHER_WET } WeatherKind;
typedef enum { MET_NET = 0, MET_BEST, MET_RUNS } MetricKind;

typedef struct {
    char code[ERROR_LEN];
} Err;

typedef struct {
    char key[KEY_LEN];
    char value[VALUE_LEN];
} Pair;

typedef struct {
    char name[COMMAND_LEN];
    Pair pairs[PAIR_MAX];
    int pair_count;
} Command;

typedef struct {
    char id[ID_LEN];
    CarKind car;
    int pace;
    int grip;
    RacerStatus status;
    int64_t score;
    int64_t penalty;
    int64_t best_ms;
    int runs;
} Racer;

typedef struct {
    Racer items[MAX_RACERS];
    int count;
} Registry;

typedef struct {
    Registry *snapshots;
    int count;
    int capacity;
} Journal;

typedef struct {
    bool has_status;
    RacerStatus status;
    bool has_car;
    CarKind car;
    bool has_min_net;
    int64_t min_net;
} FilterSpec;

typedef struct {
    Racer racer;
    int64_t value;
} LeaderRow;

typedef struct {
    int64_t time;
    int64_t points;
    Racer racer;
} SprintResult;

void err_set(Err *err, const char *code);
StatusCode lex_parse_line(const char *line, Command *command, Err *err);
const char *lex_value(const Command *command, const char *key);
bool lex_check_keys(const Command *command, const char *allowed[], int allowed_count, Err *err);
bool lex_int(const Command *command, const char *key, int64_t minimum, int64_t maximum,
             bool required, int64_t fallback, int64_t *out, Err *err);
bool lex_id(const Command *command, const char *key, bool required, char *out, Err *err);
bool lex_car(const Command *command, const char *key, bool required, CarKind *out, Err *err);
bool lex_status(const Command *command, const char *key, bool required, RacerStatus *out, Err *err);
bool lex_weather(const Command *command, const char *key, bool required, WeatherKind *out, Err *err);
bool lex_metric(const Command *command, const char *key, bool required, MetricKind *out, Err *err);

const char *dom_car_name(CarKind car);
const char *dom_status_name(RacerStatus status);
const char *dom_metric_name(MetricKind metric);
bool dom_car_from_text(const char *text, CarKind *out);
bool dom_status_from_text(const char *text, RacerStatus *out);
bool dom_weather_from_text(const char *text, WeatherKind *out);
bool dom_metric_from_text(const char *text, MetricKind *out);
bool dom_make_racer(Racer *racer, const char *id, CarKind car, int pace, int grip);
bool dom_valid(const Racer *racer);
int64_t dom_net(const Racer *racer);
int64_t dom_lap_ms(const Racer *racer, int traffic, WeatherKind weather);
int64_t dom_race_time(const Racer *racer, int laps, int traffic, WeatherKind weather);
int64_t dom_award_points(int64_t total_ms);

void reg_init(Registry *registry);
Racer *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Racer *racer, Err *err);
int reg_size(const Registry *registry);
int reg_all(const Registry *registry, Racer *output, int maximum);
int reg_status_count(const Registry *registry, RacerStatus status);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry, Err *err);
bool jrn_undo(Journal *journal, Registry *registry);
int jrn_depth(const Journal *journal);

bool ops_register(Registry *registry, Journal *journal, const char *id, CarKind car,
                  int pace, int grip, Racer *out, Err *err);
bool ops_sprint(Registry *registry, Journal *journal, const char *id, int laps,
                int traffic, WeatherKind weather, SprintResult *out, Err *err);
bool ops_penalty(Registry *registry, Journal *journal, const char *id, int points,
                 Racer *out, Err *err);

int srch_filter(const Registry *registry, const FilterSpec *spec, Racer *output, int maximum);
int srch_leader(const Registry *registry, MetricKind metric, int limit,
                LeaderRow *output, int maximum);
const char *srch_top_car(const Registry *registry);

void met_racer_line(const Racer *racer);
void met_inspect_line(const Racer *racer);
void met_filter(const Racer *rows, int count);
void met_leaderboard(MetricKind metric, const LeaderRow *rows, int count);
void met_report(const Registry *registry);
int64_t met_floor_div(int64_t total, int64_t divisor);
int64_t met_median(int64_t *values, int count);
int64_t met_percentile_90(int64_t *values, int count);

#endif
