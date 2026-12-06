#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REST 48
#define MAX_DISH 128
#define MAX_MENU 32
#define MAX_LINE 24
#define MAX_QTY 99
#define MAX_INT 2147483647
#define UNDO_DEPTH 40
#define MAX_TOK 16
#define TOK_CAP 32

typedef struct {
  char id[16];
  char name[24];
  int eta;
} Restaurant;

typedef struct {
  char id[16];
  char rid[16];
  char name[24];
  int price;
  int prep;
  int cal;
  char tag[16];
} Dish;

typedef struct {
  char did[16];
  int qty;
} Line;

typedef struct {
  char id[16];
  char rid[16];
  Line lines[MAX_LINE];
  int nlines;
  int has_sched;
  char mode[12];
  long long slot;
  long long fee;
  long long tax;
  long long total;
  int prep;
  long long ready;
} Menu;

typedef struct {
  Restaurant rest[MAX_REST];
  int nrest;
  Dish dish[MAX_DISH];
  int ndish;
  Menu menu[MAX_MENU];
  int nmenu;
} State;

typedef struct {
  State *items[UNDO_DEPTH];
  int depth;
} History;

typedef struct {
  char tok[MAX_TOK][TOK_CAP];
  int count;
} Tokens;

void copy_field(char *dst, size_t cap, const char *src);
void emit_err(const char *code);
int split_tokens(const char *line, Tokens *out);
int parse_int(const char *text, long long *value);
int valid_id(const char *text);
int valid_name(const char *text);
int valid_tag(const char *text);
int valid_mode(const char *text);

void state_init(State *st);
Restaurant *find_rest(State *st, const char *rid);
Dish *find_dish(State *st, const char *did);
Menu *find_menu(State *st, const char *mid);
Line *find_line(Menu *menu, const char *did);
int menu_items(const Menu *menu);
long long menu_subtotal(State *st, const Menu *menu);
int dish_count_of(State *st, const char *rid);
int query_tag_count(State *st, const char *rid, const char *tag);

int history_push(State *st, History *hist);
int history_undo(State *st, History *hist);
void history_free(History *hist);

void cmd_add_restaurant(State *st, History *hist, const Tokens *args);
void cmd_add_dish(State *st, History *hist, const Tokens *args);
void cmd_menu_add(State *st, History *hist, const Tokens *args);
void cmd_menu_drop(State *st, History *hist, const Tokens *args);
void cmd_schedule(State *st, History *hist, const Tokens *args);
void cmd_menu_show(State *st, History *hist, const Tokens *args);
void cmd_rank(State *st, History *hist, const Tokens *args);
void cmd_stats(State *st, History *hist, const Tokens *args);
void cmd_undo(State *st, History *hist, const Tokens *args);
Restaurant *top_restaurant(State *st, int *out_count);

#endif
