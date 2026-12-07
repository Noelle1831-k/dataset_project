#ifndef P404_COMMON_H
#define P404_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define P404_MAX_USERS 100
#define P404_MAX_RECORDS 256
#define P404_MAX_FIELDS 12
#define P404_HISTORY 64
#define P404_ID_CAP 17
#define P404_NAME_CAP 25
#define P404_KEY_CAP 16
#define P404_VALUE_CAP 96
#define P404_CMD_CAP 24
#define P404_OUT_CAP 32768

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_NO_RECORD,
    ST_FULL,
    ST_RANGE,
    ST_SYNTAX
} StatusCode;

typedef enum {
    MET_STEPS = 0,
    MET_SLEEP,
    MET_NUTRITION,
    MET_STRESS,
    MET_EXERCISE,
    MET_COUNT
} MetricId;

typedef struct {
    MetricId metric;
    int64_t value;
    int seq;
} Record;

typedef struct {
    char id[P404_ID_CAP];
    char name[P404_NAME_CAP];
    int age;
    char sex;
    Record records[P404_MAX_RECORDS];
    int nrecords;
    int next_seq;
} User;

typedef struct {
    User users[P404_MAX_USERS];
    int count;
} Registry;

typedef struct {
    char key[P404_KEY_CAP];
    char value[P404_VALUE_CAP];
} Pair;

typedef struct {
    char command[P404_CMD_CAP];
    Pair pairs[P404_MAX_FIELDS];
    int npairs;
} LexLine;

typedef struct {
    char data[P404_OUT_CAP];
    size_t len;
} OutBuf;

typedef struct {
    Registry *slots;
    Registry *registry;
    int capacity;
    int start;
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Ops;

typedef struct {
    int64_t value;
    const User *user;
} ValueUser;

void ob_init(OutBuf *out);
bool ob_append(OutBuf *out, const char *text);

StatusCode lex_parse_line(const char *line, LexLine *out);
bool lex_decode_int(const char *text, int64_t *out);
bool lex_is_identifier(const char *text, size_t max_len);
StatusCode lex_validate_keys(const LexLine *line, const char **required,
                             int nrequired, const char **optional,
                             int noptional);
const char *lex_field(const LexLine *line, const char *key);

const char *dom_status_text(StatusCode status);
const char *dom_metric_name(MetricId metric);
MetricId dom_metric_parse(const char *name);
int64_t dom_metric_low(MetricId metric);
int64_t dom_metric_high(MetricId metric);
StatusCode dom_check_metric(MetricId metric, int64_t value);
void dom_init_user(User *user, const char *id, const char *name, int age,
                   const char *sex);
StatusCode dom_add_record(User *user, MetricId metric, int64_t value);
Record *dom_latest_record(User *user, MetricId metric);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
int reg_total_records(const Registry *registry);
bool reg_has(const Registry *registry, const char *id);
User *reg_find(Registry *registry, const char *id);
const User *reg_find_const(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const User *user);
StatusCode reg_remove(Registry *registry, const char *id);
int reg_collect_sorted(const Registry *registry, const User **out, int cap);

bool jrn_init(Journal *journal, Registry *registry, int limit);
bool jrn_capture(Journal *journal);
bool jrn_rollback(Journal *journal, int steps);
int jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

void ops_init(Ops *ops, Registry *registry, Journal *journal);
void ops_execute(Ops *ops, const LexLine *line, OutBuf *out);

int64_t met_average(const User *user, MetricId metric);
int met_risk(const User *user);
void met_report(const User *user, OutBuf *out);
void met_format_rank(int rank, const User *user, int64_t average, OutBuf *out);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int basis_points);

void srch_filter(const Registry *registry, MetricId metric, int64_t low,
                 int64_t high, const char *order, OutBuf *out);
void srch_leaderboard(const Registry *registry, MetricId metric, int top,
                      OutBuf *out);

#endif
