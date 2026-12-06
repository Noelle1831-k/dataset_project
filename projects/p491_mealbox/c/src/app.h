#ifndef MEALBOX_APP_H
#define MEALBOX_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 999999
#define MAX_PREP 1440
#define MAX_PRICE 500000
#define MAX_CALS 5000
#define MAX_DAY 6
#define NAME_LIMIT 24
#define INT_LIMIT 1000000000000LL

#define MAX_DISHES 1024
#define MAX_BOXES 1024
#define MAX_PICKS 4
#define MAX_HISTORY 2048

#define STATUS_OPEN 0
#define STATUS_CONFIRMED 1
#define STATUS_CANCELLED 2

#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define RANK_MIN 1
#define RANK_MAX 1000

typedef struct Tokens {
  int count;
  char items[MAX_TOKENS][TOKEN_LEN];
} Tokens;

typedef struct Dish {
  int id;
  char restaurant[32];
  int prep;
  int price;
  int cals;
} Dish;

typedef struct Box {
  int id;
  char user[32];
  int day;
  int status;
  int picks[MAX_PICKS];
  int pick_count;
  long long total;
  long long subtotal;
  int prep;
  int slot;
} Box;

typedef struct Frame {
  char kind[12];
  int a;
  int b;
  int index;
  int prev_status;
  long long prev_subtotal;
  long long prev_total;
  int prev_slot;
} Frame;

typedef struct State {
  Dish dishes[MAX_DISHES];
  int dish_count;
  Box boxes[MAX_BOXES];
  int box_count;
  Frame history[MAX_HISTORY];
  int history_count;
} State;

bool parse_int_token(const char *tok, long long *out);
bool is_valid_name(const char *tok);
bool in_range(long long value, long long low, long long high);
int split_command(char *line, Tokens *toks);
bool check_arity(const Tokens *toks, int expected);

void init_state(State *state);
Dish *find_dish(State *state, long long dish_id);
Box *find_box(State *state, long long box_id);
const char *status_name(int status);
int pick_index(const Box *box, long long dish_id);
bool remove_dish(State *state, long long dish_id);
bool remove_box(State *state, long long box_id);
bool dish_capacity(State *state);
bool box_capacity(State *state);
Dish *make_dish(State *state, int dish_id, const char *restaurant, int prep,
                int price, int cals);
Box *make_box(State *state, int box_id, const char *user, int day);

const char *add_dish(State *state, const Tokens *toks);
const char *add_box(State *state, const Tokens *toks);
const char *pick_dish(State *state, const Tokens *toks);
const char *drop_dish(State *state, const Tokens *toks);
const char *confirm_box(State *state, const Tokens *toks);
const char *cancel_box(State *state, const Tokens *toks);

void record_frame(State *state, const Frame *frame);
int stack_depth(State *state);
const char *undo_last(State *state);

int resolve_status(const char *tok);
void status_counts(State *state, int counts[3]);
int select_boxes(State *state, int status, Box **out, int max_out);
void format_box_row(const Box *box, char *buffer, size_t cap);
long long box_pick_total(State *state, int status);

int confirmed_boxes(State *state, Box **out, int max_out);
int rank_confirmed(State *state, int limit, Box **out, int max_out);
void slot_load(State *state, int slots[7]);

long long confirmed_revenue(State *state);
long long average_ticket(long long revenue, int confirmed);
int top_dish_id(State *state);
void slot_histogram(State *state, int slots[7]);
void format_stats(State *state, char *line1, size_t cap1, char *line2,
                  size_t cap2, char *line3, size_t cap3);

#endif
