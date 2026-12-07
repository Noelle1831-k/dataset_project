#ifndef P196_COMMON_H
#define P196_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 16
#define LABEL_MAX 16
#define TOKEN_MAX 128
#define MAX_TOKENS 8
#define MAX_CLASSES 1024
#define TOP_ROWS 10
#define COORD_MIN INT64_C(-100000)
#define COORD_MAX INT64_C(100000)

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char ident[ID_MAX + 1];
    char label[LABEL_MAX + 1];
    int64_t x;
    int64_t y;
} Sample;

typedef struct {
    char label[LABEL_MAX + 1];
    int64_t x;
    int64_t y;
} ClassCentroid;

typedef struct {
    ClassCentroid items[MAX_CLASSES];
    size_t len;
} Model;

typedef struct {
    Sample *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Sample *samples;
    size_t sample_count;
    ClassCentroid model[MAX_CLASSES];
    size_t model_count;
    bool has_model;
} Snapshot;

typedef struct {
    Snapshot *entries;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    int64_t value;
    const char *error;
} Decoded;

typedef enum {
    RK_NONE = 0,
    RK_REGISTER,
    RK_UPDATE,
    RK_REMOVE,
    RK_TRAIN,
    RK_PREDICT,
    RK_LEADERBOARD,
    RK_ROLLBACK
} ResultKind;

typedef struct {
    char label[LABEL_MAX + 1];
    int count;
    int64_t cx;
    int64_t cy;
    int64_t spread;
} ClassRow;

typedef struct {
    bool ok;
    const char *error;
    ResultKind kind;
    char id[ID_MAX + 1];
    char label[LABEL_MAX + 1];
    size_t total;
    size_t classes;
    size_t samples;
    size_t centroids;
    size_t restored;
    int accuracy_bps;
    int64_t distance;
    bool trained;
    ClassRow rows[TOP_ROWS];
    size_t row_count;
} Result;

typedef struct {
    Registry registry;
    Journal journal;
    Model model;
    bool has_model;
} OpsEngine;

typedef struct {
    char text[TOKEN_MAX];
} Token;

size_t lex_tokenize(const char *line, Token *tokens, size_t max_tokens);
bool lex_identifier(const char *text);
bool lex_label(const char *text);
Decoded lex_int(const char *token, int64_t low, int64_t high);
Decoded lex_coord(const char *token);

Sample dom_make_sample(const char *ident, const char *label, int64_t x, int64_t y);
int64_t dom_trunc_div(int64_t total, int64_t count);
ClassCentroid dom_centroid_of(const Sample *samples, size_t count);
int64_t dom_squared_distance(int64_t x1, int64_t y1, int64_t x2, int64_t y2);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const Sample *sample);
bool reg_update(Registry *reg, const Sample *sample);
bool reg_remove(Registry *reg, const char *ident);
const Sample *reg_get(const Registry *reg, const char *ident);
size_t reg_count(const Registry *reg);
const Sample *reg_data(const Registry *reg);
void reg_copy_samples(const Registry *reg, Sample **out, size_t *count);
void reg_restore(Registry *reg, const Sample *samples, size_t count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Snapshot *snapshot);
size_t jrn_depth(const Journal *journal);
size_t jrn_restore(Journal *journal, size_t steps, Snapshot *out);

void srch_nearest(const Model *model, int64_t x, int64_t y,
                  const char **label, int64_t *distance);
void srch_rebuild_model(const Sample *samples, size_t count, Model *model);
size_t srch_rank_classes(const Sample *samples, size_t count,
                         const Model *model, size_t limit, int min_count,
                         ClassRow *rows);

int met_accuracy_bps(const Sample *samples, size_t count, const Model *model);
void met_print_result(FILE *out, const Result *result);

void ops_init(OpsEngine *engine);
void ops_free(OpsEngine *engine);
void ops_register(OpsEngine *engine, const Sample *sample, Result *result);
void ops_update(OpsEngine *engine, const Sample *sample, Result *result);
void ops_remove(OpsEngine *engine, const char *ident, Result *result);
void ops_train(OpsEngine *engine, Result *result);
void ops_predict(OpsEngine *engine, int64_t x, int64_t y, Result *result);
void ops_leaderboard(OpsEngine *engine, size_t limit, int min_count, Result *result);
void ops_rollback(OpsEngine *engine, size_t steps, Result *result);

#endif
