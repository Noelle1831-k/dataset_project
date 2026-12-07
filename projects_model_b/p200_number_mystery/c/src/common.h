#ifndef NUMBER_MYSTERY_COMMON_H
#define NUMBER_MYSTERY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_LINE 1024
#define MAX_TOKENS 9
#define MAX_PARAMS 9
#define MAX_CMD 64
#define MAX_KEY 64
#define MAX_VALUE 128
#define MAX_ENTRIES 256
#define MAX_RECORDS 256

typedef enum {
  ST_OK = 0,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EMPTY,
  ST_SYNTAX,
  ST_BOUNDS,
  ST_STATE,
  ST_FULL
} StatusCode;

typedef struct {
  int64_t ident;
  int64_t value;
} Entry;

typedef struct {
  char command[MAX_CMD];
  int count;
  char keys[MAX_PARAMS][MAX_KEY];
  char values[MAX_PARAMS][MAX_VALUE];
} ParsedLine;

typedef struct {
  Entry entries[MAX_ENTRIES];
  int count;
  int64_t next_id;
  int64_t passes;
  char action[8];
} Snapshot;

typedef struct {
  Entry entries[MAX_ENTRIES];
  int lookup[MAX_ENTRIES + 1];
  int count;
  int64_t next_id;
} Registry;

typedef struct {
  Snapshot records[MAX_RECORDS];
  int count;
} Journal;

typedef struct {
  Registry registry;
  Journal journal;
  bool initialized;
  int64_t level;
  char mode[8];
  int64_t target;
  int64_t passes;
  int64_t revision;
} Engine;

typedef struct {
  int64_t n;
  int64_t passes;
  int64_t count;
  int64_t matched;
  int64_t sum;
} StepReport;

typedef struct {
  int64_t n;
  int64_t count;
  int64_t passes;
  int64_t revision;
} UndoReport;

typedef struct {
  Entry entries[MAX_ENTRIES];
  int count;
  int64_t sum;
  int64_t top;
} SearchResult;

typedef struct {
  int64_t count;
  int64_t sum;
  int64_t minimum;
  int64_t maximum;
  int64_t mean;
  int64_t median;
  int64_t p25;
  int64_t p75;
  int64_t outliers;
  int64_t matched;
} Stats;

const char *st_code(StatusCode status);
int64_t dom_target(int64_t level);
int dom_mode(const char *text, char out[8]);
int64_t dom_apply_rule(int64_t value, int64_t level, const char *mode);
int64_t dom_floor_div(int64_t numerator, int64_t denominator);

StatusCode lex_parse_line(const char *text, bool *blank, ParsedLine *out);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_require_params(const ParsedLine *line, const char *allowed[], int allowed_count,
                              const char *required[], int required_count);
StatusCode lex_text_param(const ParsedLine *line, const char *key, const char *choices[],
                          int choice_count, const char *fallback, char out[8]);
StatusCode lex_optional_int(const ParsedLine *line, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out);

void reg_clear(Registry *reg);
Entry *reg_add(Registry *reg, int64_t value);
Entry *reg_find(Registry *reg, int64_t ident);
int64_t reg_total(const Registry *reg);
int64_t reg_value_count(const Registry *reg, int64_t wanted);
void reg_snapshot(const Registry *reg, int64_t passes, const char *action, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);
int reg_values(const Registry *reg, int64_t *values, int capacity);

void jrn_clear(Journal *journal);
void jrn_push(Journal *journal, const Snapshot *snapshot);
bool jrn_pop(Journal *journal, Snapshot *out);
int jrn_count(const Journal *journal);

StatusCode ops_init(Engine *engine, int64_t level, const char *mode);
StatusCode ops_add(Engine *engine, int64_t value, Entry *created);
StatusCode ops_step(Engine *engine, int64_t n, StepReport *report);
StatusCode ops_undo(Engine *engine, int64_t n, UndoReport *report);
bool ops_alert(const Engine *engine, int64_t matched, int64_t count);

bool srch_matches(const Entry *entry, int64_t minimum, int64_t maximum, const char *parity);
void srch_filter(const Registry *reg, int64_t minimum, int64_t maximum, const char *parity,
                 const char *order, int64_t top, SearchResult *out);

void met_calculate(const int64_t *values, int count, int64_t target, Stats *out);
void met_format_entry(const Entry *entry, char *buffer, size_t size);
void met_format_filter(int64_t count, int64_t sum, int64_t top, char *buffer, size_t size);
void met_format_report(const Stats *stats, int64_t target, int64_t passes,
                       int64_t revision, bool alert, char *buffer, size_t size);

#endif
