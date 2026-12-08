#ifndef COMMON_H
#define COMMON_H

/* Shared declarations for the photo filter organizer engine. */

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

#define MAX_FILTERS 512
#define MAX_JOURNAL 1024
#define MAX_TAGS 8
#define TAG_LEN 25
#define ID_LEN 65
#define TEXT_LEN 97
#define STYLE_LEN 16
#define STYLE_COUNT 5

#define MAX_FIELDS 8
#define FIELD_KEY_LEN 24
#define FIELD_VAL_LEN 160

#define MAX_LINES 640
#define LINE_LEN 160

#define MAX_WORDS 16
#define WORD_LEN 200

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

/* Static string literal describing a protocol error, e.g. "BAD_SYNTAX". */
typedef const char *Err;

typedef struct {
  char id[ID_LEN];
  char name[TEXT_LEN];
  char category[TEXT_LEN];
  char style[STYLE_LEN];
  int64_t rating;
  int64_t uses;
  int tag_count;
  char tags[MAX_TAGS][TAG_LEN];
} Filter;

typedef struct {
  int count;
  char keys[MAX_FIELDS][FIELD_KEY_LEN];
  char values[MAX_FIELDS][FIELD_VAL_LEN];
} Fields;

typedef struct {
  int count;
  char rows[MAX_LINES][LINE_LEN];
} Out;

typedef struct {
  Filter items[MAX_FILTERS];
  int count;
  int64_t registrations;
  int64_t updates;
  int64_t removals;
} Registry;

typedef struct {
  char id[ID_LEN];
  bool had;
  Filter previous;
} JournalEntry;

typedef struct {
  int count;
  JournalEntry entries[MAX_JOURNAL];
} Journal;

extern const char *const STYLE_NAMES[STYLE_COUNT];

/* lexer.c */
bool fld_has(const Fields *fields, const char *key);
const char *fld_get(const Fields *fields, const char *key, const char *fallback);
StatusCode lex_split(const char *raw, char words[][WORD_LEN], int *count, Err *err);
StatusCode lex_parse(const char *raw, char *verb, size_t verb_len, Fields *fields,
                     Err *err);
StatusCode lex_int(const char *raw, int64_t lo, int64_t hi, int64_t *out, Err *err);
StatusCode lex_text(const char *raw, bool allow_dash, char *out, size_t out_len,
                    Err *err);
StatusCode lex_style(const char *raw, char *out, size_t out_len, Err *err);
StatusCode lex_tags(const char *raw, char tags[][TAG_LEN], int *count, Err *err);

/* domain.c */
StatusCode dom_rating(const char *raw, int64_t *out, Err *err);
StatusCode dom_uses(const char *raw, int64_t *out, Err *err);
int dom_style_index(const char *style);
void dom_clone(const Filter *src, Filter *dst);
StatusCode dom_build(const Fields *fields, Filter *out, Err *err);

/* registry.c */
void reg_init(Registry *reg);
int reg_size(const Registry *reg);
int reg_find(const Registry *reg, const char *id);
Filter *reg_at(Registry *reg, int index);
StatusCode reg_insert(Registry *reg, const Filter *record, Err *err);
bool reg_remove(Registry *reg, const char *id);
void reg_restore(Registry *reg, const char *id, const Filter *previous);
int reg_category_counts(const Registry *reg, char names[][TEXT_LEN],
                        int64_t *counts, int cap);
int reg_style_counts(const Registry *reg, char names[][STYLE_LEN],
                     int64_t *counts, int cap);

/* journal.c */
void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record(Journal *journal, const char *id, const Filter *previous);
int jrn_replay(Journal *journal, Registry *registry, int64_t steps);

/* ops.c */
StatusCode ops_register(Registry *reg, Journal *journal, const Fields *fields,
                        Out *out, Err *err);
StatusCode ops_update(Registry *reg, Journal *journal, const Fields *fields,
                      Out *out, Err *err);
StatusCode ops_remove(Registry *reg, Journal *journal, const Fields *fields,
                      Out *out, Err *err);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Fields *fields,
                        Out *out, Err *err);
StatusCode ops_alerts(const Registry *reg, Out *out);

/* search.c */
StatusCode srch_filter(Registry *reg, const Fields *fields, Out *out, Err *err);
StatusCode srch_leaderboard(Registry *reg, const Fields *fields, Out *out,
                            Err *err);

/* metrics.c */
void out_init(Out *out);
void out_add(Out *out, const char *fmt, ...);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t numerator,
                       int64_t denominator);
StatusCode met_report(const Registry *reg, Out *out);
StatusCode met_inspect(const Filter *record, Out *out);

/* main.c helpers shared with the router */
StatusCode main_dispatch(Registry *reg, Journal *journal, const char *verb,
                         const Fields *fields, Out *out, Err *err);

#endif /* COMMON_H */
