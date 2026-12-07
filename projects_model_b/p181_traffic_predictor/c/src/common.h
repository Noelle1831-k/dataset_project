#ifndef TRAFFIC_COMMON_H
#define TRAFFIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 24
#define MAX_ARGS 8
#define MAX_SEGMENTS 512
#define MAX_FRAMES 2048
#define LINE_CAP 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    char corridor[MAX_ID + 1];
    int64_t length_m;
    int64_t freeflow_kph;
    int64_t capacity_vph;
    int64_t volume_vph;
    bool closed;
} Segment;

typedef struct {
    int64_t speed;
    int64_t travel;
    int64_t delay;
    int64_t demand;
    const char *level;
    int alert;
} Forecast;

typedef struct {
    bool ok;
    int64_t value;
    const char *error;
} IntResult;

typedef struct {
    bool present;
    char command[32];
    char *args[MAX_ARGS];
    int argc;
} LexedLine;

typedef struct {
    Segment *segments;
    int count;
    int64_t alerts;
} Snapshot;

typedef struct {
    Segment items[MAX_SEGMENTS];
    int count;
} Registry;

typedef struct {
    Snapshot *frames[MAX_FRAMES];
    int depth;
} Journal;

typedef struct {
    bool ok;
    const char *code;
    const char *kind;
    char id[MAX_ID + 1];
    char corridor[MAX_ID + 1];
    char field[16];
    char value_text[16];
    Segment segment;
    Forecast forecast;
    int64_t requested;
    int64_t restored;
} OpResult;

typedef struct {
    char id[MAX_ID + 1];
    int64_t delay;
} FilterRow;

typedef struct {
    FilterRow rows[MAX_SEGMENTS];
    int count;
} FilterResult;

typedef struct {
    char id[MAX_ID + 1];
    int64_t delay;
    const char *level;
} RankRow;

typedef struct {
    RankRow rows[MAX_SEGMENTS];
    int count;
    int64_t total;
} Board;

typedef struct {
    int64_t total;
    int64_t open;
    int64_t closed;
    int64_t alerts;
    int64_t mean_tenths;
    int64_t median;
    int64_t p90;
    int64_t max_delay;
    int64_t congested;
} ReportStats;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t alerts;
} OperationEngine;

bool lex_line(char *line, LexedLine *out);
bool lex_is_token(const char *text);
IntResult lex_parse_int(const char *text);
IntResult lex_parse_bounded(const char *text, int64_t low, int64_t high);
const char *lex_parse_field(const char *text);
const char *lex_parse_status(const char *text);

Segment dom_make_segment(const char *id, const char *corridor,
                         int64_t length_m, int64_t freeflow_kph,
                         int64_t capacity_vph, int64_t volume_vph);
const char *dom_classify(int64_t ratio_bps);
Forecast dom_predict(const Segment *segment, int64_t hour);

bool reg_add(Registry *registry, const Segment *segment);
Segment *reg_lookup(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_open_count(const Registry *registry);
int reg_snapshot(const Registry *registry, Segment *out, int cap);
int reg_open_segments(const Registry *registry, Segment *out, int cap);
int reg_in_corridor(const Registry *registry, const char *corridor,
                    Segment *out, int cap);
void reg_restore(Registry *registry, const Segment *rows, int count);

bool jrn_record_registry(Journal *journal, const Registry *registry,
                         int64_t alerts);
int jrn_depth(const Journal *journal);
int64_t jrn_rollback(Journal *journal, int64_t steps, Snapshot **target);
void jrn_clear(Journal *journal);

void ops_init(OperationEngine *engine);
OpResult ops_register(OperationEngine *engine, char *args[], int argc);
OpResult ops_update(OperationEngine *engine, char *args[], int argc);
OpResult ops_forecast(OperationEngine *engine, const char *id, int64_t hour);
OpResult ops_rollback(OperationEngine *engine, int64_t steps);

void srch_filter(const Registry *registry, const char *corridor,
                 int64_t hour, int64_t max_delay, FilterResult *result);
void srch_leaderboard(const Registry *registry, int64_t hour,
                      int64_t limit, Board *board);

void met_evaluate(const Registry *registry, int64_t hour, int64_t alerts,
                  ReportStats *stats);
void met_format_filter(char *out, size_t cap, const char *corridor,
                       int64_t hour, int64_t max_delay,
                       const FilterResult *result);
void met_format_board_head(char *out, size_t cap, int64_t hour,
                           int64_t limit, const Board *board);
void met_format_rank(char *out, size_t cap, int rank, const RankRow *row);
void met_format_report(char *out, size_t cap, int64_t hour,
                       const ReportStats *stats);

#endif
