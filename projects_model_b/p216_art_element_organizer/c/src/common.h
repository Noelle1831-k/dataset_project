#ifndef ART_ORGANIZER_COMMON_H
#define ART_ORGANIZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ELEMENTS 128
#define MAX_HISTORY 1024
#define TOKEN_MAX 32
#define TOKEN_LEN 48
#define FIELD_MAX 10
#define LINE_CAP 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[16];
    char value[40];
} Field;

typedef struct {
    Field items[FIELD_MAX];
    int count;
} Fields;

typedef struct {
    char id[16];
    char name[32];
    char kind[10];
    char tag[32];
    int weight;
} Element;

typedef struct {
    Element items[MAX_ELEMENTS];
    size_t count;
    int64_t total_weight;
} Registry;

typedef struct {
    Element items[MAX_ELEMENTS];
    size_t count;
} Snapshot;

typedef struct {
    Snapshot entries[MAX_HISTORY];
    size_t len;
} Journal;

typedef struct {
    Registry registry;
    Journal *journal;
} Engine;

typedef struct {
    bool has_kind;
    bool has_tag;
    bool has_min;
    bool has_max;
    char kind[10];
    char tag[32];
    int min_weight;
    int max_weight;
} Filter;

typedef struct {
    int64_t count;
    int64_t total_weight;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t p95;
    int64_t maximum;
    int64_t minimum;
    int64_t spread;
    int64_t outliers;
} Stats;

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
StatusCode lex_parse_fields(char tokens[][TOKEN_LEN], int ntok, int start,
                            const char *const *allowed, int nallowed,
                            Fields *fields, const char **error);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value, const char **error);
int lex_valid_id(const char *text);
int lex_valid_text(const char *text, size_t limit);
int lex_field_get(const Fields *fields, const char *key, const char **value);
int lex_field_has(const Fields *fields, const char *key);

int dom_is_kind(const char *kind);
StatusCode dom_build_element(const Fields *fields, Element *element,
                             const char **error);
StatusCode dom_validate_patch(const Fields *patch, const char **error);

void reg_init(Registry *registry);
int reg_add(Registry *registry, const Element *element);
Element *reg_find(Registry *registry, const char *id);
int reg_replace(Registry *registry, const Element *element);
int reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
size_t reg_count(const Registry *registry);
int64_t reg_total(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
int jrn_rollback(Journal *journal, int64_t count, Snapshot *state);
size_t jrn_depth(const Journal *journal);

Engine *ops_create(void);
void ops_destroy(Engine *engine);
void ops_register(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                  char *out, size_t cap);
void ops_update(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                char *out, size_t cap);
void ops_remove(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                char *out, size_t cap);
void ops_rollback(Engine *engine, char tokens[][TOKEN_LEN], int ntok,
                  char *out, size_t cap);

StatusCode srch_parse_filter(char tokens[][TOKEN_LEN], int ntok, Filter *filter,
                             const char **error);
size_t srch_filter(const Element *items, size_t n, const Filter *filter,
                   Element *out, size_t cap);
size_t srch_ranked(const Element *items, size_t n, int64_t limit,
                   Element *out, size_t cap);

void met_compute(const Element *items, size_t n, Stats *stats);
void met_render_stats(const Stats *stats);
void met_render_elements(const Element *items, size_t n);
void met_render_ranked(const Element *items, size_t n);

#endif
