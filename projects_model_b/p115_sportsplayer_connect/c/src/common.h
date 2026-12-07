#ifndef SPORTS_COMMON_H
#define SPORTS_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_OUTPUT_LINES 64
#define LINE_CHARS 192
#define MAX_TOKENS 64

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_BAD_SYNTAX, ST_NOT_FOUND, ST_EXISTS, ST_EMPTY
} StatusCode;

typedef struct {
    int64_t id;
    char name[17];
    char sport[16];
    int64_t skill;
    int64_t avail;
    int64_t matches;
} Athlete;

typedef struct {
    Athlete *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Athlete *items;
    size_t len;
} Snapshot;

typedef struct {
    Snapshot *entries;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    char sport[16];
    int count;
} SportCount;

typedef struct {
    bool has_sport;
    char sport[16];
    int64_t skill_min;
    int64_t avail_min;
    int64_t avail_max;
    char sort_mode[8];
    int64_t limit;
} FilterSpec;

typedef struct {
    char lines[MAX_OUTPUT_LINES][LINE_CHARS];
    int count;
} Output;

int lex_tokenize(char *line, char **tokens, int max_tokens);
bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *value);
bool lex_name(const char *raw);
bool lex_sport(const char *raw);
bool lex_assignment(char *token, char **field, char **value);

int dom_decode(char **tokens, int count, Athlete *athlete, char error[16]);
int dom_apply(Athlete *athlete, const char *field, const char *raw, char error[16]);
bool dom_can_match(const Athlete *left, const Athlete *right);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_find(const Registry *registry, int64_t id);
Athlete *reg_get(Registry *registry, int64_t id);
int reg_add(Registry *registry, const Athlete *athlete);
int reg_remove(Registry *registry, int64_t id);
Athlete *reg_all(const Registry *registry, size_t *count);
int reg_count(const Registry *registry);
int64_t reg_total_matches(const Registry *registry);
int reg_sports_count(const Registry *registry);
Snapshot reg_snapshot(const Registry *registry);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, Snapshot snapshot);
int jrn_rollback(Journal *journal, Registry *registry, int64_t steps);
size_t jrn_size(const Journal *journal);

bool srch_best(const Registry *registry, const Athlete *subject,
               int64_t *partner, int64_t *avail_gap, int64_t *skill_gap);
int srch_parse_filter(char **args, int count, FilterSpec *spec);
int srch_filter(const Registry *registry, const FilterSpec *spec,
                Athlete rows[], int max_rows);

void out_init(Output *output);
void out_add(Output *output, const char *line);
void met_render(const Registry *registry, Output *output);
int ops_execute(Registry *registry, Journal *journal, char **tokens,
                int count, Output *output, bool *stop);
#endif
