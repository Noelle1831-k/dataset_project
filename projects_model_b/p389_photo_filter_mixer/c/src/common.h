#ifndef PHOTO_FILTER_COMMON_H
#define PHOTO_FILTER_COMMON_H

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
#define TOKEN_MAX 64
#define TOKENS_MAX 12
#define FILTER_MAX 128
#define IMAGE_MAX 128
#define LAYER_MAX 16
#define HISTORY_MAX 4096
#define SCALE_BP 10000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char filter_id[ID_MAX + 1];
    char category[8];
    int64_t strength_bp;
    int64_t r_shift;
    int64_t g_shift;
    int64_t b_shift;
} Filter;

typedef struct {
    char filter_id[ID_MAX + 1];
    int64_t mix_bp;
} Layer;

typedef struct {
    char image_id[ID_MAX + 1];
    int64_t width;
    int64_t height;
    int64_t r;
    int64_t g;
    int64_t b;
    int revision;
    int layer_count;
    Layer layers[LAYER_MAX];
} Image;

typedef struct {
    Filter filters[FILTER_MAX];
    int filter_count;
    Image images[IMAGE_MAX];
    int image_count;
} Registry;

typedef struct {
    bool is_filter;
    char key[ID_MAX + 1];
    bool existed;
    union {
        Filter filter;
        Image image;
    } payload;
} Snapshot;

typedef struct {
    Snapshot entries[HISTORY_MAX];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    char tokens[TOKENS_MAX][TOKEN_MAX + 1];
    int count;
} TokenLine;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t maximum;
    int64_t spread;
} MixMetrics;

bool lex_clean_line(const char *raw, char out[], size_t cap);
void lex_split(const char *text, TokenLine *line);
bool lex_decode_int(const char *token, int64_t *value);
bool lex_decode_range(const char *token, int64_t low, int64_t high, int64_t *value);
bool lex_valid_id(const char *token);
bool lex_valid_category(const char *token);
void lex_copy_token(char dest[ID_MAX + 1], const char *source);

int64_t dom_clamp(int64_t value);
int64_t dom_scale_signed(int64_t value, int64_t basis_points);
void dom_layer_effect(const Filter *preset, int64_t mix_bp, int64_t effect[3]);
void dom_compose_color(const Image *image, const Filter *presets, int preset_count,
                       int64_t color[3]);
int64_t dom_luma(int64_t red, int64_t green, int64_t blue);
Filter dom_clone_filter(const Filter *source);
Image dom_clone_image(const Image *source);

void reg_init(Registry *registry);
Filter *reg_find_filter(Registry *registry, const char *filter_id);
Image *reg_find_image(Registry *registry, const char *image_id);
bool reg_put_filter(Registry *registry, const Filter *preset);
bool reg_put_image(Registry *registry, const Image *image);
bool reg_drop_filter(Registry *registry, const char *filter_id);
bool reg_drop_image(Registry *registry, const char *image_id);
int reg_filter_count(const Registry *registry);
int reg_image_count(const Registry *registry);
int64_t reg_usage(const Registry *registry, const char *filter_id);
int64_t reg_total_layers(const Registry *registry);

MixMetrics met_summarize(const int64_t *values, int count);
void met_print_mix(const int64_t *values, int count);
void met_print_search_header(int count, const int64_t *values);
void met_print_filter(const Filter *preset, int64_t uses);

void jrn_init(Journal *journal);
int jrn_size(const Journal *journal);
bool jrn_record_filter(Journal *journal, Registry *registry, const char *filter_id);
bool jrn_record_image(Journal *journal, Registry *registry, const char *image_id);
bool jrn_undo_one(Journal *journal, Registry *registry);
int jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

void srch_run(Registry *registry, const char *category, int64_t minimum_bp);

void ops_init(OperationEngine *engine);
void ops_define(OperationEngine *engine, const TokenLine *line);
void ops_load(OperationEngine *engine, const TokenLine *line);
void ops_apply(OperationEngine *engine, const TokenLine *line);
void ops_adjust(OperationEngine *engine, const TokenLine *line);
void ops_inspect(OperationEngine *engine, const TokenLine *line);
void ops_search(OperationEngine *engine, const TokenLine *line);
void ops_rollback(OperationEngine *engine, const TokenLine *line);

#endif
