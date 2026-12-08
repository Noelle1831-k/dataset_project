#ifndef PALETTE_COMMON_H
#define PALETTE_COMMON_H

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

#define MAX_LINE 1024
#define MAX_TOKENS 16
#define MAX_KEY 24
#define MAX_VALUE 80
#define MAX_ID 16
#define REG_CAP 1024
#define OUT_CAP 20000
#define HISTORY_CAP 1000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_RANGE,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_JOURNAL_DEPTH,
    ST_UNKNOWN_CMD,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Token;

typedef struct {
    char command[MAX_KEY];
    Token tokens[MAX_TOKENS];
    int ntokens;
} Lexed;

typedef struct {
    char id[MAX_ID + 1];
    int hue;
    int sat;
    int light;
    int contrast;
} Color;

typedef struct {
    Color items[REG_CAP];
    int count;
} Registry;

typedef struct {
    Color *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int depth;
    int cap;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    const char *key;
    const char *value;
} ArgPair;

typedef struct {
    ArgPair items[MAX_TOKENS];
    int count;
} Args;

typedef struct {
    int count;
    int mean_sat;
    int median_light;
    int p90_vibrancy;
    int mean_contrast;
    int hue_span;
} Metrics;

const char *status_text(StatusCode code);

StatusCode lex_line(const char *line, Lexed *out);
StatusCode lex_parse_int(const char *text, int64_t *out);
StatusCode lex_range(const char *text, int low, int high, int *out);
StatusCode lex_args(const Lexed *lexed, const char *const *allowed, int nallowed, Args *out);
const char *args_get(const Args *args, const char *key);
StatusCode args_require(const Args *args, const char *const *keys, int nkeys);

StatusCode dom_validate_id(const char *text);
int dom_clamp(int value, int low, int high);
StatusCode dom_make_color(const char *ident, int hue, int sat, int light,
                          int contrast, Color *out);
void dom_adjust_color(const Color *color, int hue_delta, int sat_delta,
                      int light_delta, int contrast_delta, Color *out);
int dom_vibrancy(const Color *color);
bool dom_metric_ok(const char *metric);
int dom_metric_value(const Color *color, const char *metric);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
bool reg_has(const Registry *reg, const char *ident);
Color *reg_find(Registry *reg, const char *ident);
StatusCode reg_add(Registry *reg, const Color *color);
StatusCode reg_update(Registry *reg, const Color *color);
StatusCode reg_remove(Registry *reg, const char *ident);
void reg_copy(const Registry *reg, Color *dest, int *count);
void reg_values(const Registry *reg, Color *dest, int *count);
void reg_restore(Registry *reg, const Color *items, int count);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *reg);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int steps);

StatusCode ops_init(Engine *engine);
StatusCode ops_register(Engine *engine, const Lexed *lexed, char *out, size_t cap);
StatusCode ops_adjust(Engine *engine, const Lexed *lexed, char *out, size_t cap);
StatusCode ops_remove(Engine *engine, const Lexed *lexed, char *out, size_t cap);
StatusCode ops_rollback(Engine *engine, const Lexed *lexed, char *out, size_t cap);

void met_render_ids(char *out, size_t cap, const char *const *ids, int count);
int met_percentile_index(int size, int percent);
void met_rollup(const Color *colors, int count, Metrics *metrics);
void met_report(const Color *colors, int count, char *out, size_t cap);

StatusCode srch_filter(const Color *colors, int count, const Lexed *lexed,
                       char *out, size_t cap);
StatusCode srch_leaderboard(const Color *colors, int count, const Lexed *lexed,
                            char *out, size_t cap);

bool run_session(void);

#endif
