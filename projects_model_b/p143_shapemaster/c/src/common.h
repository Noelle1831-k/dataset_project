#ifndef SHAPEMASTER_COMMON_H
#define SHAPEMASTER_COMMON_H
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

typedef long long i64;

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

#define TEXT_CAP 4096
typedef struct {
  char data[TEXT_CAP];
  size_t len;
} Text;

#define MAX_ARGS 12
#define MAX_KEY 20
#define MAX_VALUE 64

typedef struct {
  char keys[MAX_ARGS][MAX_KEY];
  char vals[MAX_ARGS][MAX_VALUE];
  int count;
} ArgMap;

typedef struct {
  char id[13];
  char kind[8];
  char tint[8];
  i64 x;
  i64 y;
  i64 w;
  i64 h;
  int layer;
} Shape;

typedef struct {
  Shape *items;
  int count;
  int cap;
} Registry;

typedef struct {
  Shape *items;
  int count;
  char label[16];
} Snapshot;

typedef struct {
  Snapshot *slots;
  int count;
  int cap;
} Journal;

typedef struct {
  Registry registry;
  Journal journal;
} Engine;

#define KIND_COUNT 4
#define TINT_COUNT 5
#define SORT_COUNT 3
extern const char *const KIND_NAMES[KIND_COUNT];
extern const char *const TINT_NAMES[TINT_COUNT];
extern const char *const SORT_NAMES[SORT_COUNT];

StatusCode lex_fail(StatusCode status, const char *code);
const char *lex_error_code(void);
void lex_clear_error(void);
StatusCode lex_parse_line(const char *line, char *command, size_t command_cap, ArgMap *args);
const char *lex_get(const ArgMap *args, const char *key);
int lex_has(const ArgMap *args, const char *key);
StatusCode lex_ensure_keys(const ArgMap *args, const char *const *allowed, int allowed_count);
StatusCode lex_int_req(const ArgMap *args, const char *key, i64 low, i64 high, i64 *out);
StatusCode lex_int_opt(const ArgMap *args, const char *key, i64 low, i64 high,
                       i64 *out, int *present);
StatusCode lex_enum_req(const ArgMap *args, const char *key,
                        const char *const *choices, int choice_count,
                        char *out, size_t out_cap);
StatusCode lex_enum_opt(const ArgMap *args, const char *key,
                        const char *const *choices, int choice_count,
                        char *out, size_t out_cap, int *present);
StatusCode lex_id(const ArgMap *args, char *out, size_t out_cap);

void txt_init(Text *text);
void txt_reset(Text *text);
void txt_append(Text *text, const char *value);
void txt_appendf(Text *text, const char *format, ...);

StatusCode dom_build(const ArgMap *args, Shape *out);
StatusCode dom_merge(const Shape *current, const ArgMap *args, Shape *out);
i64 dom_area(const Shape *shape);

StatusCode reg_add(Registry *registry, const Shape *shape);
StatusCode reg_replace(Registry *registry, const Shape *shape);
StatusCode reg_remove(Registry *registry, const char *id);
const Shape *reg_find(const Registry *registry, const char *id);
int reg_count(const Registry *registry);
StatusCode reg_copy(const Registry *registry, Shape **out, int *count);
StatusCode reg_restore(Registry *registry, const Shape *items, int count);
void reg_free(Registry *registry);

StatusCode jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry, const char *label);
StatusCode jrn_rollback(Journal *journal, Registry *registry, i64 steps, i64 *revision);
void jrn_free(Journal *journal);

StatusCode engine_init(Engine *engine);
void engine_free(Engine *engine);
StatusCode ops_define(Engine *engine, const ArgMap *args, Text *out);
StatusCode ops_update(Engine *engine, const ArgMap *args, Text *out);
StatusCode ops_remove(Engine *engine, const ArgMap *args, Text *out);
StatusCode ops_rollback(Engine *engine, const ArgMap *args, Text *out);

StatusCode srch_filter(const Registry *registry, const ArgMap *args, Text *out);
StatusCode met_report(const Registry *registry, Text *out);
StatusCode cmd_dispatch(Engine *engine, const char *command, const ArgMap *args, Text *out);

#endif
