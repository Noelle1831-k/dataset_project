#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define YEAR_MIN 1980
#define YEAR_MAX 2100
#define MILEAGE_MAX 10000000LL
#define INTERVAL_MIN 1000LL
#define INTERVAL_MAX 100000LL
#define COST_MAX 1000000LL
#define MAX_VEHICLES 64
#define MAX_RECORDS 64
#define JOURNAL_LIMIT 1024

#define ID_LEN 17
#define MAKE_LEN 21
#define KIND_LEN 12
#define KEY_LEN 20
#define VAL_LEN 48
#define CMD_LEN 16
#define MAX_ARGS 10
#define TOKEN_LEN 72
#define LINE_LEN 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_VALUE,
    ST_RANGE,
    ST_EXISTS,
    ST_CAPACITY
} StatusCode;

typedef struct {
    int seq;
    char kind[KIND_LEN];
    int64_t km;
    int64_t cost;
} ServiceRecord;

typedef struct {
    char id[ID_LEN];
    char make[MAKE_LEN];
    int year;
    int64_t mileage;
    int64_t interval;
    int64_t due;
    int services;
    int64_t cost;
    char last_type[KIND_LEN];
    ServiceRecord records[MAX_RECORDS];
} Vehicle;

typedef struct {
    Vehicle items[MAX_VEHICLES];
    int count;
    char order[MAX_VEHICLES][ID_LEN];
} Registry;

typedef struct {
    int kind;
    char id[ID_LEN];
    Vehicle snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    char key[KEY_LEN];
    char value[VAL_LEN];
} Pair;

typedef struct {
    char command[CMD_LEN];
    int argc;
    Pair args[MAX_ARGS];
} Parsed;

typedef struct {
    char id[ID_LEN];
    int services;
    int64_t cost;
} RankRow;

typedef struct {
    int vehicles;
    int services;
    int64_t cost;
    int64_t avg;
    int64_t median;
    int64_t p90;
} MetricsSummary;

StatusCode lex_parse_line(char *line, Parsed *parsed);
const char *lex_get(const Parsed *parsed, const char *key);
StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_text(const char *raw, int low, int high, size_t out_size, char *out);
StatusCode lex_check_exact(const Parsed *parsed, const char *const *names, int count);
StatusCode lex_check_allowed(const Parsed *parsed, const char *const *names, int count);
StatusCode lex_optional_int(const Parsed *parsed, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out);

const char *dom_status_code(StatusCode status);
StatusCode dom_build_vehicle(Vehicle *vehicle, const char *id, const char *make,
                             int year, int64_t mileage, int64_t interval);
StatusCode dom_make_record(ServiceRecord *record, const Vehicle *vehicle, int seq,
                           const char *kind, int64_t km, int64_t cost);
StatusCode dom_normalize_type(const char *raw, char *out, size_t out_size);
const char *dom_due_status(int64_t remaining, int64_t interval);

void reg_init(Registry *registry);
Vehicle *reg_find(Registry *registry, const char *id);
const Vehicle *reg_find_const(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Vehicle *vehicle);
bool reg_remove(Registry *registry, const char *id);
bool reg_replace(Registry *registry, const Vehicle *vehicle);
int reg_values(Registry *registry, Vehicle **out, int capacity);
int reg_counter(const Registry *registry, int *services, int64_t *cost);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_can_record(const Journal *journal);
StatusCode jrn_record_register(Journal *journal, const char *id);
StatusCode jrn_record_service(Journal *journal, const Vehicle *snapshot);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps, int *reverted);

StatusCode ops_register(Registry *registry, Journal *journal, const Parsed *parsed,
                        char *out, size_t out_size);
StatusCode ops_service(Registry *registry, Journal *journal, const Parsed *parsed,
                       char *out, size_t out_size);
void ops_due_state(const Vehicle *vehicle, int64_t *remaining, const char **status);

void srch_sort_due(Vehicle **items, int count, Vehicle **out);
void srch_history(const Vehicle *vehicle, const ServiceRecord **out, int *count);
bool srch_in_year_range(const Vehicle *vehicle, int year_min, int year_max);
void srch_report_select(Vehicle **items, int count, int year_min, int year_max,
                        const char *kind, Vehicle **out, int *out_count);
int srch_rank(Vehicle **items, int count, const char *kind, RankRow *rows);
int srch_collect_costs(Vehicle **items, int count, const char *kind, int64_t *costs);

int64_t met_total(const int64_t *costs, int count);
int64_t met_average(const int64_t *costs, int count);
int64_t met_median(const int64_t *costs, int count);
int64_t met_percentile(const int64_t *costs, int count, int percent);
void met_summary(const int64_t *costs, int count, int vehicle_count, MetricsSummary *out);
void met_format_summary(const MetricsSummary *summary, char *out, size_t out_size);
void met_format_rank(int position, const RankRow *row, char *out, size_t out_size);

#endif
