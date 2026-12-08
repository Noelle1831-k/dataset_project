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

#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define MAX_RECORDS 512
#define MAX_OUTPUT 16384

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_RANGE
} StatusCode;

typedef struct {
    char id[32];
    int64_t width;
    int64_t height;
    char fmt[8];
    char mode[12];
    int64_t out_w;
    int64_t out_h;
    bool resized;
} ImageRecord;

typedef struct {
    ImageRecord items[MAX_RECORDS];
    size_t count;
} Registry;

typedef struct {
    ImageRecord *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *frames;
    size_t len;
    size_t cap;
    size_t limit;
} Journal;

typedef struct {
    int64_t count;
    int64_t resized;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} Metrics;

int lex_split(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *value);
int lex_valid_id(const char *text);
int lex_enum(const char *text, const char *const choices[], size_t nchoices,
             char out[], size_t out_size);

int dom_build(const char *ident, int64_t width, int64_t height,
              const char *fmt, const char *mode, ImageRecord *record);
void dom_effective_size(const ImageRecord *record, int64_t *width, int64_t *height);
int64_t dom_area(const ImageRecord *record);
void dom_resize(const ImageRecord *record, int64_t target_w, int64_t target_h,
                int64_t *out_w, int64_t *out_h);

void reg_init(Registry *registry);
ImageRecord *reg_find(Registry *registry, const char *ident);
int reg_add(Registry *registry, const ImageRecord *record);
int reg_remove(Registry *registry, const char *ident);
size_t reg_count(const Registry *registry);
int64_t reg_resized_count(const Registry *registry);
int reg_snapshot(const Registry *registry, ImageRecord **items, size_t *count);
void reg_restore(Registry *registry, const ImageRecord *items, size_t count);

void jrn_init(Journal *journal, size_t limit);
void jrn_record(Journal *journal, const Registry *registry, const char *label);
int jrn_rewind(Journal *journal, Registry *registry, size_t steps);
size_t jrn_size(const Journal *journal);
void jrn_free(Journal *journal);

int srch_filter(const ImageRecord *records, size_t count, const char *fmt,
                int64_t min_w, int64_t min_h, ImageRecord **rows, size_t *row_count);
int srch_leaderboard(const ImageRecord *records, size_t count, int64_t limit,
                     ImageRecord **rows, size_t *row_count);

Metrics met_calculate(const ImageRecord *records, size_t count, int64_t resized);
int met_render(const ImageRecord *records, size_t count, int64_t resized,
               char *out, size_t out_size);

int ops_execute(Registry *registry, Journal *journal,
                char tokens[][MAX_TOKEN], int token_count,
                char *out, size_t out_size);
#endif
