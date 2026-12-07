#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define ID_LEN 16
#define TOKEN_LEN 24
#define MAX_TOKENS 10
#define LINE_LEN 1024
#define OUT_LEN 256
#define MAX_BLOCKS 32
#define MAX_HISTORY 1024
#define MAX_RECORDS 128
#define MAX_BATCH 64

typedef struct {
    char id[ID_LEN];
    int r;
    int c;
    int w;
    int h;
} Block;

typedef struct {
    int level;
    int rows;
    int cols;
    int pr;
    int pc;
    int er;
    int ec;
    int status;
    int moves;
    int slides;
    int ticks;
    int run_id;
    Block blocks[MAX_BLOCKS];
    int block_count;
} CoreState;

typedef struct {
    int run;
    int level;
    int moves;
    int slides;
    int actions;
} Record;

typedef struct {
    int runs;
    int escaped;
    int moves;
    int slides;
    int undos;
    int failed;
} Stats;

typedef struct {
    CoreState core;
    int next_run;
    CoreState history[MAX_HISTORY];
    int history_count;
    Record records[MAX_RECORDS];
    int record_count;
    Stats stats;
} State;

typedef struct {
    char command[16];
    char action[16];
    char id[ID_LEN];
    char direction[4];
    int i[5];
} Parsed;

int split_line(const char *line, char parts[][TOKEN_LEN], int max_parts);
bool parse_int(const char *text, int low, int high, int *value);
bool parse_id(const char *text, char out[ID_LEN]);
bool parse_dir(const char *text, int *dr, int *dc, char name[4]);
bool route_line(char parts[][TOKEN_LEN], int count, Parsed *out);

void make_state(State *state);
bool load_level(int level, CoreState *core);
void reset_state(State *state, int level);
bool in_bounds(const State *state, int r, int c);
int find_block(const State *state, const char *bid);
bool block_at(const State *state, int r, int c, char bid[ID_LEN]);
bool rect_free(const State *state, int r, int c, int w, int h,
               const char *ignore_id, bool avoid_player);
void push_snapshot(State *state);
bool undo(State *state, int count);

const char *add_block(State *state, const char *bid, int r, int c, int w, int h);
const char *delete_block(State *state, const char *bid);
const char *slide_block(State *state, const char *bid, int dr, int dc, int steps);
const char *move_player(State *state, int dr, int dc);

void state_summary(const State *state, char out[OUT_LEN]);
bool block_info(const State *state, const char *bid, char out[OUT_LEN]);
void cell_info(const State *state, int r, int c, char out[OUT_LEN]);

bool record_escape(State *state);
void rank_records(const State *state, int top, char lines[][OUT_LEN],
                  int *line_count, int limit);

int completed_actions(const State *state);
int mean_actions(const State *state);
int best_actions(const State *state);
void stats_line(const State *state, char out[OUT_LEN]);

#endif
