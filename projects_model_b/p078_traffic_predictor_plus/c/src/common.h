#ifndef TRAFFIC_COMMON_H
#define TRAFFIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 32
#define MAX_TOKEN_LEN 128
#define MAX_TOKENS 16
#define MAX_PAIRS 16
#define MAX_KEY_LEN 16
#define MAX_SEGMENTS 512
#define MAX_JOURNAL 1024
#define MAX_NODES 1024
#define MAX_RESPONSE_LINES 128
#define MAX_LINE 8192

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BOUNDS,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_STATE,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_TOKEN_LEN];
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    int count;
} Pairs;

typedef struct {
    char command[MAX_KEY_LEN];
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char lines[MAX_RESPONSE_LINES][MAX_LINE];
    int count;
} Response;

typedef struct {
    char sid[MAX_ID_LEN + 1];
    char origin[MAX_ID_LEN + 1];
    char dest[MAX_ID_LEN + 1];
    int64_t length_m;
    int64_t speed_kph;
    int64_t capacity_vph;
    int64_t volume_vph;
    int64_t incidents;
    int64_t status;
    int64_t seq;
} Segment;

typedef struct {
    Segment items[MAX_SEGMENTS];
    int count;
    int64_t next_seq;
} Registry;

typedef struct {
    char kind[16];
    char sid[MAX_ID_LEN + 1];
    bool has_before;
    bool has_after;
    Segment before;
    Segment after;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry *reg;
    JournalLog *jrn;
} OpsContext;

struct MetricsSnapshot;

const char *lex_error_name(StatusCode status);
StatusCode lex_tokenize(const char *line, TokenList *out);
StatusCode lex_pairs(const TokenList *tokens, Pairs *out);
StatusCode lex_int(const Pairs *pairs, const char *key, int64_t minimum,
                   int64_t maximum, bool required, int64_t fallback, int64_t *out);
StatusCode lex_id(const Pairs *pairs, const char *key, bool required,
                  const char *fallback, char out[MAX_ID_LEN + 1]);
StatusCode lex_status(const Pairs *pairs, int64_t fallback, int64_t *out);
StatusCode lex_reject_extra(const Pairs *pairs, const char *const *allowed, int count);

void resp_add(Response *response, const char *line);

const char *dom_status_name(int64_t status);
int64_t dom_base_time_sec(const Segment *segment);
int64_t dom_demand_volume(const Segment *segment, int64_t horizon);
int64_t dom_congestion_bps(const Segment *segment, int64_t horizon);
int64_t dom_delay_sec(const Segment *segment, int64_t horizon);
const char *dom_level_name(int64_t value);
bool dom_invariant(const Segment *segment);
void dom_build_segment(Segment *segment, const char *sid, const char *origin,
                       const char *dest, int64_t length_m, int64_t speed_kph,
                       int64_t capacity_vph, int64_t volume_vph,
                       int64_t incidents, int64_t status, int64_t seq);

void reg_init(Registry *registry);
int64_t reg_allocate_seq(Registry *registry);
StatusCode reg_add(Registry *registry, const Segment *segment);
StatusCode reg_get(const Registry *registry, const char *sid, Segment **out);
StatusCode reg_drop(Registry *registry, const char *sid);
StatusCode reg_restore(Registry *registry, const Segment *segment);
bool reg_contains(const Registry *registry, const char *sid);
int reg_values(const Registry *registry, Segment *out, int capacity);
int reg_count(const Registry *registry);
int64_t reg_total_volume(const Registry *registry);
int64_t reg_total_capacity(const Registry *registry);
int64_t reg_open_count(const Registry *registry);

void jrn_init(JournalLog *journal);
bool jrn_full(const JournalLog *journal);
void jrn_record(JournalLog *journal, const char *kind, const char *sid,
                const Segment *before, const Segment *after);
int jrn_size(const JournalLog *journal);
bool jrn_empty(const JournalLog *journal);
int64_t jrn_rollback(JournalLog *journal, Registry *registry, int64_t count);

StatusCode ops_register(OpsContext *engine, const Pairs *pairs, Response *response);
StatusCode ops_update(OpsContext *engine, const Pairs *pairs, Response *response);
StatusCode ops_remove(OpsContext *engine, const Pairs *pairs, Response *response);
StatusCode ops_rollback(OpsContext *engine, const Pairs *pairs, Response *response);

StatusCode srch_forecast(const Registry *registry, const Pairs *pairs, Response *response);
StatusCode srch_route(const Registry *registry, const Pairs *pairs, Response *response);
StatusCode srch_report(const Registry *registry, const Pairs *pairs, Response *response);

typedef struct {
    int64_t segments;
    int64_t mean_congestion;
    int64_t median_congestion;
    int64_t p90_congestion;
    int64_t mean_delay;
    int64_t total_volume;
} MetricsSnapshot;

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t percent);
void met_snapshot(const Segment *segments, int count, MetricsSnapshot *out);
void met_format_report(Response *response, const Segment *all_segments,
                       int all_count, int matched, const Segment *shown, int shown_count);

#endif
