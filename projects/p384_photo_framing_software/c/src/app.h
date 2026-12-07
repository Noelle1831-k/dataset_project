#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 16
#define TOKEN_LEN 128
#define STYLE_LEN 16
#define EFFECT_LEN 16
#define BG_LEN 24

typedef struct {
    int n;
    char tok[MAX_TOKENS][TOKEN_LEN];
} TokenList;

typedef struct {
    int id;
    char style[STYLE_LEN];
    int x;
    int y;
    int w;
    int h;
    int border;
    char effect[EFFECT_LEN];
} Frame;

typedef struct {
    int valid;
    char style[STYLE_LEN];
    int x;
    int y;
    int w;
    int h;
    int border;
    char effect[EFFECT_LEN];
} Snapshot;

typedef struct {
    char kind[8];
    int id;
    Snapshot before;
    Frame removed;
    int index;
} HistoryEntry;

typedef struct {
    int canvas_w;
    int canvas_h;
    int has_canvas;
    char bg[BG_LEN];
    int next_id;
    int count;
    int cap;
    Frame *frames;
    int hist_len;
    int hist_cap;
    HistoryEntry *history;
} Store;

void store_init(Store *st);
void reset_canvas(Store *st, int width, int height, const char *bg);
void store_free(Store *st);
int index_of(const Store *st, int fid);
Frame *find_frame(Store *st, int fid);
int fits(const Store *st, int x, int y, int w, int h);
Frame *insert_frame(Store *st, const char *style, int x, int y, int w, int h,
                    int border, const char *effect);
Frame remove_at(Store *st, int idx);
int capacity(const Store *st);
void push_history(Store *st, const char *kind, int fid, const Snapshot *before,
                  const Frame *removed, int index);
int frame_area(const Frame *frame);
void frame_line(const Frame *frame, char *out, int cap);
void frame_snapshot(const Frame *frame, Snapshot *snap);
void frame_restore(Frame *frame, const Snapshot *snap);

void tokenize(const char *line, TokenList *out);
int parse_int(const char *text, int *value);
int parse_uint(const char *text, int *value);
int in_range(int value, int low, int high);
int is_name(const char *text, int limit);
int in_set(const char *text, const char *const *allowed, int count);
int valid_style(const char *text);
int valid_effect(const char *text);
int valid_sort(const char *text);

int cmd_create(Store *st, const TokenList *tokens, char *out);
int cmd_frame(Store *st, const TokenList *tokens, char *out);
int cmd_move(Store *st, const TokenList *tokens, char *out);
int cmd_resize(Store *st, const TokenList *tokens, char *out);
int cmd_effect(Store *st, const TokenList *tokens, char *out);
int cmd_delete(Store *st, const TokenList *tokens, char *out);
int cmd_undo(Store *st, char *out);

int cmd_list(Store *st, const TokenList *tokens, char *out, int cap);

void sort_frames(const Frame *in, int n, const char *key, Frame *out);

int cmd_stats(Store *st, char *out);

int dispatch(Store *st, const TokenList *tokens, char *out, int cap);
int run(void);

#endif
