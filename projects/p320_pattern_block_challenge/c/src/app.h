#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 40
#define MAX_BOARD 1600
#define MAX_PIECES 512
#define MAX_HISTORY 4096
#define MAX_CELLS 100
#define MAX_TOKENS 12
#define INT_LIMIT 1000000000

#define ACTION_ADD 1
#define ACTION_PLACE 2
#define ACTION_REMOVE 3

typedef struct {
    char id[33];
    char shape[3];
    int size;
    int x;
    int y;
    int rot;
    bool placed;
} Piece;

typedef struct {
    int kind;
    Piece before;
} Action;

typedef struct {
    bool initialized;
    int width;
    int height;
    unsigned char board[MAX_BOARD];
    int piece_count;
    Piece pieces[MAX_PIECES];
    int history_count;
    Action history[MAX_HISTORY];
} AppState;

typedef struct {
    bool found;
    Piece piece;
    int x;
    int y;
    int rot;
    int count;
} Hint;

int split_line(char *line, char *tokens[], int max_tokens);
bool parse_int_token(const char *token, int *value);
bool valid_id(const char *token);
bool valid_shape(const char *token);

void make_piece(Piece *piece, const char *id, const char *shape, int size);
int cell_count(const Piece *piece);
int piece_cells(const Piece *piece, int origin_x, int origin_y, int rot,
                int xs[], int ys[]);
int find_index(const AppState *state, const char *id);
Piece *find_piece(AppState *state, const char *id);
unsigned char board_get(const AppState *state, int x, int y);
void board_set(AppState *state, int x, int y, unsigned char value);
int clear_piece(AppState *state, const Piece *piece);
int mark_piece(AppState *state, const Piece *piece);
bool cells_fit(const AppState *state, const int xs[], const int ys[], int count);
void reset_state(AppState *state, int width, int height);

void cmd_add(AppState *state, const char *id, const char *shape, int size);
void cmd_place(AppState *state, const char *id, int x, int y, int rot);
void cmd_remove(AppState *state, const char *id);

void record_action(AppState *state, int kind, const Piece *before);
bool undo_one(AppState *state);
int undo_many(AppState *state, int count);

void query_board(const AppState *state);
void query_piece(const AppState *state, const char *id);
void query_free(const AppState *state);
void query_top(const AppState *state, int limit);
void query_hint(const AppState *state);

int top_placed(const AppState *state, int indices[]);
Hint find_hint(const AppState *state);
int board_covered(const AppState *state);
void cmd_stats(const AppState *state);

#endif
