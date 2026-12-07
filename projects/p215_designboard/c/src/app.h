#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_TOKEN 32
#define MAX_TOKENS 12
#define MAX_ELEMS 512
#define MAX_LINKS 1024
#define MAX_HISTORY 64
#define ID_LEN 20
#define MAX_OUT_LINES 1024
#define MAX_LINE_LEN 160

typedef struct {
    char id[ID_LEN];
    int kind;
    int x;
    int y;
    int w;
    int h;
    int style;
    int layer;
} Element;

typedef struct {
    char src[ID_LEN];
    char dst[ID_LEN];
} Link;

typedef struct {
    int width;
    int height;
    int count;
    int next_layer;
    int link_count;
    Element elems[MAX_ELEMS];
    Link links[MAX_LINKS];
} Canvas;

typedef struct {
    int count;
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
} Out;

typedef struct {
    Canvas state;
    char cmd[16];
} Frame;

typedef struct {
    int head;
    int count;
    Frame pending;
} History;

typedef struct {
    int count;
    int area_total;
    int area_max;
    int links;
} Totals;

void out_reset(Out *out);
void out_add(Out *out, const char *fmt, ...);

int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]);
int parse_int(const char *tok, long long *out);
int parse_bounded(const char *tok, long long lo, long long hi, long long *out);
int is_ident(const char *tok);
int parse_kind(const char *tok, int *out);
const char *kind_name(int kind);
int area_of(const Element *elem);
long long squared_distance(int ax, int ay, int aw, int ah,
                           int bx, int by, int bw, int bh);
int inside_box(const Element *elem, int bx, int by, int bw, int bh);
int contains_rect(int x, int y, int w, int h, int px, int py, int pw, int ph);

void canvas_init(Canvas *canvas);
int canvas_ready(const Canvas *canvas);
void canvas_reset(Canvas *canvas, int width, int height);
Element *find_element(Canvas *canvas, const char *id);
int has_element(const Canvas *canvas, const char *id);
void insert_element(Canvas *canvas, const Element *elem);
int remove_element(Canvas *canvas, const char *id);
int add_link(Canvas *canvas, const char *src, const char *dst);
int has_link(const Canvas *canvas, const char *src, const char *dst);
int out_degree(const Canvas *canvas, const char *id);
int in_degree(const Canvas *canvas, const char *id);
int count_link_pairs(const Canvas *canvas);

void cmd_canvas(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);
void cmd_add(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);
void cmd_move(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);
void cmd_style(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);
void cmd_link(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);
void cmd_del(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);

int should_record(const char *cmd);
void history_init(History *history);
void history_snapshot(History *history, const Canvas *canvas, const char *cmd);
void history_push(History *history);
void cmd_undo(Canvas *canvas, char args[][MAX_TOKEN], int nargs, History *history, Out *out);

int rank_less(const Element *left, const Element *right);
void cmd_rank(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);
void rank_order(const Canvas *canvas, int *indices);

void query_dispatch(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out);

Totals compute_totals(const Canvas *canvas);
int floor_mean(int total, int count);
void stats_lines(const Canvas *canvas, Out *out);
void export_lines(const Canvas *canvas, Out *out);

void dispatch_command(Canvas *canvas, History *history, const char *cmd,
                      char args[][MAX_TOKEN], int nargs, Out *out);

#endif
