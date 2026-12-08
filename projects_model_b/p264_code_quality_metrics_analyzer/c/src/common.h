#ifndef QUALITY_COMMON_H
#define QUALITY_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_ARGS 8
#define LEX_KEY_MAX 16
#define LEX_VALUE_MAX 64
#define DOM_FIELD_COUNT 4
#define OUT_LINE_MAX 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_VALUE,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_EMPTY
} StatusCode;

typedef struct {
    char command[LEX_KEY_MAX];
    char keys[LEX_MAX_ARGS][LEX_KEY_MAX];
    char values[LEX_MAX_ARGS][LEX_VALUE_MAX];
    int nargs;
    int error;
} ParsedLine;

typedef struct {
    char id[17];
    int64_t complexity;
    int64_t duplication;
    int64_t coverage;
    int64_t style;
} Project;

typedef struct {
    Project *items;
    size_t len;
} Snapshot;

typedef struct {
    Project *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Snapshot *entries;
    size_t len;
    size_t cap;
} Journal;

int lex_parse_line(const char *raw, ParsedLine *out);
int lex_parse_i64(const char *text, int64_t *value);
int lex_valid_id(const char *value);
int lex_exact_keys(const ParsedLine *line, const char **keys, int count);
const char *lex_arg(const ParsedLine *line, const char *key);

const char *dom_field_name(int index);
int dom_field_index(const char *field_name);
int dom_field_limits(const char *field_name, int64_t *minimum, int64_t *maximum);
int dom_in_bounds(const char *field_name, int64_t value);
int64_t dom_field_value(const Project *project, const char *field_name);
void dom_set_field(Project *project, const char *field_name, int64_t value);
void dom_build_project(Project *project, const char *id, const int64_t values[DOM_FIELD_COUNT]);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
Project *reg_find(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Project *project);
StatusCode reg_replace(Registry *registry, const Project *project);
StatusCode reg_remove(Registry *registry, const char *id);
void reg_capture(const Registry *registry, Snapshot *snapshot);
StatusCode reg_restore(Registry *registry, const Snapshot *snapshot);
void snap_free(Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
int jrn_undo(Journal *journal, int steps, Snapshot *restore);
int jrn_depth(const Journal *journal);

StatusCode ops_register(Registry *registry, Journal *journal, const Project *project);
StatusCode ops_update(Registry *registry, Journal *journal, const char *id,
                      const char *field_name, int64_t value);
StatusCode ops_remove(Registry *registry, Journal *journal, const char *id);
StatusCode ops_rollback(Registry *registry, Journal *journal, int steps, int *applied);
const char *ops_status_text(StatusCode status);

int64_t met_score(const Project *project);
const char *met_grade(int64_t score);
void met_mutation_line(char *buffer, size_t size, const char *action,
                       const Project *project, const char *field_name,
                       int64_t value, int has_field);
void met_report_line(char *buffer, size_t size, const Project *project);
void met_project_line(char *buffer, size_t size, const Project *project);
void met_rank_line(char *buffer, size_t size, int rank, const Project *project);
void met_rollback_line(char *buffer, size_t size, int applied, int remaining);

size_t srch_filter(const Project *projects, size_t count, const char *field_name,
                   int64_t minimum, int64_t maximum, Project **output);
size_t srch_leaderboard(const Project *projects, size_t count, int limit, Project **output);
#endif
