#ifndef MUSIC_BLENDR_COMMON_H
#define MUSIC_BLENDR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_LEN 17
#define CMD_LEN 16
#define KEY_LEN 12
#define VAL_LEN 32
#define MAX_ARGS 5
#define MAX_TRACKS 256
#define MAX_HISTORY 100

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char id[ID_LEN];
    int64_t bpm;
    int64_t gain;
    int64_t beats;
} Track;

typedef struct {
    char command[CMD_LEN];
    char keys[MAX_ARGS][KEY_LEN];
    char vals[MAX_ARGS][VAL_LEN];
    int count;
    bool stop;
    StatusCode status;
} ParsedLine;

typedef struct {
    Track items[MAX_TRACKS];
    int count;
} Registry;

typedef struct {
    Registry states[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    int position;
    Track track;
    int64_t value;
} RankRow;

int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_energy(const Track *track);
Track dom_make_track(const char *id, int64_t bpm, int64_t gain, int64_t beats);
Track dom_blend_track(const char *id, const Track *left, const Track *right,
                      int64_t fade, int64_t shift);

bool lex_parse_line(const char *text, ParsedLine *out);
const char *lex_arg(const ParsedLine *line, const char *key);
bool lex_valid_id(const char *value);
bool lex_parse_int(const char *text, int64_t *out);
bool lex_int_arg(const ParsedLine *line, const char *key, int64_t low,
                 int64_t high, int64_t *out);

void reg_init(Registry *registry);
bool reg_contains(const Registry *registry, const char *id);
Track *reg_find(Registry *registry, const char *id);
bool reg_put(Registry *registry, const Track *track);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_checkpoint(Journal *journal, const Registry *registry);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

const char *met_status_name(StatusCode status);
int64_t met_metric_value(const Track *track, const char *metric);
void met_print_track(const Track *track);
void met_print_action(const char *action, const Track *track);
void met_print_rank(const RankRow *row);
void met_print_summary(const Registry *registry);

int srch_rank(const Track *tracks, int count, const char *metric, int limit,
              RankRow *rows, int capacity);
int srch_select_energy(const Track *tracks, int count, int64_t minimum,
                       Track *selected, int capacity);

void ops_load(OperationEngine *engine, const ParsedLine *line);
void ops_update(OperationEngine *engine, const ParsedLine *line);
void ops_remove(OperationEngine *engine, const ParsedLine *line);
void ops_blend(OperationEngine *engine, const ParsedLine *line);
void ops_rollback(OperationEngine *engine, const ParsedLine *line);
void ops_inspect(OperationEngine *engine, const ParsedLine *line);
void ops_leaderboard(OperationEngine *engine, const ParsedLine *line);

#endif
