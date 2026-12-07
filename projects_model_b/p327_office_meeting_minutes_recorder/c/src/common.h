#ifndef MINUTES_COMMON_H
#define MINUTES_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_RECORDS 2048
#define MAX_SNAPSHOTS 8192
#define MAX_ARGS 16
#define MAX_KEY_LEN 32
#define MAX_VALUE_LEN 128
#define MAX_COMMAND_LEN 24
#define MAX_LINE_OUT 1024

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUPLICATE,
    ST_NOTFOUND,
    ST_LOCKED,
    ST_TRANSITION,
    ST_EMPTY
} StatusCode;

typedef enum {
    MST_DRAFT = 0,
    MST_HELD,
    MST_CLOSED
} MeetingStatus;

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Arg;

typedef struct {
    Arg items[MAX_ARGS];
    int count;
} Args;

typedef struct {
    char id[17];
    char title[33];
    char dept[25];
    char owner[25];
    int64_t date;
    int64_t duration;
    int64_t attendees;
    int64_t actions;
    int64_t decisions;
    MeetingStatus status;
    int64_t version;
} Record;

typedef struct {
    Record rows[MAX_RECORDS];
    int count;
    int64_t registrations;
    int64_t removals;
} Registry;

typedef struct {
    char id[17];
    bool exists;
    bool active;
    Record record;
} Snapshot;

typedef struct {
    Snapshot slots[MAX_SNAPSHOTS];
    int used;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    bool has_id;
    bool has_dept;
    bool has_owner;
    bool has_status;
    bool has_date_from;
    bool has_date_to;
    bool has_min_duration;
    bool has_max_duration;
    bool has_min_actions;
    char id[33];
    char dept[33];
    char owner[33];
    MeetingStatus status;
    int64_t date_from;
    int64_t date_to;
    int64_t min_duration;
    int64_t max_duration;
    int64_t min_actions;
} Criteria;

typedef struct {
    Record record;
    int64_t value;
} Ranked;

typedef struct {
    char metric[16];
    Ranked rows[MAX_RECORDS];
    int count;
} RankBoard;

typedef struct {
    int64_t count;
    int64_t total_duration;
    int64_t avg_duration;
    int64_t median_duration;
    int64_t p90_duration;
    int64_t actions;
    int64_t decisions;
    int64_t avg_score;
} Summary;

const char *st_text(StatusCode status);

StatusCode lex_decode(const char *line, char command[MAX_COMMAND_LEN], Args *args);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_date(const char *text, int64_t *out);
StatusCode lex_valid_name(const char *text, size_t maximum, const char **out);
const char *args_get(const Args *args, const char *key);
bool args_has(const Args *args, const char *key);

const char *dom_status_text(MeetingStatus status);
StatusCode dom_status_parse(const char *text, MeetingStatus *out);
int64_t dom_score(const Record *record);
int64_t dom_density(const Record *record);
void dom_format_row(const Record *record, char *out, size_t capacity);
void dom_format_detail(const Record *record, char *out, size_t capacity);
StatusCode dom_assign_field(Record *record, const char *key, const char *value);
StatusCode dom_build_record(const Args *args, Record *out);
StatusCode dom_apply_update(const Record *base, const Args *args, Record *out);

void reg_init(Registry *registry);
Record *reg_find(Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
StatusCode reg_put(Registry *registry, const Record *record);
bool reg_erase(Registry *registry, const char *id);
int reg_count(const Registry *registry);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const char *id, const Record *snapshot);
int jrn_depth(const Journal *journal, const char *id);
int jrn_consume(Journal *journal, const char *id, int steps, Snapshot out[10]);
int jrn_snapshot_total(const Journal *journal);

StatusCode ops_register(OperationEngine *engine, const Args *args, char *out, size_t capacity);
StatusCode ops_update(OperationEngine *engine, const Args *args, char *out, size_t capacity);
StatusCode ops_remove(OperationEngine *engine, const Args *args, char *out, size_t capacity);
StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *out, size_t capacity);
StatusCode ops_inspect(OperationEngine *engine, const Args *args, char *out, size_t capacity);

StatusCode srch_filters(const Args *args, Criteria *out);
bool srch_matches(const Record *record, const Criteria *criteria);
StatusCode srch_filter(const Registry *registry, const Args *args,
                       Record out[MAX_RECORDS], int *count);
int64_t srch_metric(const Record *record, const char *metric);
StatusCode srch_leaderboard(const Registry *registry, const Args *args, RankBoard *board);

int64_t met_mean_floor(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percentile);
Summary met_summarize(const Record *records, int count);
const Record *met_best(const Record *records, int count);
void met_render_report(const Record *records, int count,
                       char lines[][MAX_LINE_OUT], int *line_count);

#endif
