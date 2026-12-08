#ifndef SLIDE_MAZE_COMMON_H
#define SLIDE_MAZE_COMMON_H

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

#define LEX_MAX_OPTS 8
#define LEX_KEY_CAP 16
#define LEX_VALUE_CAP 96
#define DOM_MAX_CELLS 144
#define DOM_MAX_FEATURES 144
#define REG_MAX_LEVELS 128
#define REG_MAX_RECORDS 512
#define JRN_CAPACITY 64
#define OUT_MAX_LINES 32
#define OUT_LINE_CAP 220

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DOMAIN,
    ST_STATE,
    ST_BLOCKED
} StatusCode;

typedef enum {
    DOM_ACTIVE = 0,
    DOM_CLEARED,
    DOM_TRAPPED
} DomStatus;

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    char key[LEX_KEY_CAP];
    char value[LEX_VALUE_CAP];
} Option;

typedef struct {
    char id[17];
    int w;
    int h;
    Coord start;
    Coord exit;
    Coord walls[DOM_MAX_FEATURES];
    int nwalls;
    Coord traps[DOM_MAX_FEATURES];
    int ntraps;
    Coord stars[DOM_MAX_FEATURES];
    int nstars;
} Level;

typedef struct {
    Level level;
    int run_id;
    Coord pos;
    DomStatus status;
    int64_t ticks;
    int64_t moves;
    unsigned char collected[DOM_MAX_CELLS];
    bool finalized;
} RunState;

typedef struct {
    Coord pos;
    DomStatus status;
    int64_t ticks;
    int64_t moves;
    unsigned char collected[DOM_MAX_CELLS];
    bool finalized;
} Snapshot;

typedef struct {
    Snapshot entries[JRN_CAPACITY];
    int count;
} Journal;

typedef struct {
    int run;
    char id[17];
    int64_t score;
    int64_t ticks;
    int64_t moves;
    int64_t stars;
} Record;

typedef struct {
    char level_ids[REG_MAX_LEVELS][17];
    int nlevels;
    RunState current;
    bool has_current;
    int next_run;
    Record records[REG_MAX_RECORDS];
    int nrecords;
    int64_t starts;
    int64_t abandoned;
    int64_t clears;
    int64_t traps;
} Registry;

typedef struct {
    int64_t score;
    int64_t base;
    int64_t efficiency;
    int64_t completion;
    int64_t penalty;
} ScoreParts;

typedef struct {
    char text[OUT_MAX_LINES][OUT_LINE_CAP];
    int count;
} LineBuf;

typedef struct {
    Registry registry;
    Journal journal;
    LineBuf out;
    bool stop;
} Engine;

StatusCode lex_tokenize(const char *raw, char *command, size_t cap,
                        Option *options, int *count);
StatusCode lex_require_keys(const Option *options, int count,
                            const char *const *required, int nrequired,
                            const char *const *allowed, int nallowed);
StatusCode lex_parse_uint(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_coord(const char *text, Coord *out);
StatusCode lex_parse_coord_list(const char *text, Coord *out, int max, int *count);
const char *lex_get(const Option *options, int count, const char *key);

StatusCode dom_build_level(const char *id, int w, int h, Coord start, Coord exit,
                           const Coord *walls, int nwalls, const Coord *traps,
                           int ntraps, const Coord *stars, int nstars, Level *out);
bool dom_inside(const Level *level, Coord p);
bool dom_has_cell(const Coord *cells, int count, Coord p);
int dom_star_count(const Level *level);
int dom_cell_index(const Level *level, Coord p);
void dom_new_run(const Level *level, int run_id, RunState *out);
void dom_capture(const RunState *run, Snapshot *out);
void dom_restore(RunState *run, const Snapshot *snap);
const char *dom_status_text(DomStatus status);

void reg_init(Registry *reg);
RunState *reg_start(Registry *reg, const Level *level);
RunState *reg_current(Registry *reg);
bool reg_level_known(const Registry *reg, const char *level_id);
void reg_finalize(Registry *reg, RunState *run, int64_t score);
void reg_revoke(Registry *reg, int run_id);
int reg_record_count(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_reset(Journal *journal);
void jrn_record(Journal *journal, const RunState *run);
int jrn_size(const Journal *journal);
int jrn_undo(Journal *journal, RunState *run, int requested);

StatusCode ops_execute(Engine *engine, const char *command,
                       const Option *options, int count);

bool srch_passes(const Record *row, int64_t minimum, int64_t maximum);
int srch_filter_rank(const Record *records, int count, int top,
                     int64_t minimum, int64_t maximum, Record *out);
int srch_scan_levels(const Level *levels, int count, int minimum_stars,
                     char *ids, int cap);

ScoreParts met_score_parts(const RunState *run);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
void met_format_row(int rank, const Record *row, char *buf, size_t cap);
void lines_clear(LineBuf *buf);
void lines_add(LineBuf *buf, const char *fmt, ...);

#endif
