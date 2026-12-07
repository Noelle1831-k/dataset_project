#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 12
#define MAX_PIECES 50
#define MAX_CELLS 16
#define MAX_TOKENS 8
#define TOKEN_LEN 160
#define ACTION_LEN 8

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell items[MAX_CELLS];
    int count;
} CellSet;

typedef struct {
    int id;
    char kind;
    int size;
    int rot;
    int placed;
    int x;
    int y;
} Piece;

typedef struct {
    char action[ACTION_LEN];
    int piece_count;
    Piece pieces[MAX_PIECES];
} Snapshot;

typedef struct {
    bool initialized;
    int width;
    int height;
    int target[MAX_DIM][MAX_DIM];
    Piece pieces[MAX_PIECES];
    int piece_count;
    Snapshot *undo_stack;
    int undo_count;
    int undo_cap;
} Game;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    int width;
    int height;
    char mask[MAX_DIM * MAX_DIM + 1];
} InitArgs;

typedef struct {
    int id;
    char kind;
    int size;
} AddArgs;

typedef struct {
    int id;
    int x;
    int y;
} PlaceArgs;

typedef struct {
    int target;
    int covered;
    int off;
    int placed;
    int area;
} CoverageCounts;

typedef struct {
    int id;
    int score;
    int hit;
    int off;
} RankEntry;

typedef struct {
    int target;
    int covered;
    int off;
    int area;
    int placed;
    int completion_bps;
    int score;
} Stats;

void game_init(Game *game);
void game_reset(Game *game, int width, int height, const char *mask);

int tokenize_line(const char *line, TokenList *tokens);
int parse_int(const char *token, int low, int high, int *out);
const char *parse_init(const TokenList *tokens, InitArgs *out);
const char *parse_add(const TokenList *tokens, AddArgs *out);
const char *parse_place(const TokenList *tokens, PlaceArgs *out);
const char *parse_rotate(const TokenList *tokens, int *out);
const char *parse_remove(const TokenList *tokens, int *out);
const char *parse_undo(const TokenList *tokens, int *out);
const char *parse_empty(const TokenList *tokens);

CellSet shape_cells(char kind, int size, int rot);
CellSet piece_cells(const Piece *piece);
bool in_board(const Game *game, int x, int y);
void build_occupancy(const Game *game, int ignore_id,
                     int marks[MAX_DIM][MAX_DIM]);
const char *validate_placement(const Game *game, const Piece *piece,
                               int x, int y, int rot);
int target_hit_count(const Game *game, const CellSet *cells);
int piece_index(const Game *game, int id);
void piece_insert(Game *game, const Piece *piece);
void piece_remove_at(Game *game, int index);

int record_snapshot(Game *game, const char *action);
int history_size(const Game *game);
const char *last_action(const Game *game);
void undo_count(Game *game, int count, char *out, size_t cap);
void clear_history(Game *game);

void add_piece(Game *game, int id, char kind, int size,
               char *out, size_t cap);
void place_piece(Game *game, int id, int x, int y, char *out, size_t cap);
void rotate_piece(Game *game, int id, char *out, size_t cap);
void remove_piece(Game *game, int id, char *out, size_t cap);
int placed_count(const Game *game);

int target_total(const Game *game);
int piece_hits(const Game *game, const Piece *piece);
CoverageCounts coverage_counts(const Game *game);
void board_row(const Game *game, int y, const int marks[MAX_DIM][MAX_DIM],
               char *out);
void format_piece(const Game *game, const Piece *piece, char *out, size_t cap);
void print_state(const Game *game);

RankEntry contribution(const Game *game, const Piece *piece);
int rank_pieces(const Game *game, RankEntry *entries, int limit);

Stats compute_stats(const Game *game);
void print_stats(const Game *game);
const char *completion_label(const Game *game);

#endif
