#ifndef GALACTIC_COMMON_H
#define GALACTIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PILOTS 128
#define MAX_SECTORS 128
#define MAX_FIELDS 8
#define MAX_ID 24
#define MAX_OUT_LINES 16
#define MAX_OUTPUT_LEN 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_NOT_READY,
    ST_PILOT_DOWN,
    ST_SECTOR_CLEARED,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef enum { PILOT_ACTIVE = 0, PILOT_DOWN = 1 } PilotState;
typedef enum { SECTOR_OPEN = 0, SECTOR_CLEARED = 1 } SectorState;

typedef struct {
    char ident[MAX_ID + 1];
    int64_t ship;
    int64_t hull;
    int64_t max_hull;
    PilotState status;
    int64_t kills;
    int64_t score;
    int64_t shots;
} Pilot;

typedef struct {
    char ident[MAX_ID + 1];
    int64_t threat;
    int64_t integrity;
    int64_t max_integrity;
    int64_t reward;
    SectorState status;
    int64_t visits;
    int64_t damage;
} Sector;

typedef struct {
    char key[16];
    char value[64];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    bool initialized;
    char galaxy[MAX_ID + 1];
    Pilot pilots[MAX_PILOTS];
    int pilot_count;
    Sector sectors[MAX_SECTORS];
    int sector_count;
} Registry;

typedef struct {
    Registry *frames;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char items[MAX_OUT_LINES][MAX_OUTPUT_LEN];
    int count;
} Output;

typedef struct {
    int64_t pilots;
    int64_t active;
    int64_t sectors;
    int64_t cleared;
    int64_t kills;
    int64_t mean_score;
    int64_t median_score;
    int64_t mean_hull;
    int64_t power;
    int64_t history;
} Metrics;

const char *st_text(StatusCode status);
const char *pilot_state_text(PilotState state);
const char *sector_state_text(SectorState state);

void out_init(Output *output);
bool out_add(Output *output, const char *line);

StatusCode lex_split_line(const char *line, char *command, Fields *fields,
                          bool *blank);
StatusCode lex_parse_int(const char *value, int64_t low, int64_t high,
                         int64_t *result);
StatusCode lex_parse_id(const char *value, char *result, size_t limit);
const Field *lex_field(const Fields *fields, const char *key);
StatusCode lex_require_keys(const Fields *fields, const char *const *expected,
                            int expected_count);

int64_t dom_pilot_hull(int64_t ship);
int64_t dom_sector_integrity(int64_t threat);
int64_t dom_sector_reward(int64_t threat);
Pilot dom_make_pilot(const char *ident, int64_t ship);
Sector dom_make_sector(const char *ident, int64_t threat);
int64_t dom_attack_power(int64_t ship, int64_t weapon);
int64_t dom_sector_damage(int64_t power, int64_t threat);
int64_t dom_counter_damage(int64_t threat, int64_t ship);
bool dom_pilot_down(const Pilot *pilot);
void dom_apply_counter(Pilot *pilot, int64_t amount);

void reg_reset(Registry *registry, const char *galaxy);
void reg_add_pilot(Registry *registry, const Pilot *pilot);
void reg_add_sector(Registry *registry, const Sector *sector);
Pilot *reg_find_pilot(Registry *registry, const char *ident);
Sector *reg_find_sector(Registry *registry, const char *ident);
void reg_restore(Registry *registry, const Registry *snapshot);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
size_t jrn_depth(const Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int64_t *restored);
int64_t jrn_usage(const Journal *journal);
void jrn_dispose(Journal *journal);

StatusCode ops_init(Engine *engine, const Fields *fields, Output *output);
StatusCode ops_register(Engine *engine, const Fields *fields, Output *output);
StatusCode ops_scan(Engine *engine, const Fields *fields, Output *output);
StatusCode ops_engage(Engine *engine, const Fields *fields, Output *output);
StatusCode ops_rollback(Engine *engine, const Fields *fields, Output *output);

bool srch_metric_value(const Pilot *pilot, const char *metric, int64_t *value);
int srch_rank(const Registry *registry, const char *metric, int64_t limit,
              const Pilot **ordered);
int64_t srch_active_count(const Registry *registry);
int64_t srch_count_status(const Registry *registry, SectorState status);
int64_t srch_total_power(const Registry *registry);

int64_t met_floor_mean(int64_t total, int64_t count);
int64_t met_lower_median(int64_t *values, int count);
Metrics met_compute(const Registry *registry, int64_t history);
void met_stats_line(const Metrics *metrics, char *line, size_t size);
void met_rank_row(int64_t place, const Pilot *pilot, const char *metric,
                  char *line, size_t size);

#endif
