#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 40
#define MAX_TOKENS 1700
#define TOKEN_LEN 64
#define MAX_HISTORY 20000
#define MAX_LINE 32768

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char kind;
    int x;
    int y;
    char direction;
    int moves;
    int won;
} Action;

typedef struct {
    int active;
    int width;
    int height;
    int start_x;
    int start_y;
    int goal_x;
    int goal_y;
    int pos_x;
    int pos_y;
    unsigned char walls[MAX_DIM][MAX_DIM];
    char arrows[MAX_DIM][MAX_DIM];
    int arrow_count;
    int wall_count;
    int moves;
    int won;
    Action history[MAX_HISTORY];
    int history_count;
    int commands;
    int valid;
    int errors;
    int levels;
    int places;
    int rotates;
    int steps;
    int undos;
    int wins;
} State;

void state_init(State *state);
void state_reset(State *state, int width, int height, int sx, int sy,
                 int gx, int gy, int wall_count, const int *wall_x,
                 const int *wall_y);
int state_in_bounds(const State *state, int x, int y);
int state_wall_at(const State *state, int x, int y);
char state_arrow_at(const State *state, int x, int y);
void state_set_arrow(State *state, int x, int y, char direction);
int state_is_goal(const State *state, int x, int y);
int state_coord_inside(const State *state, int x, int y);

void split_tokens(char *line, TokenList *tokens);
int parse_int(const char *token, long long *value);
char parse_dir(const char *token);
int in_bounds(int width, int height, int x, int y);
char rotate_dir(char direction);

void do_init(State *state, const TokenList *args, char *out, int capacity);
void do_place(State *state, const TokenList *args, char *out, int capacity);
void do_rotate(State *state, const TokenList *args, char *out, int capacity);
void do_step(State *state, const TokenList *args, char *out, int capacity);

void history_push(State *state, const Action *action);
void history_clear(State *state);
char history_undo(State *state);

void arrow_target(int x, int y, char direction, int *nx, int *ny);
void trace_chain(const State *state, int *reachable, int *path_length);

void ranked_moves(const State *state, int x, int y, int *count,
                  char *dirs, int *xs, int *ys);
int optimal_distance(const State *state);

int score_state(const State *state, int optimal);
void eval_line(const State *state, char *out, int capacity);
void stats_line(const State *state, char *out, int capacity);

void undo_line(State *state, char *out, int capacity);
void dispatch(State *state, const TokenList *tokens, const TokenList *args,
              char *out, int capacity, int *stop);

#endif
