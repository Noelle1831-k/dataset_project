#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define LTR_MAX_ID 16
#define LTR_MAX_NAME 24
#define LTR_MAX_TOKEN 64
#define LTR_MAX_TOKENS 24
#define LTR_MAX_OPTIONS 12
#define LTR_MAX_OUTPUT 132
#define LTR_LINE 320
#define DOM_ACTIVE 0
#define DOM_PAUSED 1

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_DUPLICATE,
               ST_NOT_FOUND, ST_EMPTY, ST_PAUSED } StatusCode;

typedef struct {
    char id[LTR_MAX_ID + 1];
    char name[LTR_MAX_NAME + 1];
    int64_t target;
    int status;
    int64_t sessions;
    int64_t minutes;
    int64_t vocab;
    int64_t grammar;
} Learner;

typedef struct {
    Learner *rows;
    size_t size;
    size_t capacity;
} Registry;

typedef struct {
    char action[12];
    char learner_id[LTR_MAX_ID + 1];
    bool present;
    Learner before;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t size;
    size_t capacity;
} Journal;

typedef struct {
    char items[LTR_MAX_TOKENS][LTR_MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    char key[32];
    char value[40];
} Option;

typedef struct {
    Option items[LTR_MAX_OPTIONS];
    int count;
} Options;

typedef struct {
    char lines[LTR_MAX_OUTPUT][LTR_LINE];
    int count;
} Output;

typedef struct {
    bool has_status;
    int status;
    bool has_min;
    int64_t min_minutes;
    bool has_max;
    int64_t max_minutes;
    char sort_key[12];
    bool reverse;
} SearchQuery;

typedef struct {
    int64_t learners;
    int64_t active;
    int64_t paused;
    int64_t minutes;
    int64_t sessions;
    int64_t vocab;
    int64_t grammar;
    int64_t mean_minutes;
    int64_t median_minutes;
    int64_t p90_minutes;
} Stats;

void out_init(Output *out);
void out_add(Output *out, const char *format, ...);
void out_error(Output *out, const char *code);
bool lex_split(const char *line, TokenList *tokens);
bool lex_is_id(const char *value);
bool lex_is_name(const char *value);
bool lex_to_i64(const char *value, int64_t low, int64_t high, int64_t *out);
bool lex_key_value(const char *token, char *key, char *value);
bool lex_options(const TokenList *tokens, int start, Options *options);

void dom_init(Learner *learner, const char *id, const char *name, int64_t target);
const char *dom_status_text(int status);
int64_t dom_progress_bps(const Learner *learner);
int64_t dom_mastery_bps(const Learner *learner);
const char *dom_alert(const Learner *learner);
const char *dom_crossing_alert(const Learner *before, const Learner *after);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Learner *learner);
Learner *reg_get(Registry *registry, const char *id);
const Learner *reg_get_const(const Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
void reg_replace(Registry *registry, const Learner *learner);
Learner **reg_pointers(const Registry *registry, size_t *count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const char *action, const char *learner_id,
                const Learner *before);
int64_t jrn_replay(Journal *journal, Registry *registry, int64_t steps);

StatusCode ops_register(Registry *registry, Journal *journal, const char *id,
                        const char *name, int64_t target, Output *out);
StatusCode ops_log(Registry *registry, Journal *journal, const char *id,
                   int64_t minutes, int64_t vocab, int64_t grammar, Output *out);
StatusCode ops_update(Registry *registry, Journal *journal, const char *id,
                      const char *field, const char *value, Output *out);
StatusCode ops_remove(Registry *registry, Journal *journal, const char *id,
                      Output *out);
StatusCode ops_rollback(Journal *journal, Registry *registry, int64_t steps,
                        Output *out);

bool srch_build_query(const Options *options, SearchQuery *query);
bool srch_matches(const Learner *learner, const SearchQuery *query);
int64_t srch_sort_value(const Learner *learner, const char *key);
size_t srch_filter(Learner **rows, size_t count, const SearchQuery *query);
void srch_sort(Learner **rows, size_t count, const SearchQuery *query);
int64_t srch_metric_value(const Learner *learner, const char *metric);
size_t srch_leaderboard(Learner **rows, size_t count, const char *metric,
                        int64_t limit);

int64_t met_percentile90(const int64_t *values, size_t count);
void met_calculate(Learner **rows, size_t count, Stats *stats);
void met_render_detail(char *buffer, size_t capacity, const char *prefix,
                       const Learner *learner);
void met_render_summary(char *buffer, size_t capacity, const Stats *stats);
void met_render_rank(char *buffer, size_t capacity, int64_t position,
                     const Learner *learner, const char *metric, int64_t value);
#endif
