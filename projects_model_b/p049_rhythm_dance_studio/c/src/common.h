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

#define MAX_CLASSES 200
#define JOURNAL_DEPTH 256
#define ID_MAX 17
#define LEX_TOKEN_MAX 32
#define LEX_MAX_TOKENS 8

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef enum {
  CMD_NONE = 0, CMD_REGISTER, CMD_UPDATE, CMD_REMOVE, CMD_ROLLBACK,
  CMD_FILTER, CMD_LEADERBOARD, CMD_REPORT, CMD_EXIT
} CommandId;

typedef struct {
  char id[ID_MAX];
  char style[8];
  int64_t level;
  int64_t fee;
  int64_t enrolled;
  int64_t rating;
} DomClass;

typedef struct {
  DomClass *items;
  int count;
  int cap;
} Registry;

typedef struct {
  DomClass *items;
  int count;
} Snapshot;

typedef struct {
  Snapshot *records;
  int count;
  int cap;
} Journal;

typedef struct {
  CommandId cmd;
  int argc;
  char args[4][LEX_TOKEN_MAX];
  const char *error;
} Lexed;

typedef struct {
  int64_t n;
  int64_t enrolled;
  int64_t mean_fee;
  int64_t median_fee;
  int64_t p95_fee;
  int64_t outliers;
  int64_t score_total;
  int64_t hot;
} MetStats;

typedef struct {
  Registry registry;
  Journal journal;
  int64_t version;
} OpsEngine;

void lex_upper(char *text);
int lex_split(const char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens);
const char *lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_valid_id(const char *token);
void lex_decode(char tokens[][LEX_TOKEN_MAX], int count, Lexed *out);

int64_t dom_score(const DomClass *item);
const char *dom_status(const DomClass *item);
void dom_init(DomClass *item, const char *cid, const char *style,
              int64_t level, int64_t fee);
bool dom_style_ok(const char *style);
bool dom_field_ok(const char *field);
bool dom_bounds(const char *field, int64_t *low, int64_t *high);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
int reg_count(const Registry *reg);
DomClass *reg_find(Registry *reg, const char *cid);
bool reg_insert(Registry *reg, const DomClass *item);
bool reg_remove(Registry *reg, const char *cid, DomClass *out);
int reg_ordered(const Registry *reg, DomClass *out, int cap);
int reg_snapshot(const Registry *reg, DomClass *out, int cap);
void reg_restore(Registry *reg, const DomClass *snap, int count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_push(Journal *journal, const DomClass *snap, int count);
bool jrn_rewind(Journal *journal, int64_t steps, DomClass *out, int *out_count);

int srch_filter(const DomClass *items, int count, const char *style,
                int64_t min_level, int64_t max_fee, DomClass *out);
int srch_leaderboard(const DomClass *items, int count, int top, DomClass *out);

void met_analyze(const DomClass *items, int count, MetStats *out);
void met_format_class(const DomClass *item, char *buf, size_t len);
void met_format_rank(int pos, const DomClass *item, char *buf, size_t len);
void met_format_report(const MetStats *stats, char *buf, size_t len);

void ops_init(OpsEngine *engine);
void ops_dispose(OpsEngine *engine);
void ops_register(OpsEngine *engine, const Lexed *in);
void ops_update(OpsEngine *engine, const Lexed *in);
void ops_remove(OpsEngine *engine, const Lexed *in);
void ops_rollback(OpsEngine *engine, const Lexed *in);
void ops_filter(OpsEngine *engine, const Lexed *in);
void ops_leaderboard(OpsEngine *engine, const Lexed *in);
void ops_report(OpsEngine *engine, const Lexed *in);

#endif
