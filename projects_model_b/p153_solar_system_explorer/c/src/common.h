#ifndef SOLAR_COMMON_H
#define SOLAR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ENTITIES 512
#define MAX_JOURNAL 1024
#define MAX_ARGS 16
#define MAX_LINE 512
#define MAX_CMD 16
#define MAX_KEY 16
#define MAX_VALUE 64
#define MAX_ID 32
#define MAX_NAME 32
#define MAX_KIND 16
#define MAX_PARENT 32
#define MAX_OUTPUT 320

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_CONSTRAINT,
    ST_RANGE,
    ST_DUPLICATE,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    char kind[MAX_KIND];
    char parent[MAX_PARENT];
    int64_t orbit_km;
    int64_t radius_km;
    int64_t period_days;
    int seq;
} Entity;

typedef struct {
    Entity items[MAX_ENTITIES];
    int count;
    int next_seq;
} Registry;

typedef struct {
    char action[8];
    Entity before;
    Entity after;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char keys[MAX_ARGS][MAX_KEY];
    char values[MAX_ARGS][MAX_VALUE];
    int count;
} Args;

typedef struct {
    char command[MAX_CMD];
    Args args;
} ParsedLine;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    int count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t minimum;
    int64_t maximum;
} MetricStats;

const char *st_code(StatusCode status);
void lex_init_line(ParsedLine *line);
StatusCode lex_parse_line(const char *raw, ParsedLine *line);
StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_require(const Args *args, const char *key, const char **out);
const char *lex_opt(const Args *args, const char *key);
StatusCode lex_reject_unknown(const Args *args, const char *const *allowed, int count);

bool dom_id_valid(const char *text);
bool dom_name_valid(const char *text);
bool dom_kind_valid(const char *text);
StatusCode dom_make_entity(const Args *args, int seq, Entity *out);
StatusCode dom_check_invariants(const Entity *entity);
StatusCode dom_apply_field(Entity *entity, const char *field, const char *value);
StatusCode dom_metric_value(const Entity *entity, const char *metric, int64_t *out);

void reg_init(Registry *registry);
Entity *reg_find(Registry *registry, const char *id);
const Entity *reg_find_const(const Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Entity *source);
bool reg_replace(Registry *registry, const Entity *entity);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_snapshot(const Registry *registry, Entity *out, int capacity);
int reg_child_count(const Registry *registry, const char *id);
bool reg_is_descendant(const Registry *registry, const char *candidate, const char *ancestor);

void jrn_init(Journal *journal);
void jrn_record_add(Journal *journal, const Entity *entity);
void jrn_record_update(Journal *journal, const Entity *before, const Entity *after);
void jrn_record_remove(Journal *journal, const Entity *entity);
int jrn_size(const Journal *journal);
int jrn_rollback(Registry *registry, Journal *journal, int steps);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_register(OperationEngine *engine, const Args *args, char *out, size_t cap);
StatusCode ops_update(OperationEngine *engine, const Args *args, char *out, size_t cap);
StatusCode ops_remove(OperationEngine *engine, const Args *args, char *out, size_t cap);
StatusCode ops_inspect(OperationEngine *engine, const Args *args, char *out, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *out, size_t cap);

void met_entity_line(const Entity *entity, int children, const char *prefix,
                     char *out, size_t cap);
void met_compute_stats(const int64_t *values, int count, MetricStats *stats);
void met_stats_line(const char *metric, const MetricStats *stats, char *out, size_t cap);

StatusCode srch_filter(Registry *registry, const Args *args);
StatusCode srch_leaderboard(Registry *registry, const Args *args);

#endif
