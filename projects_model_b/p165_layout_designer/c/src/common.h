#ifndef LAYOUT_COMMON_H
#define LAYOUT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define FIELD_MAX 20
#define FIELD_KEY_MAX 24
#define FIELD_VALUE_MAX 96
#define ID_MAX 32
#define KIND_MAX 8
#define COMMAND_MAX 24
#define LINE_MAX_BYTES 4096

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_ID_EXISTS,
    ST_RANGE
} StatusCode;

typedef struct {
    char key[FIELD_KEY_MAX];
    char value[FIELD_VALUE_MAX];
} Field;

typedef struct {
    Field entries[FIELD_MAX];
    int count;
} Fields;

typedef struct {
    char command[COMMAND_MAX];
    Fields fields;
} Lexed;

typedef struct {
    char eid[ID_MAX + 1];
    char kind[KIND_MAX];
    i64 x;
    i64 y;
    i64 w;
    i64 h;
    i64 layer;
} Element;

typedef struct {
    Element *items;
    size_t count;
} ElementList;

typedef struct {
    Element *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    char label[COMMAND_MAX];
    ElementList state;
} Frame;

typedef struct {
    Frame *frames;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Ops;

StatusCode lex_decode(const char *line, Lexed *out);
StatusCode lex_parse_int(const char *value, i64 *out);
StatusCode lex_parse_id(const char *value, char out[ID_MAX + 1]);
StatusCode lex_parse_kind(const char *value, char out[KIND_MAX]);
StatusCode lex_parse_target(const char *value, int *scope, char operand[ID_MAX + 1]);
const char *fld_get(const Fields *fields, const char *key);
bool fld_has(const Fields *fields, const char *key);
StatusCode lex_check_keys(const Fields *fields, const char *const *required, size_t req_count,
                          const char *const *optional, size_t opt_count);
const char *status_code(StatusCode status);

i64 dom_area(const Element *element);
i64 dom_right(const Element *element);
i64 dom_bottom(const Element *element);
StatusCode dom_build(const Fields *fields, Element *out);
StatusCode dom_update(const Element *element, const Fields *fields, Element *out);
i64 dom_overlap(const Element *left, const Element *right_item);
void dom_row(const Element *element, char *buffer, size_t cap);

void list_free(ElementList *list);
void reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Element *element);
Element *reg_get(Registry *registry, const char *eid);
bool reg_contains(const Registry *registry, const char *eid);
bool reg_remove(Registry *registry, const char *eid);
size_t reg_count(const Registry *registry);
StatusCode reg_all(const Registry *registry, ElementList *out);
StatusCode reg_snapshot(const Registry *registry, ElementList *out);
void reg_restore(Registry *registry, const ElementList *state);
i64 reg_total_area(const Registry *registry);
void reg_bounds(const Registry *registry, i64 *width, i64 *height);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *label, const Registry *registry);
size_t jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, i64 steps, Registry *registry);

StatusCode ops_register(Ops *ops, const Fields *fields, char *out, size_t cap);
StatusCode ops_update(Ops *ops, const Fields *fields, char *out, size_t cap);
StatusCode ops_remove(Ops *ops, const Fields *fields, char *out, size_t cap);
StatusCode ops_align(Ops *ops, const Fields *fields, char *out, size_t cap);
StatusCode ops_rollback(Ops *ops, const Fields *fields, char *out, size_t cap);

typedef struct {
    int kind;
    i64 minw;
    i64 maxw;
    i64 minarea;
    i64 maxarea;
    i64 top;
    bool has_top;
    char sort_key[8];
} FilterPlan;

StatusCode srch_decode(const Fields *fields, FilterPlan *plan);
StatusCode srch_apply(const ElementList *elements, const FilterPlan *plan, ElementList *out);
i64 srch_count_overlaps(const ElementList *elements);
int srch_cmp_key(const Element *left, const Element *right, const char *sort_key);

void met_item_report(const Element *element, char *buffer, size_t cap);
StatusCode met_summary_report(const Registry *registry, char *buffer, size_t cap);
void met_emit_filter(const ElementList *elements, FILE *out);

#endif
