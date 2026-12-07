#ifndef TILE_PLACER_COMMON_H
#define TILE_PLACER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ROWS 12
#define MAX_COLS 12
#define MAX_PLAYERS 6
#define MIN_SIDE 2
#define MAX_SIDE 12
#define MAX_TARGET 1000
#define MAX_FIELDS 8
#define KEY_LEN 16
#define VALUE_LEN 32
#define MAX_LINE 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    int player;
    int tile;
    int row;
    int col;
    int64_t points;
} Placement;

typedef struct {
    int pid;
    int64_t score;
    int placements;
    int64_t best;
    int tile_counts[5];
} PlayerState;

typedef struct {
    bool occupied;
    Placement placement;
} Cell;

typedef struct {
    bool initialized;
    int rows;
    int cols;
    int player_count;
    int64_t target;
    int turn;
    Cell board[MAX_ROWS][MAX_COLS];
    PlayerState players[MAX_PLAYERS];
    int64_t tile_counts[5];
    int64_t placements;
    int64_t removals;
    int64_t rollbacks;
} Registry;

typedef Registry Snapshot;

typedef struct {
    char action[16];
    char detail[48];
    Snapshot before;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} JournalLog;

typedef struct {
    char command[16];
    char keys[MAX_FIELDS][KEY_LEN];
    char values[MAX_FIELDS][VALUE_LEN];
    int count;
} ParsedLine;

typedef struct {
    Placement placement;
    int64_t score;
    int turn;
    int filled;
} PlaceResult;

typedef struct {
    Placement placement;
    int64_t score;
    int filled;
} RemoveResult;

/* lexer.c */
const char *lex_parse_line(const char *line, ParsedLine *out);
const char *lex_has(const ParsedLine *line, const char *key);
const char *lex_find(const ParsedLine *line, const char *key, const char **value);
const char *lex_decode_int(const ParsedLine *line, const char *key, bool required,
                           int64_t fallback, int64_t *out);
const char *lex_allow_only(const ParsedLine *line, const char *const *allowed, int count);
const char *lex_require_keys(const ParsedLine *line, const char *const *required, int count);
const char *lex_in_range(int64_t value, int64_t low, int64_t high);

/* domain.c */
extern const char *const DOM_TILES[5];
int dom_tile_index(const char *name);
const char *dom_normalize_tile(const char *raw, int *index);
int64_t dom_base_points(int index);
void dom_tile_text(const int counts[5], char *buffer, size_t size);
int64_t dom_adjacency_points(int tile, const Placement *items, int count);
int64_t dom_pattern_points(int horizontal, int vertical);
int64_t dom_placement_points(int tile, const Placement *items, int count,
                             int horizontal, int vertical);

/* registry.c */
void reg_init(Registry *reg, int rows, int cols, int players, int64_t target);
void reg_ensure(const Registry *reg, const char **error);
int reg_filled(const Registry *reg);
PlayerState *reg_player(Registry *reg, int pid);
Cell *reg_cell(Registry *reg, int row, int col);
int reg_adjacent(Registry *reg, int row, int col, Placement *out, int cap);
int reg_run_length(Registry *reg, int row, int col, int dr, int dc, int tile);
void reg_add_placement(Registry *reg, const Placement *placement);
Placement reg_drop_placement(Registry *reg, int row, int col);
void reg_snapshot(const Registry *reg, Snapshot *image);
void reg_restore(Registry *reg, const Snapshot *image);
int64_t reg_tile_count(const Registry *reg, int index);

/* journal.c */
bool jrn_init(JournalLog *journal);
void jrn_destroy(JournalLog *journal);
bool jrn_record(JournalLog *journal, const Registry *reg, const char *action,
                const char *detail);
int jrn_count(const JournalLog *journal);
const char *jrn_rollback(JournalLog *journal, Registry *reg, int64_t steps,
                         int64_t *done);
void jrn_clear(JournalLog *journal);
const char *jrn_last_action(const JournalLog *journal);

/* ops.c */
const char *ops_place(Registry *reg, JournalLog *journal, const ParsedLine *line,
                      PlaceResult *result);
const char *ops_remove(Registry *reg, JournalLog *journal, const ParsedLine *line,
                       RemoveResult *result);
const char *ops_rollback(Registry *reg, JournalLog *journal, const ParsedLine *line,
                         int64_t *steps, int64_t *entries);

/* search.c */
int srch_ranking(const Registry *reg, int order[], int cap);
int srch_occupied(const Registry *reg, Placement out[], int cap);
bool srch_render_cell(const Placement *placement, char *buffer, size_t size);
int srch_cells_for_player(const Registry *reg, int pid, Placement out[], int cap);

/* metrics.c */
int64_t met_median(int64_t values[], int count);
void met_player_tiles(const Registry *reg, int pid, char *buffer, size_t size);
void met_format_board(const Registry *reg, char *buffer, size_t size);
void met_format_metrics(const Registry *reg, char *buffer, size_t size);
void met_format_player(const Registry *reg, int pid, char *buffer, size_t size);

#endif
