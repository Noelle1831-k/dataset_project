#ifndef PHOTO_APP_H
#define PHOTO_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 64
#define MAX_CANVASES 32
#define HISTORY_LIMIT 64
#define MAX_PIXELS (MAX_DIM * MAX_DIM)
#define MAX_TOKEN 24
#define MAX_TOKENS 8

typedef struct {
    char id[16];
    int w;
    int h;
    char bg[9];
    char newbg[9];
    unsigned char mask[MAX_PIXELS];
    int subject;
    int applied;
    int version;
} Canvas;

typedef struct {
    int existed;
    char id[16];
    Canvas snap;
} HistoryEntry;

typedef struct {
    Canvas canvases[MAX_CANVASES];
    int count;
    HistoryEntry history[HISTORY_LIMIT];
    int hist_count;
} State;

void copy_token(char *dst, const char *src, size_t cap);

void split_line(const char *line, char (*tokens)[MAX_TOKEN], int *count);
int parse_int_token(const char *tok, int *value);
int parse_int_in(const char *tok, int low, int high, int *value);
int parse_id_token(const char *tok, char *out);
int parse_color_token(const char *tok, char *out);
const char *parse_canvas_header(char (*args)[MAX_TOKEN], int nargs, Canvas *target);
const char *parse_rect(char (*args)[MAX_TOKEN], int nargs, char *cid, int *x, int *y, int *rw, int *rh);
const char *parse_refine(char (*args)[MAX_TOKEN], int nargs, char *cid, char *mode, int *steps);
const char *parse_rank(char (*args)[MAX_TOKEN], int nargs, int *limit, int *floor);

void state_init(State *st);
int canvas_count(const State *st);
Canvas *find_canvas(State *st, const char *cid);
const Canvas *find_canvas_const(const State *st, const char *cid);
Canvas *add_canvas(State *st, const char *cid, int w, int h, const char *bg);
int drop_canvas(State *st, const char *cid);
int canvas_area(const Canvas *canvas);
int get_pixel(const Canvas *canvas, int x, int y);
int put_pixel(Canvas *canvas, int x, int y, int value);
int coverage_bp(const Canvas *canvas);
int is_full(const Canvas *canvas);

void record_history(State *st, const char *cid);
int history_depth(const State *st);
const char *undo_history(State *st, char *cid_out);

int neighbour_total(const Canvas *canvas, int x, int y);
int morph_once(Canvas *canvas, int grow);
const char *cmd_subject(State *st, const char *cid, int x, int y, int rw, int rh);
const char *cmd_refine(State *st, const char *cid, const char *mode, int steps);
const char *cmd_apply(State *st, const char *cid, const char *color);
const char *cmd_drop(State *st, const char *cid);

const char *background_label(const Canvas *canvas);
void show_line(const Canvas *canvas, char *out, size_t cap);
int cmd_show(State *st, const char *cid);
int select_by_coverage(const State *st, int floor, const Canvas **out);

int rank_before(const Canvas *a, const Canvas *b);
void rank_print(const State *st, int limit, int floor);

int median_of(const int *values, int n);
void stats_print(const State *st);

int dispatch(State *st, const char *line);

#endif
