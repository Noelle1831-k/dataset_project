#ifndef LOGGER_COMMON_H
#define LOGGER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LOG_MAX_RECORDS 512
#define LOG_ARG_LIMIT 8
#define LOG_KEY_LEN 16
#define LOG_VALUE_LEN 64
#define LOG_CMD_LEN 16
#define LOG_ID_LEN 25
#define LOG_NAME_LEN 21
#define LOG_SEV_LEN 10
#define LOG_STATUS_LEN 10
#define LOG_MSG_LEN 41

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_STATE,
    ST_RANGE,
    ST_UNKNOWN,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char id[LOG_ID_LEN];
    char project[LOG_NAME_LEN];
    char module[LOG_NAME_LEN];
    char severity[LOG_SEV_LEN];
    char status[LOG_STATUS_LEN];
    char msg[LOG_MSG_LEN];
    int64_t occurrences;
    int64_t created;
    int64_t updated;
} ErrorRecord;

typedef struct {
    char command[LOG_CMD_LEN];
    int argc;
    char keys[LOG_ARG_LIMIT][LOG_KEY_LEN];
    char values[LOG_ARG_LIMIT][LOG_VALUE_LEN];
} Parsed;

typedef struct {
    ErrorRecord items[LOG_MAX_RECORDS];
    int count;
    int64_t tick;
} Registry;

typedef struct {
    int64_t tick;
    int count;
    ErrorRecord *records;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    StatusCode status;
    char line[512];
} OpsResult;

typedef struct {
    bool has_project;
    bool has_module;
    bool has_severity;
    bool has_status;
    char project[LOG_NAME_LEN];
    char module[LOG_NAME_LEN];
    char severity[LOG_SEV_LEN];
    char status[LOG_STATUS_LEN];
} Filters;

typedef struct {
    int64_t total;
    int64_t open_count;
    int64_t resolved;
    int64_t projects;
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t maximum;
    int64_t outliers;
    int64_t tick;
} Metrics;

const char *st_code(StatusCode status);
StatusCode lex_validate(const Parsed *parsed, const char *const *allowed, int allowed_count,
                        const char *const *required, int required_count);
const char *lex_value(const Parsed *parsed, const char *key);
StatusCode lex_decode_name(const char *value, size_t limit, char *out, size_t cap);
StatusCode lex_decode_message(const char *value, char *out, size_t cap);
StatusCode lex_decode_int(const char *value, int64_t minimum, int64_t maximum, int64_t *out);
StatusCode lex_tokenize(const char *line, Parsed *out);

bool dom_valid_severity(const char *value);
bool dom_valid_status(const char *value);
int64_t dom_severity_points(const char *value);
int64_t dom_risk_score(const ErrorRecord *record, int64_t tick);
const char *dom_risk_band(int64_t score);
void dom_make_record(ErrorRecord *record, const char *id, const char *project,
                     const char *module, const char *severity, int64_t occurrences,
                     const char *msg, int64_t tick);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *id);
int reg_count(const Registry *registry);
int64_t reg_tick(const Registry *registry);
int64_t reg_bump_tick(Registry *registry);
int reg_project_total(const Registry *registry);
ErrorRecord *reg_get(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const ErrorRecord *record);
Snapshot reg_snapshot(const Registry *registry, StatusCode *status);
void reg_snapshot_free(Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, Snapshot snapshot);
int jrn_size(const Journal *journal);
bool jrn_empty(const Journal *journal);
StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out);
void jrn_dispose(Journal *journal);

StatusCode ops_register(Registry *registry, Journal *journal, const Parsed *parsed,
                        OpsResult *result);
StatusCode ops_update(Registry *registry, Journal *journal, const Parsed *parsed,
                      OpsResult *result);
StatusCode ops_resolve(Registry *registry, Journal *journal, const Parsed *parsed,
                       OpsResult *result);
StatusCode ops_rollback(Registry *registry, Journal *journal, const Parsed *parsed,
                        OpsResult *result);

StatusCode srch_parse_filters(const Parsed *parsed, bool allow_empty, Filters *filters);
bool srch_matches(const ErrorRecord *record, const Filters *filters);
StatusCode srch_filter(const Registry *registry, const Parsed *parsed);
StatusCode srch_leaderboard(const Registry *registry, const Parsed *parsed);

int64_t met_median(int64_t *values, int count);
int64_t met_percentile(int64_t *values, int count, int64_t percent);
StatusCode met_report(const Registry *registry);
StatusCode met_inspect(Registry *registry, const Parsed *parsed);

#endif
