#ifndef TIMESYNC_COMMON_H
#define TIMESYNC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TASK_CAP 128
#define TOKEN_CAP 32
#define TOKEN_LEN 64
#define ID_LEN 16
#define ID_CAP 20
#define TITLE_LEN 24
#define TITLE_CAP 28
#define DAY_MINUTES 1440
#define MIN_PRIORITY 1
#define MAX_PRIORITY 5
#define MIN_DURATION 1
#define MAX_DURATION 240

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_RANGE,
    ST_EMPTY,
    ST_COMMAND,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char id[ID_CAP];
    char title[TITLE_CAP];
    int priority;
    int duration;
    int start;
    int status;
    int progress;
} Task;

typedef struct {
    Task tasks[TASK_CAP];
    size_t count;
} Registry;

typedef struct {
    Registry *items;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    char items[TOKEN_CAP][TOKEN_LEN];
    size_t count;
} TokenList;

typedef struct {
    bool has_status;
    int status;
    bool has_priority;
    int priority;
    bool has_min_priority;
    int min_priority;
    bool has_max_priority;
    int max_priority;
    bool has_min_score;
    int min_score;
    bool has_max_score;
    int max_score;
    bool has_start_from;
    int start_from;
    bool has_start_to;
    int start_to;
    bool has_title;
    char title[TITLE_CAP];
} SearchSpec;

typedef struct {
    size_t count;
    size_t open;
    size_t done;
    int total_duration;
    int mean_score;
    int median_score;
    int p90_score;
    int completion_bp;
} MetricSummary;

void lex_tokenize(char *line, TokenList *out);
bool lex_parse_int64(const char *text, int64_t *out);
bool lex_valid_id(const char *text);
bool lex_canonical_id(const char *text, char *out, size_t cap);
bool lex_valid_title(const char *text);
bool lex_split_pair(const char *text, char *key, size_t key_cap,
                    char *value, size_t value_cap);
void lex_upper_copy(const char *text, char *out, size_t cap);
void lex_lower_copy(const char *text, char *out, size_t cap);
bool lex_ieq(const char *left, const char *right);

bool dom_valid_slot(int duration, int start);
bool dom_make_task(const char *id, const char *title, int priority,
                   int duration, int start, Task *out);
int dom_end(const Task *task);
int dom_score(const Task *task);
const char *dom_status_name(int status);
bool dom_parse_status(const char *text, int *status);

void reg_init(Registry *reg);
Task *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Task *task);
bool reg_remove(Registry *reg, const char *id);
void reg_snapshot(const Registry *reg, Registry *out);
void reg_restore(Registry *reg, const Registry *snapshot);
size_t reg_size(const Registry *reg);
size_t reg_done_count(const Registry *reg);
int reg_total_duration(const Registry *reg);
int64_t reg_total_score(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_capture(Journal *journal, const Registry *reg);
size_t jrn_size(const Journal *journal);
bool jrn_rollback(Journal *journal, Registry *reg, int64_t count);

StatusCode ops_register(Registry *reg, Journal *journal, const TokenList *tokens,
                        char *line, size_t cap);
StatusCode ops_update(Registry *reg, Journal *journal, const TokenList *tokens,
                      char *line, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *journal, const TokenList *tokens,
                      char *line, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, const TokenList *tokens,
                        char *line, size_t cap);

bool srch_parse_filters(const TokenList *tokens, SearchSpec *spec);
bool srch_matches(const Task *task, const SearchSpec *spec);
size_t srch_filtered(const Registry *reg, const SearchSpec *spec,
                     Task *out, size_t cap);
size_t srch_leaderboard(const Registry *reg, int limit, Task *out, size_t cap);

void met_compute(const Registry *reg, MetricSummary *out);
void met_format_report(const MetricSummary *summary, char *out, size_t cap);
void met_format_row(const Task *task, char *out, size_t cap);
void met_format_rank(int rank, const Task *task, char *out, size_t cap);

#endif
