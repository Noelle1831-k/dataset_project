#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define ID_MAX 16
#define TOPIC_MAX 24
#define SCORE_MAX 100000
#define SENT_ABS_MAX 100
#define VIEWS_MAX 100000000
#define VIEW_DELTA_MAX 1000000
#define TOP_K_MAX 100
#define HISTORY_MAX 4096

typedef struct Item {
    char id[ID_MAX + 1];
    char topic[TOPIC_MAX + 1];
    char cat[24];
    long long score;
    long long sent;
    long long views;
    long long seq;
} Item;

typedef struct Store {
    Item **items;
    size_t count;
    size_t cap;
    long long seq;
} Store;

typedef struct Frame {
    int kind;
    char id[ID_MAX + 1];
    Item before;
    int has_before;
} Frame;

typedef struct History {
    Frame *frames;
    size_t count;
    size_t cap;
} History;

typedef struct Tokens {
    char **parts;
    size_t count;
    size_t cap;
} Tokens;

typedef struct Buf {
    char *data;
    size_t len;
    size_t cap;
} Buf;

enum IntStatus {
    INT_OK = 0,
    INT_BAD = 1,
    INT_RANGE = 2
};

enum FrameKind {
    FRAME_ADD = 1,
    FRAME_UPD = 2,
    FRAME_VIEW = 3,
    FRAME_DEL = 4
};

extern const char *CATEGORIES[8];

void tokens_init(Tokens *tokens);
void tokens_free(Tokens *tokens);
int tokenize(const char *line, Tokens *tokens);
enum IntStatus classify_int(const char *tok, long long lo, long long hi, long long *out);
int valid_id(const char *tok);
int valid_topic(const char *tok);
int valid_category(const char *tok);
long long trunc_div(long long num, long long den);
char *text_dup(const char *text);
char *fmt_alloc(const char *fmt, ...);
void buf_init(Buf *buf);
void buf_append(Buf *buf, const char *text);
void buf_appendf(Buf *buf, const char *fmt, ...);
char *buf_take(Buf *buf);
void buf_free(Buf *buf);

void store_init(Store *store);
void store_free(Store *store);
Item *store_get(Store *store, const char *aid);
int store_has(Store *store, const char *aid);
Item *store_add(Store *store, const Item *item);
Item *store_restore(Store *store, const Item *item);
int store_remove(Store *store, const char *aid);
size_t all_items(Store *store, Item ***out);
size_t store_size(Store *store);
long long total_views(Store *store);

char *do_add(Store *store, History *hist, char **args, size_t nargs);
char *do_update(Store *store, History *hist, char **args, size_t nargs);
char *do_view(Store *store, History *hist, char **args, size_t nargs);
char *do_delete(Store *store, History *hist, char **args, size_t nargs);

void hist_init(History *hist);
void hist_free(History *hist);
void hist_push(History *hist, const Frame *frame);
size_t hist_depth(History *hist);
int hist_empty(History *hist);
int hist_pop(History *hist, Frame *out);
char *apply_inverse(Store *store, const Frame *frame);
char *undo_cmd(Store *store, History *hist);

int compare_score_rows(const Item *left, const Item *right);
size_t score_order(Store *store, Item ***out);
size_t range_scan(Store *store, long long lo, long long hi, Item ***out);
size_t by_category(Store *store, const char *cat, Item ***out);
long long *dense_rank(Item **rows, size_t count, long long (*key_fn)(const Item *));

long long trend_of(const Item *item);
int compare_trend(const Item *left, const Item *right);
size_t rank_rows(Store *store, Item ***out);
size_t top_rows(Store *store, long long k, Item ***out);
enum IntStatus parse_topk(const char *tok, long long *out);

char *category_report(Store *store, const char *cat);
long long median_score(Store *store);
long long distinct_categories(Store *store);
char *global_report(Store *store);

char *handle_range(Store *store, char **args, size_t nargs);
char *handle_topn(Store *store, char **args, size_t nargs);
char *handle_cat(Store *store, char **args, size_t nargs);
char *handle_command(Store *store, History *hist, Tokens *tokens);
int run_stream(void);

#endif
