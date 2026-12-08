#ifndef BLOCK_MATCHER_COMMON_H
#define BLOCK_MATCHER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 12
#define LEX_FIELD_MAX 8
#define DOM_MAX_CELLS 81
#define JRN_INITIAL_CAPACITY 4

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NO_GAME,
    ST_GAME_OVER,
    ST_BOUNDS,
    ST_ADJACENCY,
    ST_NO_MATCH,
    ST_UNDO_EMPTY,
    ST_COLOR,
    ST_UNKNOWN,
    ST_MEM
} StatusCode;

typedef struct {
    const char *key;
    const char *value;
} LexField;

typedef struct {
    LexField items[LEX_FIELD_MAX];
    int count;
} LexFields;

int lex_split(char *line, char *tokens[], int max_tokens);
StatusCode lex_decode_fields(char *tokens[], int start, int total,
                             LexFields *fields);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_require(const LexFields *fields, const char *const names[],
                       int count, const char *values[]);
StatusCode lex_no_extra(int total, int start);
const char *lex_status_text(StatusCode code);

typedef enum {
    GS_ACTIVE = 0,
    GS_WON,
    GS_LOST
} GameStatus;

typedef struct {
    int64_t state;
} DomStream;

typedef struct {
    int size;
    int colors;
    int *grid;
    DomStream rng;
} DomBoard;

typedef struct {
    int64_t cleared;
    int64_t gain;
    int64_t combo;
} DomResult;

DomStream dom_stream_make(int64_t seed);
int64_t dom_stream_next(DomStream *stream);
StatusCode dom_board_init(DomBoard *board, int size, int colors, int64_t seed);
StatusCode dom_board_from_state(DomBoard *board, int size, int colors,
                                int64_t stream_state, const int *grid);
void dom_board_free(DomBoard *board);
int dom_index(const DomBoard *board, int row, int col);
void dom_swap(DomBoard *board, int r1, int c1, int r2, int c2);
int dom_find_matches(const DomBoard *board, int *marks, int capacity);
void dom_collapse(DomBoard *board, const int *marks, int count);
StatusCode dom_resolve(DomBoard *board, bool scoring, DomResult *result);
const char *dom_status_text(GameStatus status);

typedef struct {
    int *grid;
    int size;
    int colors;
    int64_t rng_state;
    int64_t moves_left;
    int64_t target;
    int64_t score;
    int64_t cleared;
    int64_t max_combo;
    GameStatus status;
} RegSnapshot;

typedef struct {
    DomBoard board;
    bool has_game;
    int64_t moves_left;
    int64_t target;
    int64_t score;
    int64_t cleared;
    int64_t max_combo;
    GameStatus status;
} Registry;

StatusCode reg_reset(Registry *reg, int size, int colors, int64_t moves,
                     int64_t target, int64_t seed);
void reg_free(Registry *reg);
bool reg_in_bounds(const Registry *reg, int row, int col);
bool reg_adjacent(int r1, int c1, int r2, int c2);
StatusCode reg_adopt(Registry *reg, const DomBoard *replacement);
StatusCode reg_snapshot(const Registry *reg, RegSnapshot *state);
void reg_snapshot_free(RegSnapshot *state);
StatusCode reg_restore(Registry *reg, const RegSnapshot *state);
void reg_color_counts(const Registry *reg, int64_t *counts);
int reg_cells_for_color(const Registry *reg, int color, int *rows, int *cols,
                        int capacity);

typedef struct {
    int64_t turn;
    int r1;
    int c1;
    int r2;
    int c2;
    int64_t gain;
    int64_t combo;
    int64_t score;
} JrnEntry;

typedef struct {
    RegSnapshot *states;
    JrnEntry *entries;
    size_t length;
    size_t capacity;
} JrnLog;

void jrn_init(JrnLog *journal);
void jrn_clear(JrnLog *journal);
StatusCode jrn_push(JrnLog *journal, const RegSnapshot *state,
                    const JrnEntry *entry);
bool jrn_can_undo(const JrnLog *journal);
StatusCode jrn_pop(JrnLog *journal, RegSnapshot *state, JrnEntry *entry);
size_t jrn_count(const JrnLog *journal);
StatusCode jrn_last(const JrnLog *journal, JrnEntry *entry);
JrnEntry jrn_build_entry(int64_t turn, int r1, int c1, int r2, int c2,
                         int64_t gain, int64_t combo, int64_t score);
void jrn_render_last(const JrnEntry *entry, char *out, size_t capacity);

typedef struct {
    int color;
    int64_t count;
} ColorRank;

int srch_select_color(const Registry *reg, int color, int *rows, int *cols,
                      int capacity);
void srch_rank_counts(const int64_t *counts, int count, ColorRank *ranking);
void srch_format_ranking(const ColorRank *ranking, int count, int limit,
                         char *out, size_t capacity);
int64_t srch_percentile(const int64_t *values, int count, int percent);
int64_t srch_median(const int64_t *values, int count);

StatusCode met_report(const Registry *reg, char *out, size_t capacity);

typedef struct {
    Registry registry;
    JrnLog journal;
} OpsEngine;

void ops_init(OpsEngine *engine);
void ops_free(OpsEngine *engine);
StatusCode ops_initialize(OpsEngine *engine, char *tokens[], int total,
                          char *out, size_t capacity);
StatusCode ops_swap(OpsEngine *engine, char *tokens[], int total,
                    char *out, size_t capacity);
StatusCode ops_undo(OpsEngine *engine, char *tokens[], int total,
                    char *out, size_t capacity);
StatusCode ops_filter_color(OpsEngine *engine, char *tokens[], int total,
                            char *out, size_t capacity);
StatusCode ops_history(OpsEngine *engine, char *tokens[], int total,
                       char *out, size_t capacity);

#endif
