#ifndef STRATEGIC_COMMON_H
#define STRATEGIC_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_REGIONS 60
#define MAX_FRAMES 128
#define FIELD_MAX 10
#define KEY_LEN 24
#define VAL_LEN 48
#define LINE_LEN 256
#define MAX_LINES 80
#define MAX_GOLD 1000000000LL
#define MAX_TROOPS 100000LL
#define RECRUIT_COST 3

typedef enum {
  ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_RANGE, ST_TYPE,
  ST_VALUE, ST_KEY, ST_MISSING, ST_SYNTAX, ST_DUP, ST_TROOPS, ST_GOLD,
  ST_CAPACITY, ST_OWNED, ST_CMD, ST_NO_INIT, ST_INTERNAL
} StatusCode;

typedef struct {
  int tid;
  char terrain[16];
  int64_t value;
  int64_t defense;
  int owner;
} Territory;

typedef struct {
  int64_t gold;
  int64_t troops;
  int64_t capacity;
  int64_t turn;
  int64_t captured;
} Empire;

typedef struct {
  int count;
  char keys[FIELD_MAX][KEY_LEN];
  char values[FIELD_MAX][VAL_LEN];
} FieldMap;

typedef struct {
  Territory world[MAX_REGIONS];
  int count;
  Empire empire;
} Frame;

typedef struct {
  Territory items[MAX_REGIONS];
  int count;
} Registry;

typedef struct {
  Frame frames[MAX_FRAMES];
  int count;
} Journal;

typedef struct {
  char lines[MAX_LINES][LINE_LEN];
  int count;
} LineBuffer;

typedef struct {
  Registry *reg;
  Journal *log;
  Empire empire;
  bool ready;
} OperationEngine;

void lb_add(LineBuffer *buffer, const char *text);

StatusCode lex_decode(const char *line, char command[KEY_LEN], FieldMap *fields);
const char *lex_get(const FieldMap *fields, const char *key);
StatusCode lex_int(const FieldMap *fields, const char *key, int64_t fallback,
                   int64_t low, int64_t high, int64_t *value);
StatusCode lex_enum(const FieldMap *fields, const char *key, const char *fallback,
                    const char **allowed, int count, char value[16]);

int64_t dom_terrain_bp(const char *terrain);
int64_t dom_power(const Territory *territory);
const char *dom_owner_name(int owner);
int dom_make_world(Territory *world, int regions);
void dom_clone(Territory *target, const Territory *source);
void dom_token(const Territory *territory, char *out, size_t capacity);

void reg_reset(Registry *registry, int regions);
Territory *reg_get(Registry *registry, int tid);
int reg_all(const Registry *registry, Territory *rows);
int reg_owned(const Registry *registry, Territory *rows);
int reg_count(const Registry *registry);
int reg_owned_count(const Registry *registry);
int64_t reg_total_value(const Registry *registry, int owner);
int64_t reg_total_power(const Registry *registry, int owner);
void reg_snapshot(const Registry *registry, Frame *frame);
void reg_restore(Registry *registry, const Frame *frame);

void jrn_clear(Journal *journal);
int jrn_size(const Journal *journal);
void jrn_record(Journal *journal, const Frame *frame);
StatusCode jrn_rewind(Journal *journal, int steps, Frame *out);

StatusCode ops_init(OperationEngine *engine, const FieldMap *fields, LineBuffer *out);
StatusCode ops_march(OperationEngine *engine, const FieldMap *fields, LineBuffer *out);
StatusCode ops_recruit(OperationEngine *engine, const FieldMap *fields, LineBuffer *out);
StatusCode ops_rollback(OperationEngine *engine, const FieldMap *fields, LineBuffer *out);

StatusCode srch_filter(const Registry *registry, const FieldMap *fields,
                       Territory *rows, int *count);
int srch_leaderboard(const Registry *registry, int limit, Territory *rows);
void srch_render(const Territory *rows, int count, LineBuffer *out);

void met_report(const Registry *registry, const Empire *empire, LineBuffer *out);
const char *met_status(StatusCode status);
#endif
