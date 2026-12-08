#ifndef COLORBLEND_COMMON_H
#define COLORBLEND_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTITIES 512
#define MAX_JOURNAL 4096
#define MAX_TOKENS 64
#define OUT_CAP 16384
#define ID_CAP 17
#define COLOR_CAP 8
#define DIRECTION_CAP 16
#define RAW_COLOR_CAP 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_FULL
} StatusCode;

typedef struct {
    char ident[ID_CAP];
    char color[COLOR_CAP];
    int64_t opacity;
    int64_t position;
    char direction[DIRECTION_CAP];
} Entity;

typedef struct {
    Entity items[MAX_ENTITIES];
    int count;
} Registry;

typedef enum {
    JRN_CREATE = 0,
    JRN_UPDATE,
    JRN_REMOVE
} JournalAction;

typedef struct {
    JournalAction action;
    char ident[ID_CAP];
    Entity before;
    bool has_before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog journal;
} OperationEngine;

typedef struct {
    bool has_color;
    bool has_opacity;
    bool has_position;
    bool has_direction;
    char color[RAW_COLOR_CAP];
    char direction[DIRECTION_CAP];
    int64_t opacity;
    int64_t position;
} Changes;

typedef struct {
    int64_t min_opacity;
    int64_t max_opacity;
    int64_t min_position;
    int64_t max_position;
    bool has_direction;
    bool has_color;
    char direction[DIRECTION_CAP];
    char color[COLOR_CAP];
} FilterQuery;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} MetricBundle;

int lex_split(char *line, char *tokens[], int capacity);
const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_id(const char *text);
const char *lex_color(const char *text, char out[COLOR_CAP]);
const char *lex_direction(const char *text);
const char *lex_pair(char *token, char **key, char **value);
bool lex_ieq(const char *left, const char *right);

const char *dom_build(const char *ident, const char *color, int64_t opacity,
                      int64_t position, const char *direction, Entity *out);
int64_t dom_strength(const Entity *entity);
const char *dom_with_changes(const Entity *entity, const Changes *changes,
                             Entity *out);
bool dom_same(const Entity *left, const Entity *right);
int dom_direction_rank(const char *direction);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *ident);
const Entity *reg_get(const Registry *registry, const char *ident);
const char *reg_add(Registry *registry, const Entity *entity);
const char *reg_replace(Registry *registry, const Entity *entity);
const char *reg_remove(Registry *registry, const char *ident, Entity *removed);
void reg_upsert(Registry *registry, const Entity *entity);
void reg_drop(Registry *registry, const char *ident);

void jrn_init(JournalLog *journal);
const char *jrn_record(JournalLog *journal, JournalAction action,
                       const Entity *entity, const Entity *before);
int jrn_rollback(JournalLog *journal, Registry *registry, int64_t amount);
int jrn_remaining(const JournalLog *journal);

void ops_init(OperationEngine *engine, Registry *registry);
const char *ops_alert(const Entity *entity);
const char *ops_parse_changes(char *tokens[], int count, Changes *changes);
const char *ops_create(OperationEngine *engine, char *tokens[], int count,
                       char *out, size_t cap);
const char *ops_update(OperationEngine *engine, char *tokens[], int count,
                       char *out, size_t cap);
const char *ops_remove(OperationEngine *engine, char *tokens[], int count,
                       char *out, size_t cap);
const char *ops_rollback(OperationEngine *engine, char *tokens[], int count,
                         char *out, size_t cap);

const char *srch_parse_filters(char *tokens[], int count, FilterQuery *query);
bool srch_matches(const Entity *entity, const FilterQuery *query);
const char *srch_filter(const Registry *registry, char *tokens[], int count,
                        Entity *out, int capacity, int *out_count);
const char *srch_leaderboard(const Registry *registry, int64_t amount,
                             Entity *out, int capacity, int *out_count);
void srch_ids(const Entity *entities, int count, char *out, size_t cap);

void met_evaluate(const int64_t *values, int count, MetricBundle *bundle);
void met_render_aggregate(const MetricBundle *bundle, char *out, size_t cap);
void met_render_entity(const Entity *entity, const char *alert,
                       char *out, size_t cap);

#endif
