#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGES 32
#define MAX_FILTERS 64
#define MAX_PIXELS 1024
#define MAX_HISTORY 16
#define MAX_ID 16
#define TOK_LEN 64
#define MAX_TOKENS 12

typedef struct {
    char id[MAX_ID];
    int w;
    int h;
    int n;
    int rev;
    unsigned char *px;
    unsigned char *snaps[MAX_HISTORY];
    int hist_len;
} Image;

typedef struct {
    char id[MAX_ID];
    char op[12];
    int a;
    int b;
    int c;
    char r1[MAX_ID];
    char r2[MAX_ID];
} Filter;

typedef struct {
    Image images[MAX_IMAGES];
    int ni;
    Filter filters[MAX_FILTERS];
    int nf;
} Store;

int split_line(char *line, char toks[][TOK_LEN], int max_toks);
bool parse_int(const char *tok, int lo, int hi, int *out);
bool parse_ident(const char *tok, char *out);

unsigned char *make_pixels(int n, int seed);
Image *store_find_image(Store *st, const char *id);
Filter *store_find_filter(Store *st, const char *id);
Image *store_add_image(Store *st, const char *id, int w, int h, int seed);
Filter *store_add_filter(Store *st, const char *id, const char *op);
void store_free(Store *st);

bool history_can_push(const Image *img);
bool history_push(Image *img);
bool history_undo(Image *img);
int history_depth(const Image *img);
int history_revision(const Image *img);

void cmd_def(Store *st, char *args[], int na);
void cmd_load(Store *st, char *args[], int na);
void cmd_apply(Store *st, char *args[], int na);
void cmd_mix(Store *st, char *args[], int na);
void cmd_list(Store *st);

int idiv(int num, int den);
int clamp8(int v);
int luma(int r, int g, int b);
void eval_filter(Store *st, const Filter *f, int r, int g, int b,
                 int *orr, int *og, int *ob);
void apply_buffer(Store *st, const Image *img, const Filter *f, int bp,
                  unsigned char *dst);
void mix_buffer(Store *st, const Image *img, const Filter *lf,
                const Filter *rf, int t, unsigned char *dst);
void print_stats(const Image *img);
void render_top(const Image *img, int k);
void dispatch(Store *st, char toks[][TOK_LEN], int nt);

#endif
