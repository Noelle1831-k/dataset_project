#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN 160
#define MAX_TOKENS 64
#define MAX_ID 17
#define MAX_CAT 13
#define MAX_TITLE 200
#define HISTORY_LIMIT 256
#define OP_ADD 0
#define OP_DEL 1
#define OP_UPD 2

typedef struct {
    char ident[MAX_ID];
    char category[MAX_CAT];
    char title[MAX_TITLE];
    long long sentiment;
    long long views;
    long long reactions;
    long long created_at;
} Item;

typedef struct {
    Item *items;
    int count;
    int capacity;
    long long clock;
} Globals;

typedef struct {
    int op;
    Item snapshot;
} Frame;

typedef struct {
    Frame *frames;
    int count;
} History;

typedef struct {
    long long score;
    char ident[MAX_ID];
} Scored;

/* parser.c */
int split_tokens(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_int(const char *text, long long *out);
int is_valid_id(const char *text);
int is_valid_category(const char *text);
long long div_trunc(long long value, long long denom);
long long clamp_ll(long long value, long long low, long long high);

/* store.c */
void store_init(Globals *g);
void store_free(Globals *g);
Item *find_item(Globals *g, const char *ident);
int insert_item(Globals *g, const Item *item);
int remove_item(Globals *g, const char *ident);
long long tick(Globals *g);

/* history.c */
void history_init(History *h);
void history_free(History *h);
void record_frame(History *h, int op, const Item *item);
int undo_last(Globals *g, History *h, Frame *out);

/* ranking.c */
long long score_of(const Item *item, long long clock);
int top_k(Globals *g, long long limit, Item *out, int max_out);

/* query.c */
int keywords_of(const char *title, char keys[][MAX_TOKEN], int max_keys);
long long jaccard_bp(const char keys_a[][MAX_TOKEN], int na,
                     const char keys_b[][MAX_TOKEN], int nb);
int list_articles(Globals *g, const char *category, long long min_score,
                  Scored *out, int max_out);
int related(Globals *g, const char *ident, long long limit,
            Scored *out, int max_out);

/* analytics.c */
void stats_line(Globals *g, char *out, int out_size);

/* mutations.c */
void cmd_add(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
             char *out, int out_size);
void cmd_view(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
              char *out, int out_size);
void cmd_react(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
               char *out, int out_size);
void cmd_del(Globals *g, History *h, char tokens[][MAX_TOKEN], int n,
             char *out, int out_size);
#endif
