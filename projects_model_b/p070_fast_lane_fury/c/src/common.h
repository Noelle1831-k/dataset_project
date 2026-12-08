#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define FURY_LINE_CAP 1024
#define FURY_PARAM_CAP 8
#define FURY_KEY_CAP 24
#define FURY_VALUE_CAP 64
#define FURY_ID_CAP 25
#define FURY_CAR_CAP 16
#define FURY_NAME_CAP 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUPLICATE,
    ST_NO_HISTORY,
    ST_UNKNOWN
} StatusCode;

typedef enum {
    CLASS_ROOKIE = 0,
    CLASS_PRO,
    CLASS_ACE
} DriverClass;

typedef struct {
    char id[FURY_ID_CAP];
    char car[FURY_CAR_CAP];
    int64_t speed;
    int64_t grip;
    int64_t runs;
    int64_t points;
    int64_t best;
} Racer;

typedef struct {
    Racer *items;
    int count;
    int64_t rev;
} Snapshot;

typedef struct {
    Racer *items;
    int count;
    int capacity;
    int64_t rev;
} Registry;

typedef struct {
    char event[FURY_NAME_CAP];
    char id[FURY_ID_CAP];
    Snapshot snap;
} HistoryEntry;

typedef struct {
    HistoryEntry *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    char name[FURY_NAME_CAP];
    char keys[FURY_PARAM_CAP][FURY_KEY_CAP];
    char values[FURY_PARAM_CAP][FURY_VALUE_CAP];
    int count;
    StatusCode status;
} Command;

typedef struct {
    const Racer **rows;
    int count;
} Selection;

typedef struct {
    int64_t count;
    int64_t mean_x10;
    int64_t median;
    int64_t p90;
    int64_t outliers;
    char top[FURY_ID_CAP];
} MetricsSummary;

typedef struct {
    Registry registry;
    Journal journal;
} Operations;

StatusCode lex_parse(const char *line, Command *command);
const char *lex_get(const Command *command, const char *key);
bool lex_has_keys(const Command *command, const char *const *required, int required_count,
                  const char *const *optional, int optional_count);
bool lex_parse_int(const char *text, int64_t *value);
const char *lex_error_text(StatusCode status);

bool dom_normalize_id(const char *raw, char out[FURY_ID_CAP]);
bool dom_normalize_car(const char *raw, char out[FURY_CAR_CAP]);
int64_t dom_score(int64_t speed, int64_t grip, int64_t boost, int64_t laps);
int64_t dom_lap(int64_t speed, int64_t grip, int64_t boost);
DriverClass dom_classify(int64_t points);
const char *dom_class_name(DriverClass driver_class);
Racer dom_make_racer(const char *id, const char *car, int64_t speed, int64_t grip);

int reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Racer *racer);
Racer *reg_find(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int64_t reg_total_runs(const Registry *registry);
int64_t reg_total_points(const Registry *registry);
int64_t reg_bump_revision(Registry *registry);
bool reg_snapshot(const Registry *registry, Snapshot *snapshot);
bool reg_restore(Registry *registry, const Snapshot *snapshot);
void snap_free(Snapshot *snapshot);

int jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *event, const char *id, const Registry *registry);
bool jrn_rollback(Journal *journal, int steps, Snapshot *restored);
int jrn_depth(const Journal *journal);

int srch_select(const Registry *registry, int64_t min_speed, const char *car, int64_t top,
                const char *sort_key, Selection *selection);
void srch_free(Selection *selection);

void met_calculate(const Racer *items, int count, MetricsSummary *summary);
void met_print_row(const Racer *racer);
void met_print_report(const MetricsSummary *summary, int64_t total_runs, int64_t total_points);

int ops_init(Operations *ops);
void ops_free(Operations *ops);
bool ops_execute(Operations *ops, const char *line, bool *stop);
