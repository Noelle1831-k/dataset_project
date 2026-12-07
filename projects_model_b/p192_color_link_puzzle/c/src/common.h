#ifndef COLOR_LINK_COMMON_H
#define COLOR_LINK_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_DIM 8
#define MAX_PAIRS 8
#define MAX_LINKS 128
#define MAX_JOURNAL 128
#define MAX_LINE 1024
#define KEY_SIZE 16
#define VALUE_SIZE 64
#define ID_SIZE 8

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_BOUNDS,
    ST_STATE,
    ST_COLOR,
    ST_ADJ,
    ST_LIMIT,
    ST_EMPTY,
    ST_NOT_FOUND
} StatusCode;

typedef struct {
    char key[KEY_SIZE];
    char value[VALUE_SIZE];
} Pair;

typedef struct {
    char command[16];
    Pair pairs[MAX_PAIRS];
    int pair_count;
} Parsed;

typedef struct {
    int rows;
    int cols;
    int level;
    int colors;
    int prev_color;
    int64_t moves;
    int64_t score;
    int64_t combo;
    int64_t cleared;
    int64_t target;
    int grid[MAX_DIM][MAX_DIM];
} Board;

typedef struct {
    int seq;
    char id[ID_SIZE];
    int color;
    int size;
    int64_t score;
    int combo;
} Link;

typedef struct {
    char id[ID_SIZE];
    int color;
    int size;
    int combo;
    int64_t gain;
    int64_t score;
    int64_t moves;
    bool crossed;
    int64_t target;
} LinkEvent;

typedef struct {
    int count;
    int depth;
    int64_t score;
    int64_t moves;
} UndoEvent;

typedef struct {
    Link links[MAX_LINKS];
    int count;
    int next_seq;
} Registry;

typedef struct {
    Board board;
    char chain_id[ID_SIZE];
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int depth;
} Journal;

typedef struct {
    bool active;
    Board board;
    Registry registry;
    Journal journal;
} Game;

typedef struct {
    int count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t spread;
    int outliers;
    char best_id[ID_SIZE];
    int64_t best_score;
} Stats;

const char *st_name(StatusCode status);

StatusCode lex_parse(const char *line, Parsed *parsed);
bool lex_has(const Parsed *parsed, const char *key);
const char *lex_raw(const Parsed *parsed, const char *key);
StatusCode lex_ensure(const Parsed *parsed, const char *const allowed[], int count);
StatusCode lex_get_int(const Parsed *parsed, const char *key, int64_t fallback, int64_t *out);
StatusCode lex_required_int(const Parsed *parsed, const char *key, int64_t *out);
StatusCode lex_range(int64_t value, int64_t low, int64_t high, int64_t *out);
StatusCode lex_no_args(const Parsed *parsed);

Board dom_board(int rows, int cols, int level, int colors);
Board dom_clone(const Board *board);
bool dom_in_bounds(const Board *board, int row, int col);
int dom_color_at(const Board *board, int row, int col);
int dom_clear_component(Board *board, int row, int col);
int dom_empty_count(const Board *board);
Link dom_link(int seq, int color, int size, int64_t score, int combo);

void reg_reset(Registry *registry);
StatusCode reg_add(Registry *registry, int color, int size, int64_t score, int combo, Link *out);
StatusCode reg_get(Registry *registry, const char *id, Link **out);
void reg_remove_last(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_snapshot(const Registry *registry, Link *out);

void jrn_clear(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_has_history(const Journal *journal);
void jrn_record(Journal *journal, const Board *board, const char *chain_id);
StatusCode jrn_replay(Journal *journal, Registry *registry, Board *out);

StatusCode ops_start(Game *game, int rows, int cols, int level, int colors, Board **out);
StatusCode ops_require(Game *game, Board **out);
StatusCode ops_link(Game *game, int r1, int c1, int r2, int c2, LinkEvent *out);
StatusCode ops_undo(Game *game, int count, UndoEvent *out);

StatusCode srch_filter(const Link *links, int count, int color, int min_size, Link *out, int *out_count);
StatusCode srch_select(const Link *links, int count, const char *mode, int limit, Link *out, int *out_count);
bool srch_valid_sort(const char *mode);

Stats met_compute(const Link *links, int count);
void met_format_eval(const Board *board, const Registry *registry, const Stats *stats,
                     char first[256], char second[256]);
void met_format_state(const Board *board, const Registry *registry,
                      char head[256], char rows[MAX_DIM][256]);

#endif
