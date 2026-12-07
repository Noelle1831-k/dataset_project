#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 2048
#define HISTORY_LIMIT 30
#define MAX_TOKEN 32
#define MAX_TOKENS 8
#define MAX_LINE_LEN 256
#define MAX_OUT 96
#define MAX_RESOURCE 1000000000LL

enum { KIND_HOUSE = 0, KIND_TEMPLE = 1, KIND_MARKET = 2 };

typedef struct {
  int id;
  int kind;
  int level;
  int workers;
  int active;
} Item;

typedef struct {
  long long turn;
  long long gold;
  long long food;
  long long faith;
  int famine;
  int next_id;
  int count;
  Item items[MAX_ITEMS];
} Snapshot;

typedef struct {
  int init;
  long long turn;
  long long gold;
  long long food;
  long long faith;
  int famine;
  int next_id;
  int count;
  Item items[MAX_ITEMS];
  int hist_count;
  Snapshot history[HISTORY_LIMIT];
} State;

extern const int COST_GOLD[3];
extern const int COST_FAITH[3];

int tokenize_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]);
int parse_integer(const char *token, long long *out);
int parse_uint(const char *token, long long low, long long high, long long *out);
int kind_from_token(const char *token);
const char *kind_name(int kind);
void upper_copy(char *dst, const char *src, int cap);

void reset_state(State *st, long long gold, long long food, long long faith);
Item *find_item(State *st, int id);
Item *add_item(State *st, int kind, int workers);
long long total_workers(const State *st);
long long clamp_value(long long value);

void push_history(State *st);
void discard_last(State *st);
void undo_last(State *st, char *out);

void format_build(State *st, int kind, int workers, char *out);
void format_upgrade(State *st, int id, char *out);
void format_raze(State *st, int id, char *out);
void format_step(State *st, int ticks, char *out);
void dispatch_mutation(State *st, const char *verb, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out);

int structure_score(const Item *item);
void print_list(const State *st, int include_all);
void print_rank(const State *st, int k);

const Item *best_structure(const State *st, int *score);
void print_stats(const State *st);

#endif
