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
#define REG_MAX 512
#define FRAME_MAX 1024
#define FIELD_MAX 8
#define KEY_MAX 32
#define VALUE_MAX 128
#define TEXT_MAX 256
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DOMAIN, ST_SYNTAX, ST_UNKNOWN } StatusCode;
typedef struct { char key[KEY_MAX]; char value[VALUE_MAX]; } Field;
typedef struct { Field fields[FIELD_MAX]; int count; } Fields;
typedef struct { char id[48]; char name[64]; char archetype[16]; int64_t games; int64_t wins; int64_t rate; } Strategy;
typedef struct { Strategy rows[REG_MAX]; int count; } Registry;
typedef struct { Strategy *rows; int count; } Frame;
typedef struct { Frame frames[FRAME_MAX]; int depth; } JournalLog;
typedef struct { Registry *registry; JournalLog *journal; } OpsContext;
const char *st_text(StatusCode code);
int lex_parse_int(const char *text, int64_t *value);
int lex_parse_line(char *line, char *verb, Fields *fields);
int lex_require(const Fields *fields, const char *const *names, int count);
const char *lex_value(const Fields *fields, const char *key);
void text_upper(char *text);
int dom_rate(int64_t games, int64_t wins, int64_t *rate);
int dom_normalize(const char *text, char *out);
int dom_make(const char *id, const char *name, const char *archetype, int64_t games,
             int64_t wins, Strategy *out);
int dom_delta(int64_t games, int64_t wins, int64_t dg, int64_t dw, int64_t *ng, int64_t *nw);
void dom_row(const Strategy *item, char *out, size_t size);
void reg_init(Registry *reg);
const Strategy *reg_get(const Registry *reg, const char *id);
int reg_put(Registry *reg, const Strategy *item);
int reg_del(Registry *reg, const char *id);
int reg_copy(const Registry *reg, Strategy *out);
int reg_restore(Registry *reg, const Strategy *rows, int count);
int jrn_record(JournalLog *journal, const Registry *reg);
int jrn_rollback(JournalLog *journal, Registry *reg, int64_t steps, int64_t *actual);
void jrn_clear(JournalLog *journal);
int ops_register(OpsContext *ctx, const Fields *fields, char *out, size_t size);
int ops_update(OpsContext *ctx, const Fields *fields, char *out, size_t size);
int ops_remove(OpsContext *ctx, const Fields *fields, char *out, size_t size);
int ops_rollback(OpsContext *ctx, const Fields *fields, char *out, size_t size);
int ops_detail(OpsContext *ctx, const Fields *fields, char *out, size_t size);
int srch_rank(const Strategy *items, int count, Strategy *out);
int srch_filter(const Strategy *items, int count, const char *archetype, Strategy *out);
int srch_top(const Strategy *items, int count, int64_t k, Strategy *out);
void srch_row(const Strategy *item, char *out, size_t size);
int64_t met_percentile(const Strategy *items, int count, int64_t numerator, int64_t denominator);
void met_report(const Strategy *items, int count, char *out, size_t size);
#endif
