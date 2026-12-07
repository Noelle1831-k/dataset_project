#ifndef SHAPE_TWIST_APP_H
#define SHAPE_TWIST_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_INT -1000000
#define MAX_INT 1000000
#define MAX_ID_LEN 16
#define MAX_CELLS 8
#define MAX_TOKENS 8
#define TOKEN_LEN 64
#define MASK_COUNT 5

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    int count;
    char items[MAX_TOKENS][TOKEN_LEN];
} Tokens;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char kind;
    int rot;
    int flip;
    int cell_count;
    Cell cells[MAX_CELLS];
    bool placed;
} Piece;

typedef struct {
    int piece_index;
    int cell_count;
    Cell cells[MAX_CELLS];
} HistoryEntry;

typedef struct {
    int width;
    int height;
    int mask;
    int *target;
    int *occupied;
    Piece *pieces;
    int piece_count;
    int piece_capacity;
    HistoryEntry *history;
    int history_count;
    int history_capacity;
} Engine;

typedef struct {
    int targets;
    int covered;
    int gaps;
    int free_cells;
    int cov_bp;
} ScanResult;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char kind;
    int fits;
    int x;
    int y;
} RankRow;

typedef struct {
    int pieces;
    int placed;
    int remaining;
    int targets;
    int covered;
    int coverage;
    int history;
    int kind_s;
    int kind_t;
    int kind_c;
    int mean_cells;
} Stats;

enum {
    ERR_NONE = 0,
    ERR_BOUNDS,
    ERR_MISFIT,
    ERR_OCCUPIED,
    ERR_PIECE,
    ERR_PLACED,
    ERR_PLACE,
    ERR_UNDO,
    ERR_STATE,
    ERR_CMD
};

/* parser.c */
void tokenize_line(const char *line, Tokens *out);
void uppercase_token(char *text);
int parse_int(const char *token, int *value);
int parse_bounded(const char *token, int low, int high, int *value);
int valid_id(const char *token);
int parse_kind(const char *token, char *kind);
int parse_mask(const char *token);
int parse_rect(const Tokens *tokens, int start, int width, int height, int rect[4]);

/* store.c */
Engine *create_engine(int width, int height, int mask);
void destroy_engine(Engine *engine);
int orient_cells(char kind, int rot, int flip, Cell cells[MAX_CELLS]);
int in_bounds(const Engine *engine, int x, int y);
int is_target(const Engine *engine, int x, int y);
int is_free(const Engine *engine, int x, int y);
int target_count(const Engine *engine);
int covered_count(const Engine *engine);
Piece *find_piece(Engine *engine, const char *id);
int piece_index(Engine *engine, const char *id);

/* mutations.c */
int placement_error(const Engine *engine, const Cell *cells, int count, int anchor_x, int anchor_y);
int register_piece(Engine *engine, const char *id, char kind, int rot, int flip, const Cell *cells, int count);
void commit_place(Engine *engine, int index, int anchor_x, int anchor_y);
const char *mutation_error_name(int code);

/* history.c */
void record_place(Engine *engine, int index, const Cell *cells, int count);
int history_depth(const Engine *engine);
int undo_steps(Engine *engine, int steps);
void reset_history(Engine *engine);

/* query.c */
ScanResult scan_rect(const Engine *engine, int x1, int y1, int x2, int y2);

/* ranking.c */
int count_fits(const Engine *engine, const Piece *piece, int *first_x, int *first_y);
int rank_candidates(Engine *engine, int limit, RankRow **rows_out);

/* analytics.c */
Stats compute_stats(const Engine *engine);
void format_stats(const Stats *stats, char *out, size_t size);

#endif
