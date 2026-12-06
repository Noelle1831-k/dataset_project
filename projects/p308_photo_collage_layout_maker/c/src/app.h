#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PHOTOS 64
#define MAX_W 80
#define MAX_H 40
#define MAX_BORDER 8
#define MAX_EFFECT 3
#define MAX_HISTORY 200
#define ID_MAX 12
#define INT_MAX_LEN 6
#define TOKEN_MAX 32
#define MAX_TOKENS 8
#define ID_CAP 16

typedef struct {
    char id[ID_CAP];
    int x;
    int y;
    int w;
    int h;
    int border;
    int effect;
} Item;

typedef struct {
    int cw;
    int ch;
    int count;
    Item items[MAX_PHOTOS];
} Snapshot;

typedef struct {
    int ready;
    int cw;
    int ch;
    int count;
    Item items[MAX_PHOTOS];
    int hcount;
    Snapshot hist[MAX_HISTORY];
} State;

typedef struct {
    int n;
    char tok[MAX_TOKENS][TOKEN_MAX];
} Tokens;

int parse_line(const char *line, Tokens *out);
int valid_id(const char *text);
int to_int(const char *text, int *out);
int in_range(int value, int lo, int hi);
void upper_command(const char *token, char *out);

void state_new(State *st);
void reset_state(State *st, int cw, int ch);
int find_index(const State *st, const char *pid);
int overlaps(const State *st, int x, int y, int w, int h, const char *ignore);
int fit_position(const State *st, int w, int h, int *out_x, int *out_y);
void make_item(Item *item, const char *pid, int x, int y, int w, int h);
void append_item(State *st, const Item *item);
void remove_at(State *st, int idx);
void restore_items(State *st, const Item *items, int count);

void history_push(State *st);
int history_depth(const State *st);
int history_undo(State *st, int steps);
void history_handle(State *st, const Tokens *ts);

int mutations_apply(State *st, const char *cmd, const Tokens *ts);
void cmd_canvas(State *st, const Tokens *ts);
void cmd_add(State *st, const Tokens *ts);
void cmd_move(State *st, const Tokens *ts);
void cmd_style(State *st, const Tokens *ts);
void cmd_remove(State *st, const Tokens *ts);

void query_handle(State *st, const Tokens *ts);
void ranking_handle(State *st, const Tokens *ts);
int area_of(const Item *item);
int median_area(int *areas, int n);
int max_area(const State *st);
void stats_handle(State *st, const Tokens *ts);
void export_handle(State *st, const Tokens *ts);

#endif
