#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PIECES 256
#define MAX_TOKENS 32
#define MAX_TOKEN_LEN 64
#define MAX_HISTORY 2048
#define ID_LEN 13

typedef struct {
    char pid[ID_LEN];
    int trow;
    int tcol;
    int base;
    int rot;
    int tone;
    int pr;
    int pc;
} Piece;

typedef struct {
    char kind[8];
    char pid[ID_LEN];
    int pr;
    int pc;
    int rot;
    Piece snap;
    bool has_snap;
} Entry;

typedef struct {
    int rows;
    int cols;
    bool initialized;
    Piece pieces[MAX_PIECES];
    int piece_count;
    char slots[12][12][ID_LEN];
    Entry history[MAX_HISTORY];
    int history_count;
} Store;

bool split_line(const char *line, char tokens[][MAX_TOKEN_LEN], int *count);
bool is_ident(const char *text);
bool parse_int(const char *text, long *out);

void store_reset(Store *store);
int store_capacity(const Store *store);
bool store_in_bounds(const Store *store, int row, int col);
const char *store_occupant(const Store *store, int row, int col);
bool store_is_free(const Store *store, int row, int col);
int store_find(const Store *store, const char *pid);
void store_attach(Store *store, const Piece *piece);
bool store_detach(Store *store, const char *pid, Piece *removed);
void store_place_at(Store *store, Piece *piece, int row, int col);
void store_unplace(Store *store, Piece *piece);
void store_restore_piece(Store *store, const Piece *snap);

void record(Store *store, const Entry *entry);
void undo_one(Store *store);
void cmd_undo(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);

void cmd_init(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);
void cmd_add(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);
void cmd_place(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);
void cmd_turn(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);
void cmd_remove(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);

int compute_fit(const Store *store, const Piece *piece);
void cmd_fit(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);
void cmd_rank(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);

void cmd_list(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);
void cmd_query(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);

void cmd_eval(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);
void cmd_stats(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);

void dispatch_command(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]);

#endif
