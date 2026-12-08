#ifndef SCALE_COMMON_H
#define SCALE_COMMON_H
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

#define MAX_ENTITIES 800
#define MAX_SCALE_SLOTS 8
#define MAX_ID 24
#define MAX_SCALE_NAME 15
#define MAX_PARAMS 8
#define MAX_KEY 31
#define MAX_VALUE 95
#define MAX_COMMAND 31
#define MAX_LINE 2048

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_RANGE, ST_DUPLICATE,
    ST_NOT_FOUND, ST_HISTORY, ST_EMPTY, ST_FULL, ST_INTERNAL
} StatusCode;

typedef struct {
    char key[MAX_KEY + 1];
    char value[MAX_VALUE + 1];
} Param;

typedef struct {
    char command[MAX_COMMAND + 1];
    Param params[MAX_PARAMS];
    int param_count;
} ParsedLine;

typedef struct {
    char id[MAX_ID + 1];
    int root;
    char scale[MAX_SCALE_NAME + 1];
    int tempo;
    int64_t shift;
} ScaleEntity;

typedef struct {
    ScaleEntity items[MAX_ENTITIES];
    int count;
    char scale_names[MAX_SCALE_SLOTS][MAX_SCALE_NAME + 1];
    int scale_ids[MAX_SCALE_SLOTS][MAX_ENTITIES];
    int scale_counts[MAX_SCALE_SLOTS];
    int scale_slots;
} Registry;

typedef struct {
    ScaleEntity *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *checkpoints;
    int count;
    int capacity;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    const char *action;
    ScaleEntity entity;
    int by;
    int remaining;
    int steps;
    int entity_count;
} OpsResult;

typedef struct {
    ScaleEntity items[MAX_ENTITIES];
    int count;
    int top_count;
    int limit;
} RankResult;

typedef struct {
    int count;
    int mean;
    int median;
    int p90;
    int outliers;
} MetricsStats;

bool lex_blank(const char *line);
StatusCode lex_parse(char *line, ParsedLine *parsed);
const char *lex_get(const ParsedLine *parsed, const char *key);
StatusCode lex_require_keys(const ParsedLine *parsed, const char *const *allowed, int allowed_count,
                            const char *const *required, int required_count);
StatusCode lex_text_arg(const ParsedLine *parsed, const char *key, const char **value);
StatusCode lex_lower_arg(const ParsedLine *parsed, const char *key, char *output, size_t capacity);
StatusCode lex_id_arg(const ParsedLine *parsed, const char *key, char *output, size_t capacity);
StatusCode lex_int_arg(const ParsedLine *parsed, const char *key, int *value);
StatusCode lex_int_arg_or(const ParsedLine *parsed, const char *key, int fallback, int *value);
StatusCode lex_bounded_int(const ParsedLine *parsed, const char *key, int minimum, int maximum,
                           int *value);
StatusCode lex_bounded_int_or(const ParsedLine *parsed, const char *key, int minimum, int maximum,
                              int fallback, int *value);

StatusCode dom_parse_root(const char *token, int *pitch);
const char *dom_root_name(int pitch);
int dom_scale_index(const char *scale);
int dom_note_count(const char *scale);
int dom_notes(int root, const char *scale, int *notes);
StatusCode dom_build(const char *id, int root, const char *scale, int tempo, ScaleEntity *entity);
StatusCode dom_transpose(const ScaleEntity *entity, int semitones, ScaleEntity *shifted);
int dom_span(const ScaleEntity *entity);
int64_t dom_score(const ScaleEntity *entity);
bool dom_valid(const ScaleEntity *entity);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *id);
const ScaleEntity *reg_get(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const ScaleEntity *entity);
StatusCode reg_replace(Registry *registry, const ScaleEntity *entity);
StatusCode reg_remove(Registry *registry, const char *id, ScaleEntity *removed);
StatusCode reg_require(const Registry *registry, const char *id, ScaleEntity *entity);
int reg_count(const Registry *registry);
void reg_all(const Registry *registry, ScaleEntity *output, int *count);
void reg_by_scale(const Registry *registry, const char *scale, ScaleEntity *output, int *count);
StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void reg_free_snapshot(Snapshot *snapshot);
void reg_rebuild_index(Registry *registry);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
StatusCode jrn_record(JournalLog *journal, const Registry *registry);
int jrn_size(const JournalLog *journal);
StatusCode jrn_peek(const JournalLog *journal, int steps);
StatusCode jrn_pop(JournalLog *journal, Snapshot *snapshot);

StatusCode ops_create(OperationEngine *engine, const ParsedLine *line, OpsResult *result);
StatusCode ops_transpose(OperationEngine *engine, const ParsedLine *line, OpsResult *result);
StatusCode ops_remove(OperationEngine *engine, const ParsedLine *line, OpsResult *result);
StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *line, OpsResult *result);

StatusCode srch_filter(const Registry *registry, const ParsedLine *line,
                       ScaleEntity *output, int *count);
StatusCode srch_rank(const Registry *registry, const ParsedLine *line, RankResult *ranked);

void met_summarize(const ScaleEntity *entities, int count, MetricsStats *stats);
void met_print_operation(const OpsResult *result);
void met_print_filter(const ScaleEntity *entities, int count);
void met_print_leaderboard(const RankResult *ranked);
void met_print_inspect(const ScaleEntity *entity);
const char *err_name(StatusCode status);
#endif
