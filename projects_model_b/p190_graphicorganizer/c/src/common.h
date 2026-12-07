#ifndef GRAPHIC_COMMON_H
#define GRAPHIC_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUP,
               ST_BOUNDS, ST_SYNTAX, ST_UNKNOWN } StatusCode;

typedef struct { char key[24]; char value[48]; } Field;
typedef struct { Field items[16]; int count; } FieldMap;

typedef struct {
    char id[17], kind[8], style[8], label[25];
    int64_t x, y, w, h, layer;
} Element;

typedef struct { int64_t cols, rows, cell, gap; } Grid;
typedef struct { Element *items; size_t count, cap; } Registry;
typedef struct { Element *items; size_t count; } Snapshot;
typedef struct { Snapshot *items; size_t count, cap; } Journal;
typedef struct { Registry reg; Journal journal; Grid grid; } Engine;

const char *lex_status_name(StatusCode status);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_word(const char *text, size_t max_len, char *out);
StatusCode lex_parse_line(char *line, char command[24], FieldMap *fields);
const char *lex_fields_get(const FieldMap *fields, const char *key);
bool lex_fields_has(const FieldMap *fields, const char *key);
StatusCode lex_fields_require(const FieldMap *fields, const char *const *allowed,
                              const char *const *required);

StatusCode dom_validate(int64_t x, int64_t y, int64_t w, int64_t h, int64_t layer);
int64_t dom_area(const Element *entry);
StatusCode dom_build(const FieldMap *fields, Element *out);
StatusCode dom_update(const Element *entry, const FieldMap *fields, Element *out);
StatusCode dom_grid(const FieldMap *fields, Grid *out);

StatusCode reg_init(Registry *reg);
void reg_destroy(Registry *reg);
size_t reg_count(const Registry *reg);
bool reg_has(const Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Element *entry);
const Element *reg_get(const Registry *reg, const char *id);
StatusCode reg_replace(Registry *reg, const Element *entry);
StatusCode reg_remove(Registry *reg, const char *id);
StatusCode reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);
int64_t reg_kind_count(const Registry *reg, const char *kind);
size_t reg_layer_count(const Registry *reg, int64_t layer);

StatusCode jrn_init(Journal *journal);
void jrn_destroy(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *reg);
StatusCode jrn_parse_steps(const FieldMap *fields, int64_t *steps);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
                        int64_t *applied, int64_t *depth);

void ops_init(Engine *engine);
void ops_destroy(Engine *engine);
StatusCode ops_add(Engine *engine, const FieldMap *fields, char id_out[17]);
StatusCode ops_update(Engine *engine, const FieldMap *fields, char id_out[17]);
StatusCode ops_remove(Engine *engine, const FieldMap *fields, char id_out[17]);
StatusCode ops_rollback(Engine *engine, const FieldMap *fields, int64_t *applied,
                        int64_t *depth);
StatusCode ops_set_grid(Engine *engine, const FieldMap *fields, Grid *out);

StatusCode srch_query(const Registry *reg, const FieldMap *fields, Element **out,
                      size_t *count);
StatusCode met_format_element(const Element *entry, char *out, size_t size);
StatusCode met_format_rollback(int64_t applied, int64_t depth, char *out, size_t size);
StatusCode met_stats(const Registry *reg, const Grid *grid, FILE *stream);
#endif
