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

#define MAX_TRACKS 128
#define MAX_ID 24
#define MAX_STYLE 8
#define MAX_ARGS 8
#define MAX_TOKENS 20
#define MAX_VALUE 64
#define OUTPUT_CAP 8192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char keys[MAX_ARGS][MAX_VALUE];
    char values[MAX_ARGS][MAX_VALUE];
    int count;
} Args;

typedef struct {
    char id[MAX_ID];
    char style[MAX_STYLE];
    int bars;
    int64_t *values;
} Track;

typedef struct {
    Track items[MAX_TRACKS];
    int len;
} Registry;

typedef struct {
    int bar;
    int64_t old_value;
} Undo;

typedef struct {
    char id[MAX_ID];
    Undo *items;
    int len;
    int cap;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_TRACKS];
    int len;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} OperationEngine;

typedef struct {
    int n;
    int64_t min_value;
    int64_t max_value;
    int64_t mean_x100;
    int64_t median_x2;
    int64_t variance_x100;
    int64_t peak;
} Stats;

bool lex_is_track_id(const char *value);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out,
                   StatusCode *status);
int lex_split(char *line, char **tokens, int capacity);
bool lex_decode(char **tokens, int count, const char *const *allowed, int allowed_count,
                const char *const *required, int required_count, Args *out,
                StatusCode *status);
const char *lex_arg(const Args *args, const char *key);

bool dom_valid_style(const char *style);
bool dom_create_track(const char *id, int64_t base_bpm, int bars, const char *style,
                      Track *out);
void dom_free_track(Track *track);

void reg_init(Registry *reg);
Track *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Track *track);
void reg_free(Registry *reg);

void jrn_init(Journal *jrn);
JournalEntry *jrn_find(Journal *jrn, const char *id, bool create);
void jrn_record(Journal *jrn, const char *id, int bar, int64_t old_value);
bool jrn_has_undo(Journal *jrn, const char *id);
bool jrn_pop(Journal *jrn, const char *id, int *bar, int64_t *old_value);
void jrn_clear(Journal *jrn, const char *id);
void jrn_free(Journal *jrn);

bool ops_load(OperationEngine *engine, const Args *args, char *output, size_t cap,
              StatusCode *status);
bool ops_set(OperationEngine *engine, const Args *args, char *output, size_t cap,
             StatusCode *status);
bool ops_rollback(OperationEngine *engine, const Args *args, char *output, size_t cap,
                  StatusCode *status);

void met_compute(const Track *track, Stats *stats);
void met_format_report(const Track *track, const Stats *stats, char *output, size_t cap);
void met_render_spark(const Track *track, const char *mode, int width,
                      char *output, size_t cap);

void srch_filter(Registry *reg, int64_t minimum, int64_t maximum, const char *style,
                 char *output, size_t cap);
void srch_leaderboard(Registry *reg, const char *metric, int64_t limit,
                      char *output, size_t cap);

#endif
