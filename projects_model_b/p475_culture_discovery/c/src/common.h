#ifndef CULTURE_COMMON_H
#define CULTURE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ITEMS 2048
#define MAX_FIELDS 12
#define MAX_TAGS 4
#define MAX_GROUPS 64
#define OUT_CAP 128
#define LINE_CAP 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_CONFLICT,
    ST_RANGE,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char ident[17];
    char region[17];
    char medium[16];
    char title[33];
    int64_t score;
    int64_t year;
    char tags[MAX_TAGS][13];
    int tag_count;
} CultureItem;

typedef struct {
    int count;
    char keys[MAX_FIELDS][16];
    char values[MAX_FIELDS][64];
} FieldMap;

typedef struct {
    CultureItem *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    Registry *versions;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

const char *st_name(StatusCode status);
StatusCode lex_parse(const char *line, char *command, size_t capacity, FieldMap *fields);
const char *lex_get(const FieldMap *fields, const char *key);
bool lex_check_keys(const FieldMap *fields, const char *const *allowed, int allowed_count);
bool lex_slug(const char *text, size_t width, char *output, size_t capacity);
bool lex_int(const char *text, int64_t minimum, int64_t maximum, int64_t *output);
bool lex_tags(const char *text, char tags[MAX_TAGS][13], int *tag_count);

bool dom_medium(const char *medium);
StatusCode dom_build(const FieldMap *fields, CultureItem *item);
StatusCode dom_revise(const CultureItem *source, const FieldMap *fields, CultureItem *item);
void dom_tag_text(const CultureItem *item, char *output, size_t capacity);
void dom_format_item(const CultureItem *item, char *output, size_t capacity);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_count(const Registry *registry);
const CultureItem *reg_at(const Registry *registry, int index);
const CultureItem *reg_find(const Registry *registry, const char *ident);
bool reg_add(Registry *registry, const CultureItem *item);
bool reg_replace(Registry *registry, const CultureItem *item);
bool reg_remove(Registry *registry, const char *ident);
bool reg_copy(Registry *target, const Registry *source);
void reg_restore(Registry *target, const Registry *source);

int jrn_init(Journal *journal, const Registry *initial);
int jrn_record(Journal *journal, const Registry *state);
int jrn_current(const Journal *journal);
bool jrn_contains(const Journal *journal, int64_t version);
const Registry *jrn_get(const Journal *journal, int version);
void jrn_free(Journal *journal);

int ops_init(Engine *engine);
void ops_free(Engine *engine);
const char *ops_tier(int64_t score);
StatusCode ops_register(Engine *engine, const FieldMap *fields, char *message, size_t capacity);
StatusCode ops_update(Engine *engine, const FieldMap *fields, char *message, size_t capacity);
StatusCode ops_remove(Engine *engine, const FieldMap *fields, char *message, size_t capacity);
StatusCode ops_rollback(Engine *engine, const FieldMap *fields, char *message, size_t capacity);

StatusCode srch_run(const Registry *registry, const FieldMap *fields,
                     CultureItem *rows, int row_capacity, int *matched, int *shown);
StatusCode met_render_search(const CultureItem *rows, int shown, int matched,
                             char lines[][LINE_CAP], int line_capacity, int *line_count);
StatusCode met_report(const Registry *registry, const FieldMap *fields,
                      char lines[][LINE_CAP], int line_capacity, int *line_count);

#endif
