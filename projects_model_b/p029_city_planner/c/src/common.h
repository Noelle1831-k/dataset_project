#ifndef CITY_PLANNER_COMMON_H
#define CITY_PLANNER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define CITY_MAX_ID 17
#define CITY_MAX_BUILDINGS 256
#define CITY_MAX_SNAPSHOTS 50
#define CITY_MAX_LEVEL 5
#define CITY_LINE_CAP 512
#define CITY_LINES_PER_RESPONSE 64
#define CITY_MAX_FIELDS 8

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_COMMAND,
    ST_RANGE,
    ST_STATE,
    ST_KIND,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_FUNDS,
    ST_LIMIT,
    ST_EMPTY,
    ST_MODE,
    ST_SORT
} StatusCode;

typedef enum {
    KIND_RES = 0,
    KIND_COM = 1,
    KIND_IND = 2
} Kind;

typedef struct {
    int64_t cost;
    int64_t upgrade;
    int64_t tax;
    int64_t upkeep;
    int64_t housing;
    int64_t jobs;
} Profile;

typedef struct {
    char ident[CITY_MAX_ID];
    Kind kind;
    char district[CITY_MAX_ID];
    int level;
} Building;

typedef struct {
    bool active;
    int64_t tick;
    int64_t treasury;
    int64_t population;
    int64_t happiness;
    Building items[CITY_MAX_BUILDINGS];
    int count;
} CityState;

typedef struct {
    CityState state;
} Registry;

typedef struct {
    char label[16];
    CityState state;
} Snapshot;

typedef struct {
    Snapshot entries[CITY_MAX_SNAPSHOTS];
    int count;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    int64_t capacity;
    int64_t jobs;
    int64_t tax;
    int64_t upkeep;
} Totals;

typedef struct {
    int counts[3];
} KindCounts;

typedef struct {
    char district[CITY_MAX_ID];
    int buildings;
    int64_t capacity;
    int64_t jobs;
    int64_t tax;
    int64_t upkeep;
    int64_t score;
} DistrictRow;

typedef struct {
    char key[10];
    char value[24];
} Field;

typedef struct {
    bool present;
    bool stop;
    char command[10];
    int field_count;
    Field fields[CITY_MAX_FIELDS];
} ParsedRequest;

typedef struct {
    char lines[CITY_LINES_PER_RESPONSE][CITY_LINE_CAP];
    int count;
} LineBuffer;

static inline void lb_reset(LineBuffer *buffer) {
    buffer->count = 0;
}

static inline int lb_add(LineBuffer *buffer, const char *text) {
    if (buffer->count >= CITY_LINES_PER_RESPONSE) {
        return 0;
    }
    snprintf(buffer->lines[buffer->count], CITY_LINE_CAP, "%s", text);
    buffer->count += 1;
    return 1;
}

const char *status_code_name(StatusCode code);
StatusCode lex_parse_line(const char *line, ParsedRequest *request);
bool lex_has_field(const ParsedRequest *request, const char *key);
const char *lex_field(const ParsedRequest *request, const char *key);
StatusCode lex_parse_int(const ParsedRequest *request, const char *key,
                         int64_t fallback, int64_t low, int64_t high,
                         int64_t *value);
StatusCode lex_parse_ident(const ParsedRequest *request, const char *key,
                           bool required, char *output, size_t capacity);
StatusCode lex_parse_choice(const ParsedRequest *request, const char *key,
                            const char *const *valid, int valid_count,
                            const char *fallback, StatusCode error_code,
                            char *output, size_t capacity);

StatusCode dom_parse_kind(const char *text, Kind *kind);
const char *dom_kind_name(Kind kind);
const Profile *dom_profile(Kind kind);
void dom_new_state(int64_t budget, CityState *state);
StatusCode dom_make_building(const char *ident, const char *kind,
                             const char *district, Building *building);
int64_t dom_tax(const Building *building);
int64_t dom_upkeep(const Building *building);
int64_t dom_capacity(const Building *building);
int64_t dom_jobs(const Building *building);
int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_target_population(int64_t capacity, int64_t jobs);
int64_t dom_move_population(int64_t current, int64_t target);
int64_t dom_happiness_target(int64_t population, int64_t capacity, int64_t jobs);
int64_t dom_move_happiness(int64_t current, int64_t target);

void reg_init(Registry *registry);
void reg_reset(Registry *registry, int64_t budget);
bool reg_active(const Registry *registry);
void reg_snapshot(const Registry *registry, CityState *output);
void reg_restore(Registry *registry, const CityState *snapshot);
const Building *reg_get(const Registry *registry, const char *ident);
Building *reg_get_mut(Registry *registry, const char *ident);
StatusCode reg_add(Registry *registry, const Building *building);
bool reg_remove(Registry *registry, const char *ident);
int reg_count(const Registry *registry);
void reg_ordered(const Registry *registry, Building *output, int *count);
Totals reg_totals(const Registry *registry);
KindCounts reg_kind_counts(const Registry *registry);

void jrn_clear(JournalLog *journal);
void jrn_record(JournalLog *journal, const CityState *snapshot,
                const char *label);
int jrn_count(const JournalLog *journal);
bool jrn_can_rollback(const JournalLog *journal, int amount);
bool jrn_pop(JournalLog *journal, CityState *output);

StatusCode ops_initialize(OperationEngine *engine, const ParsedRequest *request,
                          char *output, size_t capacity);
StatusCode ops_build(OperationEngine *engine, const ParsedRequest *request,
                     char *output, size_t capacity);
StatusCode ops_upgrade(OperationEngine *engine, const ParsedRequest *request,
                       char *output, size_t capacity);
StatusCode ops_demolish(OperationEngine *engine, const ParsedRequest *request,
                        char *output, size_t capacity);
StatusCode ops_step(OperationEngine *engine, const ParsedRequest *request,
                    char *output, size_t capacity);
StatusCode ops_rollback(OperationEngine *engine, const ParsedRequest *request,
                        char *output, size_t capacity);

int64_t met_mean_level_x100(const Building *buildings, int count);
int64_t met_median_level_x100(const Building *buildings, int count);
int64_t met_level_spread(const Building *buildings, int count);
int64_t met_utilization_x100(int64_t population, int64_t capacity);
int64_t met_district_score(const DistrictRow *row);
StatusCode met_render_summary(const Registry *registry, LineBuffer *output);
StatusCode met_render_row(const Building *building, char *output,
                          size_t capacity);
StatusCode met_render_rank(int position, const DistrictRow *row,
                           char *output, size_t capacity);

void srch_collect_districts(const Registry *registry, DistrictRow *rows,
                            int *count);
StatusCode srch_run_query(const Registry *registry,
                          const ParsedRequest *request, LineBuffer *output);

#endif
