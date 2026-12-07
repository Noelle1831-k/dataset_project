#ifndef MUSIC_COMMON_H
#define MUSIC_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 32
#define MAX_LOOPS 64
#define MAX_STEPS 64
#define MAX_TOKENS 16
#define MAX_KEY 24
#define MAX_VALUE 48
#define JOURNAL_LIMIT 512

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_RANGE, ST_TYPE, ST_SYNTAX,
    ST_DUPLICATE, ST_HISTORY, ST_UNKNOWN, ST_INTERNAL
} StatusCode;

typedef enum { INST_DRUM = 0, INST_BASS, INST_SYNTH, INST_PAD } Instrument;

typedef struct {
    char id[MAX_ID];
    int instrument;
    int tempo;
    int steps;
    int notes[MAX_STEPS];
    int vels[MAX_STEPS];
} Loop;

typedef struct {
    char command[24];
    char keys[MAX_TOKENS][MAX_KEY];
    char vals[MAX_TOKENS][MAX_VALUE];
    int count;
} Parsed;

typedef struct {
    Loop loops[MAX_LOOPS];
    int count;
    Loop history[JOURNAL_LIMIT][MAX_LOOPS];
    int history_counts[JOURNAL_LIMIT];
    int history_count;
} Context;

StatusCode lex_parse(const char *line, Parsed *out);
const char *lex_get(const Parsed *parsed, const char *key);
StatusCode lex_check(const Parsed *parsed, const char *const required[], int nreq,
                     const char *const optional[], int nopt);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
const char *status_name(StatusCode code);

StatusCode dom_instrument(const char *raw, int *instrument);
const char *dom_name(int instrument);
bool dom_valid_tempo(int64_t tempo);
bool dom_valid_steps(int64_t steps);
StatusCode dom_build(const char *id, const char *instrument, int64_t tempo,
                     int64_t steps, Loop *out);
int dom_hits(const Loop *loop);
int64_t dom_density(const Loop *loop);
int64_t dom_energy(const Loop *loop);
void dom_resize(Loop *loop, int tempo, int steps);

Loop *reg_find(Context *context, const char *id);
bool reg_add(Context *context, const Loop *loop);
int reg_all(Context *context, Loop *out[], int capacity);
void reg_restore(Context *context, const Loop *snapshot, int count);

StatusCode ops_define(Context *context, const char *id, const char *instrument,
                      int64_t tempo, int64_t steps);
StatusCode ops_place(Context *context, const char *id, int64_t step,
                     int64_t note, int64_t vel);
StatusCode ops_clear(Context *context, const char *id, int64_t step);
StatusCode ops_update(Context *context, const char *id, bool has_tempo,
                      int64_t tempo, bool has_steps, int64_t steps);

void jrn_record(Context *context);
StatusCode jrn_rollback(Context *context, int64_t count);

int srch_select(Context *context, const char *instrument, int64_t tempo_min,
                int64_t tempo_max, const char *mode, int64_t top,
                Loop *out[], int capacity);
StatusCode srch_filter(Context *context, const char *instrument, int64_t tempo_min,
                       int64_t tempo_max, const char *mode, int64_t top);

void met_print_filter(Loop *const loops[], int count);
void met_detail(const Loop *loop);
void met_aggregate(Context *context);
#endif
