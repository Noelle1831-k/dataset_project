#ifndef BEAT_COMMON_H
#define BEAT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define PATT_MAX 64
#define CELL_MAX 64
#define ID_CAP 49
#define SOUND_CAP 8
#define TOKEN_CAP 64
#define MAX_TOKENS 24
#define FIELD_MAX 12
#define KEY_CAP 24
#define VALUE_CAP 64
#define LINE_CAP 256
#define OUT_MAX 128
#define JOURNAL_BASE_CAP 16

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_DUP_KEY,
    ST_MISSING,
    ST_BAD_INT,
    ST_RANGE,
    ST_BAD_ID,
    ST_BAD_CHOICE,
    ST_BAD_VERB,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_EMPTY_STEP,
    ST_BAD_FIELD,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Field;

typedef struct {
    Field items[FIELD_MAX];
    int count;
} Fields;

typedef struct {
    char verb[12];
    Fields fields;
} Request;

typedef struct {
    char text[OUT_MAX][LINE_CAP];
    int count;
} Lines;

typedef struct {
    int bpm;
    int swing;
    int quantize;
} Config;

typedef struct {
    char ident[ID_CAP];
    char sound[SOUND_CAP];
    int steps;
    int default_velocity;
    int present[CELL_MAX];
    int velocity[CELL_MAX];
    int hits;
    int velocity_sum;
} Pattern;

typedef struct {
    Pattern items[PATT_MAX];
    int count;
    int mutations;
    int placements;
} Registry;

typedef struct {
    int patterns;
    int hits;
    int velocity_sum;
    int mutations;
    int placements;
} Aggregate;

typedef struct {
    Registry repo;
    Config config;
    char label[32];
} Snapshot;

typedef struct {
    Snapshot base;
    Snapshot *entries;
    int count;
    int capacity;
    int has_base;
} Journal;

typedef struct {
    const Pattern *items[PATT_MAX];
    int count;
} PatternList;

typedef struct {
    Registry *repo;
    Config *config;
    Journal *journal;
} OperationEngine;

const char *status_name(StatusCode code);
void lines_reset(Lines *lines);
void lines_add(Lines *lines, const char *format, ...);
bool fields_has(const Fields *fields, const char *key);
const char *fields_get(const Fields *fields, const char *key);
StatusCode lex_tokenize(const char *raw, char tokens[MAX_TOKENS][TOKEN_CAP], int *count);
StatusCode lex_parse_line(const char *raw, Request *request, int *blank);
StatusCode lex_int(const Fields *fields, const char *key, int low, int high, bool required,
                   int *value, bool *present);
StatusCode lex_word(const Fields *fields, const char *key, bool required, const char **value,
                    bool *present);
StatusCode lex_choice(const Fields *fields, const char *key, const char *const *choices,
                      int choice_count, const char *fallback, const char **value);

bool dom_sound_valid(const char *sound);
StatusCode dom_build_pattern(Pattern *pattern, const char *ident, const char *sound,
                             int steps, int velocity);
StatusCode dom_validated_step(const Pattern *pattern, int step);
void dom_place(Pattern *pattern, int step, int velocity);
StatusCode dom_clear(Pattern *pattern, int step);
int dom_hits(const Pattern *pattern);
int dom_velocity_sum(const Pattern *pattern);
int dom_avg_velocity(const Pattern *pattern);
int dom_density(const Pattern *pattern);
int dom_energy(const Pattern *pattern, const Config *config);
void dom_inspect(const Pattern *pattern, char *out, size_t cap);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Pattern *pattern);
Pattern *reg_get(Registry *registry, const char *ident);
bool reg_has(const Registry *registry, const char *ident);
int reg_all(const Registry *registry, PatternList *list);
int reg_sound(const Registry *registry, const char *sound, PatternList *list);
void reg_record_change(Registry *registry);
void reg_record_placement(Registry *registry);
Aggregate reg_aggregate(const Registry *registry);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_start(Journal *journal, const Registry *repo, const Config *config);
StatusCode jrn_record(Journal *journal, const Registry *repo, const Config *config,
                      const char *label);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int count, Registry *out_repo, Config *out_config,
                        bool *changed);

void ops_init(OperationEngine *engine, Registry *repo, Config *config, Journal *journal);
StatusCode ops_define(OperationEngine *engine, const Fields *fields, Lines *out);
StatusCode ops_place(OperationEngine *engine, const Fields *fields, Lines *out);
StatusCode ops_remove(OperationEngine *engine, const Fields *fields, Lines *out);
StatusCode ops_config(OperationEngine *engine, const Fields *fields, Lines *out);
StatusCode ops_rollback(OperationEngine *engine, const Fields *fields, Lines *out);

int srch_score(const Pattern *pattern, const char *metric, const Config *config);
void srch_rank(PatternList *list, const char *metric, const Config *config);
void srch_top(PatternList *list, int top);
StatusCode srch_filter(Registry *repo, const Fields *fields, const Config *config,
                       PatternList *out);
void srch_render_row(const Pattern *pattern, const Config *config, char *out, size_t cap);

int met_median(int *values, int count);
int met_percentile(int *values, int count, int percent);
void met_summary(const Registry *repo, const Config *config, char *out, size_t cap);
void met_leaderboard(const PatternList *list, const char *metric, const Config *config,
                     Lines *out);
void met_inspect(const Pattern *pattern, char *out, size_t cap);

#endif
