#ifndef TRANSPORT_COMMON_H
#define TRANSPORT_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REG_MAX 4096
#define JOURNAL_MAX 4096
#define FIELD_MAX 20
#define ID_MAX 25
#define KEY_MAX 32
#define VALUE_MAX 80
#define LINE_MAX_LEN 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_CONFLICT,
    ST_TYPE,
    ST_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[KEY_MAX];
    char value[VALUE_MAX];
} Field;

typedef struct {
    Field items[FIELD_MAX];
    int count;
} Fields;

typedef struct {
    char tid[ID_MAX];
    char mode[8];
    int64_t distance_m;
    int64_t base_min;
    int64_t traffic_bps;
    int64_t wait_min;
    int status;
    int64_t actual_min;
    int64_t estimate_min;
} Trip;

typedef struct {
    Trip items[REG_MAX];
    int count;
} Registry;

typedef struct {
    char tid[ID_MAX];
    bool existed;
    Trip trip;
} UndoRecord;

typedef struct {
    UndoRecord items[JOURNAL_MAX];
    size_t head;
    size_t count;
} Journal;

extern const char *const dom_modes[5];
extern const int dom_mode_count;
extern const char *const dom_statuses[3];
extern const int dom_status_count;

StatusCode lex_parse_line(char *line, char *command, size_t command_cap,
                          Fields *fields, char *error, size_t error_cap);
const Field *lex_field(const Fields *fields, const char *key);
StatusCode lex_check_allowed(const Fields *fields, const char *const allowed[],
                             int allowed_count, char *error, size_t error_cap);
StatusCode lex_require_fields(const Fields *fields, const char *const required[],
                              int required_count, char *error, size_t error_cap);
StatusCode lex_parse_int_field(const Fields *fields, const char *key,
                               int64_t low, int64_t high, int64_t *out,
                               char *error, size_t error_cap);
StatusCode lex_parse_id_field(const Fields *fields, const char *key,
                              char *out, size_t out_cap,
                              char *error, size_t error_cap);
StatusCode lex_parse_enum_field(const Fields *fields, const char *key,
                                const char *const allowed[], int allowed_count,
                                char *out, size_t out_cap,
                                char *error, size_t error_cap);

int64_t dom_compute_estimate(const char *mode, int64_t distance_m,
                             int64_t base_min, int64_t traffic_bps,
                             int64_t wait_min);
Trip dom_create_trip(const char *tid, const char *mode, int64_t distance_m,
                     int64_t base_min, int64_t traffic_bps, int64_t wait_min);
void dom_refresh_estimate(Trip *trip);
const char *dom_status_name(int status);
bool dom_is_late(const Trip *trip);
int64_t dom_late_minutes(const Trip *trip);

void reg_init(Registry *registry);
bool reg_put(Registry *registry, const Trip *trip);
Trip *reg_find(Registry *registry, const char *tid);
const Trip *reg_find_const(const Registry *registry, const char *tid);
bool reg_remove(Registry *registry, const char *tid);
int reg_count_status(const Registry *registry, int status);
void reg_status_counts(const Registry *registry, int counts[3]);

void jrn_init(Journal *journal);
void jrn_record_absent(Journal *journal, const char *tid);
void jrn_record_before(Journal *journal, const Trip *trip);
size_t jrn_depth(const Journal *journal);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

int srch_select(const Registry *registry, const char *mode, const char *status,
                int64_t low, int64_t high, const char *sort_key,
                const char *order, int64_t limit, const Trip *output[],
                int output_cap);

void met_format_trip(const Trip *trip, char *buffer, size_t cap);
void met_report_line(const Registry *registry, char *buffer, size_t cap);

bool ops_register(Registry *registry, Journal *journal, const Fields *fields,
                  char *error, size_t error_cap);
bool ops_update(Registry *registry, Journal *journal, const Fields *fields,
                char *error, size_t error_cap);
bool ops_start(Registry *registry, Journal *journal, const Fields *fields,
               char *error, size_t error_cap);
bool ops_complete(Registry *registry, Journal *journal, const Fields *fields,
                  char *error, size_t error_cap);
bool ops_remove(Registry *registry, Journal *journal, const Fields *fields,
                char *error, size_t error_cap);
bool ops_filter(Registry *registry, const Fields *fields,
                char *error, size_t error_cap);
bool ops_report(Registry *registry, const Fields *fields,
                char *error, size_t error_cap);
bool ops_rollback(Registry *registry, Journal *journal, const Fields *fields,
                  char *error, size_t error_cap);

#endif
