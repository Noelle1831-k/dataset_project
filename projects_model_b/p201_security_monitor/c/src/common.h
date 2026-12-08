#ifndef SECURITY_MONITOR_COMMON_H
#define SECURITY_MONITOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 20
#define LEX_TOKEN_MAX 128
#define LEX_MAX_PAIRS 12
#define ID_TEXT_MAX 17
#define IP_TEXT_MAX 20
#define PROTO_TEXT_MAX 8
#define LINE_TEXT_MAX 4096

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { SEV_CRITICAL = 0, SEV_HIGH, SEV_MEDIUM, SEV_LOW } Severity;

typedef struct {
    char key[32];
    char value[LEX_TOKEN_MAX];
} LexPair;

typedef struct {
    LexPair items[LEX_MAX_PAIRS];
    int count;
} LexPairs;

typedef struct {
    char id[ID_TEXT_MAX];
    char src[IP_TEXT_MAX];
    char dst[IP_TEXT_MAX];
    char proto[PROTO_TEXT_MAX];
    int64_t bytes;
    int64_t port;
    int64_t score;
    Severity severity;
    int alert;
} Flow;

typedef struct {
    Flow *flows;
    int count;
    char action[24];
    char id[ID_TEXT_MAX];
} Snapshot;

typedef struct {
    Flow *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    int has_proto;
    char proto[PROTO_TEXT_MAX];
    int64_t min_score;
    int64_t max_score;
    char sort_key[8];
    char order[8];
    int has_limit;
    int64_t limit;
} FilterQuery;

typedef struct {
    int flows;
    int alerts;
    int64_t bytes_total;
    int64_t bytes_mean;
    int64_t bytes_median;
    int64_t bytes_p95;
    int64_t severity[4];
    int64_t protos[3];
} Stats;

const char *lex_split(const char *line, char tokens[][LEX_TOKEN_MAX], int *count);
const char *lex_pairs(char tokens[][LEX_TOKEN_MAX], int count, LexPairs *pairs);
const char *lex_require(const LexPairs *pairs, const char *const *required, int nreq,
                        const char *const *optional, int nopt);
const char *lex_get(const LexPairs *pairs, const char *key);
const char *lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_validate_id(const char *text, char out[ID_TEXT_MAX]);
const char *lex_validate_ip(const char *text, char out[IP_TEXT_MAX]);
const char *lex_validate_proto(const char *text, char out[PROTO_TEXT_MAX]);

int64_t dom_score(const char *proto, int64_t bytes, int64_t port);
Severity dom_severity(int64_t score);
const char *dom_severity_name(Severity level);
int dom_alert(int64_t score);
Flow dom_build(const char *id, const char *src, const char *dst, const char *proto,
               int64_t bytes, int64_t port);
void dom_rescore(Flow *flow, int64_t bytes);
void dom_render_ack(const char *action, const Flow *flow, char *out, size_t cap);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
Flow *reg_find(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Flow *flow);
StatusCode reg_replace(Registry *reg, const Flow *flow);
bool reg_remove(Registry *reg, const char *id);
int reg_count(const Registry *reg);
int reg_alerts(const Registry *reg);
int64_t reg_bytes_seen(const Registry *reg);
Snapshot reg_snapshot(const Registry *reg);
void snap_free(Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const char *action, const char *id, const Snapshot *snap);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Snapshot *out);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
const char *ops_register(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap);
const char *ops_update(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap);
const char *ops_remove(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap);
const char *ops_rollback(OperationEngine *engine, const LexPairs *pairs, char *ack, size_t cap);

const char *srch_parse_filter(const LexPairs *pairs, FilterQuery *query);
int srch_matches(const Flow *flow, const FilterQuery *query);
int srch_compare(const Flow *left, const Flow *right, const char *sort_key, const char *order);
void srch_sort(Flow *flows, int count, const char *sort_key, const char *order);
Flow *srch_filter(const Flow *flows, int count, const FilterQuery *query, int *out_count);
Flow *srch_leaderboard(const Flow *flows, int count, int64_t limit, int *out_count);

int64_t met_median(const int64_t *sorted, int count);
int64_t met_percentile(const int64_t *sorted, int count, int rank_percent);
void met_stats(const Flow *flows, int count, Stats *stats);
void met_render_flow(const Flow *flow, char *out, size_t cap);
void met_render_rank(int position, const Flow *flow, char *out, size_t cap);
void met_render_report(const Stats *stats, char *out, size_t cap);

#endif
