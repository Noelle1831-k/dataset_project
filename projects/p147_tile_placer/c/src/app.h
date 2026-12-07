#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 7
#define MAX_PLAYERS 6
#define MAX_HISTORY 4096
#define TOKEN_MAX 16
#define TOKEN_LEN 64
#define OUT_SIZE 1024

typedef struct {
    char kind;
    int pid;
    int r;
    int c;
    char tile;
    int delta;
} Action;

typedef struct {
    int n_players;
    char grid[BOARD_SIZE][BOARD_SIZE];
    int owners[BOARD_SIZE][BOARD_SIZE];
    int scores[MAX_PLAYERS + 1];
    int counts[MAX_PLAYERS + 1];
    int played;
    int undone;
    Action history[MAX_HISTORY];
    int hist_len;
} Store;

typedef struct {
    int r;
    int c;
    char tile;
} Cell;

int tokenize(char *line, char **tokens, int max_tokens);
bool parse_int(const char *text, int *out);
int parse_pid(const char *text);
int parse_range(const char *text, int lo, int hi);
bool parse_coord_pair(const char *rtext, const char *ctext, int *r, int *c);
bool parse_cell(const char *text, int *r, int *c);
bool parse_tile(const char *text, char *tile, int *value);

void store_reset(Store *st, int n);
bool store_in_range(const Store *st, int r, int c);
char store_cell(const Store *st, int r, int c);
int store_owner(const Store *st, int r, int c);
bool store_valid_pid(const Store *st, int pid);
void store_set_cell(Store *st, int r, int c, char tile, int pid);
void store_clear_cell(Store *st, int r, int c);
void store_bump(Store *st, int pid, int delta);
int store_total_tiles(const Store *st);
int store_best_score(const Store *st);
int store_score_sum(const Store *st);
void store_cmd_init(Store *st, char **args, int argc, char *out);
int store_cells_of(const Store *st, int pid, Cell *cells);

void cmd_place(Store *st, char **args, int argc, char *out);
void cmd_remove(Store *st, char **args, int argc, char *out);

void record_place(Store *st, int pid, int r, int c, char tile, int gain);
void record_remove(Store *st, int pid, int r, int c, char tile, int delta);
int history_depth(const Store *st);
void undo_last(Store *st, char *out);
void cmd_undo(Store *st, char **args, int argc, char *out);

void cmd_query(Store *st, char **args, int argc, char *out);
void cmd_state(Store *st, char **args, int argc, char *out);
int scan_component(const Store *st, int r, int c,
                   bool visited[BOARD_SIZE][BOARD_SIZE],
                   int *fr, int *fc, int *count);

void build_mask(const Store *st, int pid, char letter, bool use_letter,
                bool mask[BOARD_SIZE][BOARD_SIZE]);
int component_size(const Store *st, int r, int c);
int pattern_points(int size, int value);
const char *pattern_name(int size);
void cmd_pattern(Store *st, char **args, int argc, char *out);
void cmd_rank(Store *st, char **args, int argc, char *out);

int run_through(const Store *st, int r, int c, char tile, int dr, int dc);
int place_gain(const Store *st, int r, int c, char tile, int value);
int trunc_div(int num, int den);
void cmd_stats(Store *st, char **args, int argc, char *out);

#endif
