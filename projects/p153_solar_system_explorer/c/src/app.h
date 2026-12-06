#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KIND_COUNT 5
#define METRIC_COUNT 4
#define MAX_BODIES 1200
#define MAX_HISTORY 200
#define MAX_CHAIN 10000
#define MAX_K 100
#define INT_LIMIT 1000000000000LL

typedef long long ll;

typedef struct {
  char bid[32];
  char name[64];
  char kind[16];
  char parent[32];
  ll orbit;
  ll radius;
  ll distance;
  ll discovered;
} Body;

typedef struct {
  int type;
  Body snap;
  char field[24];
  int numeric;
  ll old_num;
  char old_text[64];
} Action;

typedef struct {
  Body items[MAX_BODIES];
  int count;
  Action actions[MAX_HISTORY];
  int action_count;
} Store;

typedef struct {
  char **lines;
  int count;
  int cap;
} Reply;

extern const char *KIND_NAMES[KIND_COUNT];
extern const char *METRIC_NAMES[METRIC_COUNT];

void reply_init(Reply *reply);
void reply_add(Reply *reply, const char *line);
void reply_free(Reply *reply);

int tokenize(char *line, char tokens[][64], int max_tokens);
int is_int_token(const char *tok);
int parse_int_strict(const char *tok, ll *out);
int valid_id(const char *value);
int valid_name(const char *value);
int valid_kind(const char *value);
int valid_metric(const char *value);
int valid_field(const char *value);
ll metric_value(const Body *body, const char *metric);

int store_index(Store *store, const char *bid);
Body *store_find(Store *store, const char *bid);
int store_has(Store *store, const char *bid);
void store_insert(Store *store, const Body *body);
void store_remove(Store *store, const char *bid);
int store_children(Store *store, const char *bid, char out[][32], int max_out);
int store_has_children(Store *store, const char *bid);
int store_chain(Store *store, const char *bid, char out[][32], int max_out);
int store_depth(Store *store, const char *bid);
void body_row(const Body *body, char *out, size_t cap);
ll body_raw_field(const Body *body, const char *field);
void body_set_text(Body *body, const char *field, const char *text);
void body_set_num(Body *body, const char *field, ll value);

void cmd_add(Store *store, Reply *reply, char tokens[][64], int ntok);
void cmd_update(Store *store, Reply *reply, char tokens[][64], int ntok);
void cmd_del(Store *store, Reply *reply, char tokens[][64], int ntok);
void parent_guard(Store *store, const char *bid, const char *parent, char *err, size_t cap);

void record_add(Store *store, const Body *body);
void record_del(Store *store, const Body *body);
void record_update(Store *store, const Body *body, const char *field,
                   const char *old_text, ll old_num, int numeric);
void cmd_undo(Store *store, Reply *reply);

void cmd_list(Store *store, Reply *reply, char tokens[][64], int ntok);
void cmd_window(Store *store, Reply *reply, char tokens[][64], int ntok);
void cmd_topk(Store *store, Reply *reply, char tokens[][64], int ntok);

ll median_of_sorted(const ll *values, int count);
ll mean_of(const ll *values, int count);
void aggregate_line(const ll *values, int count, char *out, size_t cap);
void cmd_stats(Store *store, Reply *reply);

void cmd_sim(Store *store, Reply *reply, char tokens[][64], int ntok);
void cmd_path(Store *store, Reply *reply, char tokens[][64], int ntok);
void dispatch(Store *store, Reply *reply, char tokens[][64], int ntok);

#endif
