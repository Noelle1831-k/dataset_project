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

#define MAX_CHORDS 1024
#define MAX_TOKENS 16
#define MAX_TOKEN 128
#define MAX_LINES 1100
#define MAX_LINE 200

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { QUAL_MAJ = 0, QUAL_MIN, QUAL_SUS4, QUAL_MIN7, QUAL_DOM7, QUAL_DIM7 } QualityCode;

typedef struct {
    char id[17];
    char root;
    QualityCode quality;
    int beats;
    int seq;
} Chord;

typedef struct {
    Chord items[MAX_CHORDS];
    int count;
} Registry;

typedef struct {
    Chord *data;
    int count;
} ChordList;

typedef struct {
    ChordList *history;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    bool has_root;
    bool has_quality;
    bool has_min;
    bool has_max;
    bool has_limit;
    bool score_sort;
    char root;
    QualityCode quality;
    int min_beats;
    int max_beats;
    int limit;
} Filter;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    char lines[MAX_LINES][MAX_LINE];
    int count;
} Output;

typedef struct {
    char id[17];
    int64_t tension;
    int64_t beats;
    int64_t score;
} MetricRow;

int lex_tokenize(const char *line, TokenList *out);
int lex_id(const char *token, char out[17], const char **error);
int lex_root(const char *token, char *out, const char **error);
int lex_quality(const char *token, QualityCode *out, const char **error);
int lex_integer(const char *token, int low, int high, const char *code, int *out);
int lex_beats(const char *token, int *out, const char **error);
int lex_filter(const TokenList *tokens, int start, Filter *out, const char **error);

const char *dom_quality_name(QualityCode quality);
int dom_quality_from_name(const char *name);
int dom_root_index(char root);
int64_t dom_interval_bonus(char previous_root, char root);
int64_t dom_tension(QualityCode quality);
int64_t dom_score(char root, QualityCode quality, int beats, char previous_root);
void dom_make_chord(Chord *chord, const char *id, char root, QualityCode quality, int beats, int seq);
void dom_row(char *buffer, size_t size, const Chord *chord, char previous_root);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
int reg_find(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const char *id, char root, QualityCode quality, int beats);
StatusCode reg_update(Registry *registry, int index, char root, QualityCode quality, int beats);
StatusCode reg_remove(Registry *registry, int index);
char reg_prev_root(const Registry *registry, int index);
StatusCode reg_snapshot(const Registry *registry, ChordList *out);
StatusCode reg_restore(Registry *registry, const ChordList *state);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_reset(Journal *journal, const Registry *registry);
StatusCode jrn_commit(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps, int *count_after);
int jrn_depth(const Journal *journal);

StatusCode ops_init(OperationEngine *engine);
StatusCode ops_define(OperationEngine *engine, const char *id, char root, QualityCode quality,
                      int beats, Output *out, const char **error);
StatusCode ops_update(OperationEngine *engine, const char *id, const char *field,
                      const char *raw_value, Output *out, const char **error);
StatusCode ops_remove(OperationEngine *engine, const char *id, Output *out, const char **error);
StatusCode ops_rollback(OperationEngine *engine, int steps, Output *out, const char **error);
StatusCode ops_suggest(OperationEngine *engine, const char *id, Output *out, const char **error);

void srch_render(const Registry *registry, const Filter *filter, Output *out);
void met_build_rows(const Registry *registry, MetricRow *rows, int *count);
void met_render(const MetricRow *rows, int count, Output *out);

static inline void out_init(Output *out) {
    out->count = 0;
}

static inline void out_add(Output *out, const char *text) {
    if (out->count < MAX_LINES) {
        snprintf(out->lines[out->count], MAX_LINE, "%s", text);
        out->count += 1;
    }
}

#endif
