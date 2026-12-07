#ifndef KEY_FINDER_COMMON_H
#define KEY_FINDER_COMMON_H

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

#define MAX_ID 32
#define MAX_NOTES 64
#define MAX_ENTITIES 256
#define MAX_JOURNAL 1024
#define MAX_LINE 4096
#define MAX_FIELDS 8
#define MAX_TOKEN 1024
#define MAX_OUT_LINES 24
#define MAX_OUT_LINE 4096

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_CONFLICT,
    ST_RANGE,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    int notes[MAX_NOTES];
    int note_count;
    bool analyzed;
    int tonic;
    char mode[8];
    int confidence;
    int signature;
} Track;

typedef struct {
    int tonic;
    char mode[8];
    int64_t score;
    int confidence;
    int signature;
    int tonic_hits;
    int unique_degrees;
} Analysis;

typedef struct {
    bool present;
    char command[32];
    char names[MAX_FIELDS][24];
    char values[MAX_FIELDS][512];
    int count;
} LexLine;

typedef struct {
    Track tracks[MAX_ENTITIES];
    int count;
    int64_t revision;
    int64_t total_notes;
} Registry;

typedef struct {
    char kind[16];
    char id[MAX_ID + 1];
    Track prior;
    bool existed;
    int64_t prior_revision;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_LINE];
    int count;
} OutLines;

typedef struct {
    int avg;
    int median;
    int p90;
    int outliers;
} MetricSummary;

const char *lex_status_name(StatusCode status);
StatusCode lex_tokenize(const char *raw, LexLine *line);
StatusCode lex_require(const LexLine *line, const char *r1, const char *r2,
                       const char *o1, const char *o2, const char *o3);
const char *lex_value(const LexLine *line, const char *name);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *text, char *out, size_t cap);
StatusCode lex_mode(const char *text, char *out, size_t cap);
StatusCode lex_tonic(const char *text, int *out);
StatusCode lex_notes(const char *text, int *values, int *count);

StatusCode dom_build_track(const char *id, const int *notes, int count, Track *out);
int dom_signature_index(int tonic, const char *mode);
void dom_signature_text(int index, char *out, size_t cap);
const int *dom_scale(const char *mode);
void dom_key_token(int tonic, const char *mode, char *out, size_t cap);

void reg_init(Registry *reg);
Track *reg_find(Registry *reg, const char *id);
bool reg_contains(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Track *track);
void reg_replace(Registry *reg, const Track *track);
bool reg_drop(Registry *reg, const char *id);
bool reg_update_notes(Registry *reg, const char *id, const int *notes, int count);
int64_t reg_bump_revision(Registry *reg);
int reg_count(const Registry *reg);
int64_t reg_note_total(const Registry *reg);
void reg_set_revision(Registry *reg, int64_t revision);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *kind, const Track *prior,
                      bool existed, int64_t revision, const char *id);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int steps, int64_t *revision);

int srch_filter(const Registry *reg, bool mode_set, const char *mode,
                bool tonic_set, int tonic, int min_confidence,
                const Track *out[], int cap);
int srch_leaderboard(const Registry *reg, int limit, bool mode_set, const char *mode,
                     const Track *out[], int cap);

void met_infer(const int *notes, int count, Analysis *out);
int met_median(const int *values, int count);
int met_percentile(const int *values, int count, int percent);
void met_rollup(const Track *const tracks[], int count, MetricSummary *out);
void met_key_token(int tonic, const char *mode, char *out, size_t cap);

void out_init(OutLines *out);
void out_add(OutLines *out, const char *text);
void out_printf(OutLines *out, const char *format, ...);
StatusCode ops_register(Engine *engine, const char *id, const int *notes, int count, OutLines *out);
StatusCode ops_update(Engine *engine, const char *id, const int *notes, int count, OutLines *out);
StatusCode ops_remove(Engine *engine, const char *id, OutLines *out);
StatusCode ops_analyze(Engine *engine, const char *id, OutLines *out);
StatusCode ops_filter(Engine *engine, bool mode_set, const char *mode,
                      bool tonic_set, int tonic, int min_confidence, OutLines *out);
StatusCode ops_leaderboard(Engine *engine, int limit, bool mode_set, const char *mode,
                           OutLines *out);
StatusCode ops_rollback(Engine *engine, int steps, OutLines *out);

#endif
