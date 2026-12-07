#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LAYERS 32
#define MAX_ELEMS 128
#define MAX_HISTORY 64
#define MAX_TOKENS 8
#define HASH_MOD 1000000007LL

#define UNDO_LAYER 1
#define UNDO_ELEM 2
#define UNDO_MOVE 3
#define UNDO_DEL_ELEM 4
#define UNDO_DEL_LAYER 5

typedef struct {
    int id;
    int style;
    long long color;
    int size;
    int opacity;
    int repeat;
} Layer;

typedef struct {
    int id;
    int layer;
    int x;
    int y;
    int w;
    int h;
} Elem;

typedef struct {
    int kind;
    int id;
    int x;
    int y;
    int pos;
    Layer layer;
    Elem elem;
    int removed_count;
    Elem removed[MAX_ELEMS];
    int removed_pos[MAX_ELEMS];
} UndoEntry;

typedef struct {
    int w;
    int h;
    bool active;
    Layer layers[MAX_LAYERS];
    int layer_count;
    Elem elems[MAX_ELEMS];
    int elem_count;
    UndoEntry history[MAX_HISTORY];
    int history_count;
} App;

int tokenize(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *tok, long long *out);
int parse_style(const char *tok);
bool parse_color(const char *tok, long long *out);
long long hash_token(const char *tok);
void out_printf(char *out, size_t cap, const char *fmt, ...);

int find_layer(const App *app, int lid);
int find_elem(const App *app, int eid);
bool add_layer(App *app, const Layer *layer);
bool add_elem(App *app, const Elem *elem);
void insert_layer(App *app, int pos, const Layer *layer);
void insert_elem(App *app, int pos, const Elem *elem);
bool remove_elem(App *app, int eid);
int remove_layer(App *app, int lid);

int elems_for_layer(const App *app, int lid, Elem *out, int cap);
bool fits_canvas(const App *app, int x, int y, int w, int h);
int max_elem_width(const App *app);
int style_count(const App *app);
long long pattern_axis(int extent, int size, int gap);
long long pattern_area(const Layer *layer, int width, int height);
long long union_area(const Elem *rects, int count);

long long net_area(const App *app, const Layer *layer);
long long layer_score(const App *app, const Layer *layer);
long long total_net(const App *app);
long long median_score(const App *app);
long long hash_feed(long long h, long long value);
long long digest(const App *app);
void report_line(const App *app, char *out, size_t cap);
void handle_report(const App *app, int argc, char **argv, char *out, size_t cap);

void record_layer_add(App *app, const Layer *layer);
void record_elem_add(App *app, const Elem *elem);
void record_move(App *app, const Elem *elem, int ox, int oy);
void record_elem_del(App *app, const Elem *elem, int pos);
void record_layer_del(App *app, const Layer *layer, int pos, const Elem *elems, const int *positions, int count);
bool undo(App *app, char *label, size_t cap);
void handle_undo(App *app, int argc, char **argv, char *out, size_t cap);

void cmd_init(App *app, int argc, char **argv, char *out, size_t cap);
void cmd_layer(App *app, int argc, char **argv, char *out, size_t cap);
void cmd_elem(App *app, int argc, char **argv, char *out, size_t cap);
void cmd_move(App *app, int argc, char **argv, char *out, size_t cap);
void cmd_del(App *app, int argc, char **argv, char *out, size_t cap);

void handle_rank(App *app, int argc, char **argv, char *out, size_t cap);

#endif
