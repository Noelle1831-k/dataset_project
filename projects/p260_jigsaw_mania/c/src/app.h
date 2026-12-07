#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_MAX_ROWS 40
#define BOARD_MAX_COLS 40
#define BOARD_MAX_PIECES 1600
#define ARG_MAX 8
#define TOKEN_MAX 64
#define HISTORY_MAX 4096

#define ACTION_PLACE 1
#define ACTION_ROTATE 2
#define ACTION_HINT 3

typedef struct {
    int pid;
    int home_r;
    int home_c;
    int rot;
    int placed;
    int locked;
} Piece;

typedef struct {
    int rows;
    int cols;
    int total;
    int *slots;
    Piece *pieces;
} Board;

typedef struct {
    int kind;
    int pid;
    int slot;
    int rot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_MAX];
    int size;
    int total_records;
    char last_kind[8];
} History;

typedef struct {
    char cmd[16];
    char args[ARG_MAX][TOKEN_MAX];
    int argc;
} ParsedLine;

typedef struct {
    int placed;
    int correct;
    int empty;
    int rot;
} Stats;

/* parser.c */
int parse_line(const char *line, ParsedLine *out);
int is_int(const char *text);
int to_int(const char *text, int *ok);
int parse_positive(const char *text, int *ok);
int parse_nonneg(const char *text, int *ok);
int parse_rotation(const char *text, int *ok);
int parse_delta(const char *text, int *ok);
int expect_count(int argc, int count);

/* store.c */
int board_init(Board *board, int rows, int cols);
void board_free(Board *board);
int board_index(const Board *board, int row, int col);
Piece *board_piece(Board *board, int pid);
const Piece *board_piece_const(const Board *board, int pid);
int board_slot_owner(const Board *board, int row, int col);
int board_placed_count(const Board *board);
int board_correct_count(const Board *board);
int board_rotation_sum(const Board *board);
int board_detach(Board *board, int pid);
int board_attach(Board *board, int pid, int row, int col);

/* mutations.c */
void recompute_lock(Piece *piece);
int create_board(Board *board, History *history, int rows, int cols);
int do_place(Board *board, History *history, int pid, int row, int col, int rot, char *code);
int do_rotate(Board *board, History *history, int pid, int delta, char *code);
int do_hint(Board *board, History *history, int pid, int *flag, char *code);
void reverse_place(Board *board, const HistoryEntry *entry);
void reverse_rotate(Board *board, const HistoryEntry *entry);

/* history.c */
void history_clear(History *history);
void history_record_place(History *history, int pid, int slot, int rot);
void history_record_rotate(History *history, int pid, int old_rot);
void history_record_hint(History *history, int pid);
int history_replay(Board *board, History *history, int count);

/* query.c */
int query_slot(const Board *board, int row, int col, int *owner, char *code);
int query_piece(const Board *board, int pid, Piece *out, char *code);
int query_correct(const Board *board);
int query_empty(const Board *board);
int query_row(const Board *board, int row, int *filled, int *capacity, char *code);
int query_col(const Board *board, int col, int *filled, int *capacity, char *code);
int scan_misrotated(const Board *board, int *out, int cap);
int scan_neighbours(const Board *board, int row, int col);

/* ranking.c */
int correct_ids(const Board *board, int *out, int cap);
int rank_desc(const int *ids, int count, int *out, int cap, int limit);
int best_id(const Board *board);
void rank_key(const Piece *piece, int home_index, int key[3]);
int ordered_pieces(const Board *board, int *out, int cap);
int top_k_rotation(const Board *board, int *out, int cap, int limit);

/* analytics.c */
Stats summarize(const Board *board);
int efficiency_permille(int correct, int placed);
int average_rotation(int rot_total, int placed);
int median_rotation(const Board *board);
int outlier_count(const Board *board, int threshold);
void format_stats(const Board *board);
void render_board(const Board *board);

#endif
