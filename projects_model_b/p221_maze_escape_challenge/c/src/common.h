#ifndef MAZE_COMMON_H
#define MAZE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_RUNS 1024
#define MAX_HISTORY 8192
#define MAX_FIELDS 8
#define LINE_CAP 1024

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_UNKNOWN,
    ST_NOT_FOUND,
    ST_BOUNDS,
    ST_WALL,
    ST_EMPTY,
    ST_STATE
} StatusCode;

typedef enum {
    TILE_WALL = 1,
    TILE_FLOOR = 2,
    TILE_TRAP = 3,
    TILE_EXIT = 4
} TileCode;

typedef struct {
    char command[16];
    int field_count;
    char keys[MAX_FIELDS][24];
    char values[MAX_FIELDS][64];
} Parsed;

typedef struct {
    int run_id;
    int level;
    int height;
    int width;
    int budget;
    int pos_r;
    int pos_c;
    int energy;
    int steps;
    int traps;
    char status[12];
} Run;

typedef struct {
    int pos_r;
    int pos_c;
    int energy;
    int steps;
    int traps;
    char status[12];
} Saved;

typedef struct {
    Run runs[MAX_RUNS];
    int count;
    int next_id;
} Registry;

typedef struct {
    int run_id;
    int active;
    Saved saved;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    int64_t value;
    const Run *run;
} Ranked;

const char *status_message(StatusCode code);
bool lex_parse_line(const char *line, Parsed *parsed, StatusCode *error);
const char *lex_field(const Parsed *parsed, const char *key);
bool lex_has_key(const Parsed *parsed, const char *key);
StatusCode lex_require_keys(const Parsed *parsed, const char *const *required,
                            int required_count, const char *const *optional,
                            int optional_count);
StatusCode lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_cell(const char *value, int height, int width, int *row, int *col);
StatusCode lex_direction(const char *value, char *out);

int dom_level_height(int level);
int dom_level_width(int level);
void dom_create_run(Run *run, int run_id, int level, int budget);
bool dom_in_bounds(const Run *run, int row, int col);
const char *dom_tile_type(const Run *run, int row, int col);
void dom_snapshot(const Run *run, Saved *saved);
void dom_restore(Run *run, const Saved *saved);

void reg_init(Registry *registry);
Run *reg_create(Registry *registry, int level, int budget);
Run *reg_find(Registry *registry, int run_id);
void reg_status_counts(const Registry *registry, int *active, int *escaped, int *exhausted);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, int run_id, const Saved *saved);
int jrn_depth(const Journal *journal, int run_id);
bool jrn_can_revert(const Journal *journal, int run_id, int count);
int jrn_revert(Journal *journal, int run_id, int count, Saved *out, int cap);

int64_t met_score_run(const Run *run);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
int met_outliers(const int64_t *values, int count, int64_t median_steps);
void met_format_ranking(char *out, size_t cap, const Ranked *ranked, int count);

int srch_rank(const Run *const *runs, int count, int limit, Ranked *out);
int srch_by_status(const Run *const *runs, int count, const char *status, Ranked *out);
int srch_scan_range(const Run *const *runs, int count, int low, int high, Ranked *out);

StatusCode ops_init(Registry *registry, Journal *journal, int level, int budget,
                    char *out, size_t cap);
StatusCode ops_move(Registry *registry, Journal *journal, int run_id,
                    const char *direction, char *out, size_t cap);
StatusCode ops_undo(Registry *registry, Journal *journal, int run_id, int count,
                    char *out, size_t cap);
StatusCode ops_inspect(Registry *registry, int run_id, int row, int col, bool has_cell,
                       char *out, size_t cap);
StatusCode ops_score(Registry *registry, int run_id, char *out, size_t cap);
StatusCode ops_stats(Registry *registry, char *out, size_t cap);

#endif
