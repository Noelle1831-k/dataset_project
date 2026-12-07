#ifndef DOODLE_COMMON_H
#define DOODLE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DOM_MAX_DIM 256
#define DOM_MAX_BRUSH 31
#define DOM_MAX_Z 9999
#define DOM_MAX_LAYERS 64
#define DOM_MAX_FIELDS 16
#define DOM_MAX_HISTORY 4096
#define DOM_STATUS_ACTIVE "active"

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[13];
    char value[64];
} Field;

typedef struct {
    int blank;
    char command[16];
    Field fields[DOM_MAX_FIELDS];
    int field_count;
} ParsedLine;

typedef struct {
    char id[13];
    int64_t width;
    int64_t height;
    int64_t z;
    int64_t strokes;
    int64_t erases;
    int64_t coverage;
    char status[8];
} Layer;

typedef struct {
    int64_t strokes;
    int64_t erases;
    int64_t coverage;
} Totals;

typedef struct {
    Layer layers[DOM_MAX_LAYERS];
    int count;
} Registry;

enum JournalAction { JRN_CREATE = 1, JRN_STROKE, JRN_ERASE, JRN_REORDER };

typedef struct {
    int action;
    char id[13];
    int has_before;
    Layer before;
} JournalEntry;

typedef struct {
    JournalEntry entries[DOM_MAX_HISTORY];
    int depth;
} Journal;

typedef struct {
    int64_t minimum;
    int64_t maximum;
    int has_z;
    int64_t z;
    int has_id;
    char id[13];
    int sort_mode;
    int descending;
    int64_t limit;
} FilterOptions;

typedef struct {
    int64_t layers;
    int64_t strokes;
    int64_t erases;
    int64_t coverage;
    int64_t mean;
    int64_t median;
    int64_t maximum;
} Stats;

int lex_parse_line(const char *line, ParsedLine *out);
int lex_field_index(const ParsedLine *parsed, const char *key);
int lex_require_fields(const ParsedLine *parsed, const char *const *keys, int count);
int lex_reject_extra(const ParsedLine *parsed, const char *const *allowed, int count);
int lex_int_field(const ParsedLine *parsed, const char *key, int64_t low, int64_t high,
                  int64_t *out);
const char *lex_text_field(const ParsedLine *parsed, const char *key);

int dom_valid_id(const char *value);
Layer dom_make_layer(const char *id, int64_t width, int64_t height, int64_t z);
Layer dom_clone_layer(const Layer *layer);
int64_t dom_clip_area(int64_t x, int64_t y, int64_t width, int64_t height, int64_t size);
int64_t dom_ink_from_area(int64_t area, int64_t opacity);

void reg_init(Registry *registry);
Layer *reg_get(Registry *registry, const char *id);
int reg_has(const Registry *registry, const char *id);
int reg_add(Registry *registry, const Layer *layer);
void reg_remove(Registry *registry, const char *id);
void reg_restore(Registry *registry, const Layer *layer);
int64_t reg_count(const Registry *registry);
int64_t reg_next_z(const Registry *registry);
Totals reg_totals(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, int action, const char *id, const Layer *before);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

int ops_create(Registry *registry, Journal *journal, const char *id, int64_t width,
               int64_t height, char *out, size_t out_size);
int ops_stroke(Registry *registry, Journal *journal, const char *id, int64_t x, int64_t y,
               int64_t size, int64_t opacity, char *out, size_t out_size);
int ops_erase(Registry *registry, Journal *journal, const char *id, int64_t x, int64_t y,
              int64_t size, char *out, size_t out_size);
int ops_reorder(Registry *registry, Journal *journal, const char *id, int64_t z,
                char *out, size_t out_size);

int srch_filter(Registry *registry, const FilterOptions *options, Layer *out, int max_out,
                int *out_count);
int srch_leaderboard(Registry *registry, int64_t top_count, Layer *out, int max_out,
                     int *out_count);

void met_compute(const Registry *registry, Stats *stats);
void met_render(const Registry *registry, int64_t top_count, FILE *stream);

#endif
