#ifndef SAFESCAN_APP_H
#define SAFESCAN_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define MAX_HASH 20
#define MAX_KIND 8
#define MAX_ID 10000
#define MAX_HISTORY 200
#define DEFAULT_THRESHOLD 60
#define ITEM_SIZE_MAX 1000000000LL

typedef struct {
  int id;
  char kind[MAX_KIND];
  long long size;
  char hash[MAX_HASH];
  int severity;
  int score;
  char status[12];
  int tampered;
  int findings;
  int alerts;
} Item;

typedef struct {
  char action[16];
  int has_item;
  Item item;
  long long alerts;
  int threshold;
  int item_id;
} Entry;

typedef struct {
  Item slots[MAX_ID];
  int used[MAX_ID];
  int count;
  int threshold;
  long long alerts;
  Entry history[MAX_HISTORY];
  int hist_count;
} Store;

typedef enum {
  PARSE_OK = 0,
  PARSE_SYNTAX = 1,
  PARSE_RANGE = 2
} ParseStatus;

int is_space_char(char ch);
int token_eq_ci(const char *left, const char *right);
int split_tokens(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
ParseStatus parse_bounded(const char *token, long long low, long long high, long long *out);
void normalize_kind(const char *token, char out[MAX_KIND]);
int normalize_hash(const char *token, char out[MAX_HASH]);

void store_init(Store *store);
Item *find_item(Store *store, int id);
void put_item(Store *store, const Item *item);
int remove_item(Store *store, int id);
void push_history(Store *store, const char *action, const Item *snapshot, int item_id);
int collect_items(Store *store, Item **rows);

int threat_score(const Item *item);
int findings_for(const Item *item, int score);
void cmd_add(char tokens[][MAX_TOKEN], int count, Store *store);
void cmd_scan(char tokens[][MAX_TOKEN], int count, Store *store);
void cmd_integrity(char tokens[][MAX_TOKEN], int count, Store *store);
void cmd_del(char tokens[][MAX_TOKEN], int count, Store *store);
void cmd_set(char tokens[][MAX_TOKEN], int count, Store *store);

void cmd_undo(char tokens[][MAX_TOKEN], int count, Store *store);
int history_depth(const Store *store);

void cmd_show(char tokens[][MAX_TOKEN], int count, Store *store);
void cmd_list(char tokens[][MAX_TOKEN], int count, Store *store);

void cmd_rank(char tokens[][MAX_TOKEN], int count, Store *store);

void cmd_stats(char tokens[][MAX_TOKEN], int count, Store *store);

void dispatch_line(char tokens[][MAX_TOKEN], int count, Store *store);
int run_loop(FILE *input);

#endif
