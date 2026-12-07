#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>
#include <math.h>

#define MAX_ID 32
#define MAX_CAT 24
#define MAX_KEY 16
#define MAX_VAL 64
#define MAX_FIELDS 12
#define MAX_LINES 256
#define MAX_LINE_LEN 160
#define REG_CAP 512
#define JOURNAL_CAP 64
#define ALERT_THRESHOLD 500000

typedef enum {
  ST_OK = 0,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EMPTY,
  ST_DUP_ID,
  ST_SYNTAX,
  ST_UNKNOWN
} StatusCode;

typedef struct {
  char hid[MAX_ID];
  char cat[MAX_CAT];
  int64_t sent;
  int64_t reads;
  int64_t shares;
} Article;

typedef struct {
  char key[MAX_KEY];
  char val[MAX_VAL];
  bool has_val;
} RawField;

typedef struct {
  RawField items[MAX_FIELDS];
  int n;
} RawList;

typedef struct {
  char key[MAX_KEY];
  char val[MAX_VAL];
} FieldItem;

typedef struct {
  FieldItem items[MAX_FIELDS];
  int n;
} FieldMap;

typedef struct {
  char kind[4];
  char hid[MAX_ID];
  Article before;
  bool has_before;
} JournalEntry;

typedef struct {
  JournalEntry items[JOURNAL_CAP];
  int head;
  int count;
} Journal;

typedef struct {
  Article items[REG_CAP];
  int n;
  int64_t total_registered;
  int64_t total_removed;
} Registry;

typedef struct {
  char lines[MAX_LINES][MAX_LINE_LEN];
  int n;
} Out;

extern const char *const CAT_LIST[6];
extern const int CAT_COUNT;
extern const char *const SENT_OP_LIST[6];
extern const char *const ORDER_LIST[4];

const char *dom_status_code(StatusCode code);
int64_t dom_heat(const Article *a);
void dom_row(const Article *a, char *buf, size_t cap);
bool dom_valid_id(const char *hid);
bool dom_valid_bounds(int64_t sent, int64_t reads, int64_t shares);
bool dom_is_category(const char *cat);
StatusCode dom_build(const char *hid, const char *cat, int64_t sent, int64_t reads,
                     int64_t shares, Article *out);
bool dom_order_known(const char *order);

void out_reset(Out *out);
void out_add(Out *out, const char *fmt, ...);

void lex_trim(const char *raw, char *out, size_t cap);
void lex_lower(const char *src, char *dst, size_t cap);
void lex_tokenize(const char *line, char *verb, size_t vcap, RawList *raw);
StatusCode lex_collect(const RawList *raw, FieldMap *out);
StatusCode lex_int(const char *raw, int64_t *value);
StatusCode lex_bounded(const char *raw, int64_t low, int64_t high, int64_t *value);
StatusCode lex_category(const char *raw, char *out, size_t cap);
StatusCode lex_choice(const char *raw, const char *const *allowed, int count, char *out, size_t cap);
StatusCode lex_require(const FieldMap *fields, const char *const *keys, int count);
const char *fld_get(const FieldMap *map, const char *key);
bool fld_has(const FieldMap *map, const char *key);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
bool reg_add(Registry *reg, const Article *a);
void reg_force_add(Registry *reg, const Article *a);
Article *reg_find(Registry *reg, const char *hid);
const Article *reg_find_const(const Registry *reg, const char *hid);
bool reg_contains(const Registry *reg, const char *hid);
bool reg_remove(Registry *reg, const char *hid);
int reg_collect(const Registry *reg, const char *cat, bool use_filter, Article *out, int cap);
int64_t reg_heat_total(const Article *pool, int n);
int64_t reg_read_total(const Registry *reg);

void jrn_init(Journal *j);
void jrn_record_register(Journal *j, const Article *a);
void jrn_record_update(Journal *j, const Article *a, const Article *before);
void jrn_record_remove(Journal *j, const Article *a);
int jrn_depth(const Journal *j);
bool jrn_pop(Journal *j, JournalEntry *out);
StatusCode jrn_replay_hint(const Journal *j, int64_t n);

void ops_register(Registry *reg, Journal *journal, const FieldMap *fields, Out *out);
void ops_update(Registry *reg, Journal *journal, const FieldMap *fields, Out *out);
void ops_remove(Registry *reg, Journal *journal, const FieldMap *fields, Out *out);
void ops_rollback(Registry *reg, Journal *journal, const FieldMap *fields, Out *out);

void srch_sort(Article *pool, int n, const char *order);
void srch_filter(const Registry *reg, const FieldMap *fields, Out *out);
void srch_leaderboard(const Registry *reg, const FieldMap *fields, Out *out);

void met_report(const Registry *reg, const FieldMap *fields, Out *out);
void met_inspect(const Registry *reg, const FieldMap *fields, Out *out);

#endif
