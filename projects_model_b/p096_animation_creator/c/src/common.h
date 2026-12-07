#ifndef ANIMATION_COMMON_H
#define ANIMATION_COMMON_H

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

#define MAX_TRACKS 32
#define MAX_KEYS 256
#define MAX_NAME 32
#define MAX_TOKEN 80
#define MAX_TOKENS 24
#define MAX_ARGS 16
#define MAX_HISTORY 128
#define LINE_CAPACITY 1024
#define INPUT_CAPACITY 8192

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_UNKNOWN, ST_MISSING, ST_RANGE, ST_NAME,
    ST_DUPLICATE, ST_NOT_FOUND, ST_EMPTY, ST_ROLLBACK, ST_LIMIT,
    ST_SYNTAX, ST_INTERNAL
} StatusCode;

typedef enum {
    EASE_LINEAR = 0, EASE_IN, EASE_OUT, EASE_IN_OUT
} EasingCode;

typedef struct {
    int64_t frame;
    int64_t value;
    EasingCode easing;
} Keyframe;

typedef struct {
    char name[MAX_NAME + 1];
    int64_t fps;
    int64_t duration;
    int key_count;
    Keyframe keys[MAX_KEYS];
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int count;
} Registry;

typedef struct {
    Registry *snapshots[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Ops;

typedef struct {
    char key[32];
    char value[MAX_TOKEN];
} Arg;

typedef struct {
    Arg items[MAX_ARGS];
    int count;
} Args;

typedef struct {
    char **items;
    int count;
    int capacity;
} Lines;

typedef struct {
    int64_t count;
    int64_t min;
    int64_t max;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t span;
    int64_t score;
} Stats;

const char *lex_status_code(StatusCode code);
const char *lex_to_upper(char *text);
StatusCode lex_tokenize(char *line, char tokens[][MAX_TOKEN], int *count);
StatusCode lex_decode_args(char tokens[][MAX_TOKEN], int token_count, int start,
                           Args *args);
const char *lex_arg_get(const Args *args, const char *key);
StatusCode lex_validate_args(const Args *args, const char *const allowed[],
                             int allowed_count, const char *const required[],
                             int required_count);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high,
                          int64_t *out);
StatusCode lex_decode_name(const char *text, char out[MAX_NAME + 1]);
StatusCode lex_decode_enum(const char *text, const char *const choices[],
                           int choice_count, int *out);

void lines_init(Lines *lines);
bool lines_push(Lines *lines, const char *format, ...);
void lines_free(Lines *lines);

const Keyframe *dom_find_key(const Track *track, int64_t frame);
void dom_sort_keys(Track *track);
const char *dom_easing_name(EasingCode code);
StatusCode dom_build_track(const Args *args, Track *track);
StatusCode dom_build_keyframe(const Args *args, const Track *track,
                              Keyframe *key);

void reg_init(Registry *registry);
Track *reg_find(Registry *registry, const char *name);
const Track *reg_find_const(const Registry *registry, const char *name);
StatusCode reg_add(Registry *registry, const Track *track);
StatusCode reg_add_key(Registry *registry, Track *track, const Keyframe *key);
bool reg_remove_key(Registry *registry, Track *track, int64_t frame);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps);
void jrn_free(Journal *journal);

StatusCode ops_execute(Ops *ops, const char *command, const Args *args,
                       Lines *out);

StatusCode srch_filter(const Registry *registry, const Args *args, Lines *out);

bool met_evaluate(const Track *track, Stats *stats);
StatusCode met_report(const Registry *registry, const Args *args, Lines *out);
StatusCode met_leaderboard(const Registry *registry, const Args *args,
                           Lines *out);

#endif
