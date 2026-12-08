#ifndef COMMON_H
#define COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_DIM 64
#define MAX_DEPTH 64
#define MAX_TOKENS 16

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_EMPTY,
    ST_HISTORY
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    int w;
    int h;
    uint8_t *px;
} Image;

typedef struct {
    Image *items;
    size_t count;
    size_t cap;
} Registry;

typedef struct {
    char id[MAX_ID + 1];
    Image *stack;
    size_t count;
    size_t cap;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t cap;
} Journal;

typedef struct {
    int64_t n;
    int min_value;
    int max_value;
    int64_t mean;
    int median;
    int p90;
    int64_t checksum;
} Stats;

int lex_split(char *line, char *tokens[], int cap);
bool lex_parse_int(const char *text, int low, int high, int *value);
bool lex_valid_id(const char *text);

int dom_clamp(int64_t value);
int64_t dom_trunc_div(int64_t a, int64_t b);
Image dom_build_image(const char *id, int width, int height, int seed);
Image dom_clone(const Image *source);
void dom_free(Image *image);
int64_t dom_checksum(const Image *image);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
size_t reg_count(Registry *registry);
bool reg_has(Registry *registry, const char *id);
Image *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Image *image);
void reg_put(Registry *registry, const Image *image);
size_t reg_collect(Registry *registry, Image **out, int cap);

Image ops_adjust(const Image *image, int brightness, int contrast);
Image ops_filter(const Image *image, const char *name);
Image ops_crop(const Image *image, int x, int y, int width, int height);
Image ops_resize(const Image *image, int width, int height);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Image *image);
size_t jrn_depth(Journal *journal, const char *id);
bool jrn_take(Journal *journal, const char *id, int steps, Image *snapshot);

int64_t met_metric(const Image *image, const char *name);
void met_compute(const Image *image, Stats *stats);
void met_histogram(const Image *image, int bins[8]);
void met_format_inspect(const Image *image, char *out, size_t cap);
void met_format_row(int rank, const Image *image, const char *metric,
                    char *out, size_t cap);

size_t srch_rank(Registry *registry, const char *metric, const char *order,
                 int top, int min_width, int max_width, Image **out, int cap);

#endif
