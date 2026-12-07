#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1024
#define MAX_GOALS 64
#define MAX_HISTORY 1000
#define MAX_CAT 16
#define MAX_TOKEN 32
#define MAX_TOKENS 10
#define MAX_LINE 2048
#define MAX_PARSE 1000000000000000LL
#define MAX_MONEY 1000000000LL

typedef struct {
    int id;
    char kind;
    char cat[MAX_CAT];
    long long cents;
    int day;
} Item;

typedef struct {
    char cat[MAX_CAT];
    long long limit;
} Goal;

typedef struct {
    int tag;
    int id;
    long long old_cents;
    int old_day;
    char cat[MAX_CAT];
    int had_goal;
    long long old_limit;
    Item snapshot;
} HistRecord;

typedef struct {
    Item items[MAX_ITEMS];
    int n_items;
    Goal goals[MAX_GOALS];
    int n_goals;
    HistRecord hist[MAX_HISTORY];
    int n_hist;
} Store;

int tokenize_line(const char *line, char tokens[][MAX_TOKEN]);
long long parse_integer(const char *text);
char parse_kind(const char *text);
int valid_cat(const char *text);
int valid_id(long long value);
int valid_amount(long long value);
int valid_day(long long value);
int valid_limit(long long value);

Item *store_find(Store *st, int id);
int store_add(Store *st, const Item *item);
int store_remove(Store *st, int id, Item *removed);
int goal_index(Store *st, const char *cat);
long long goal_limit(Store *st, const char *cat);
int set_goal(Store *st, const char *cat, long long limit);
void remove_goal(Store *st, const char *cat);
long long spent_for_cat(Store *st, const char *cat);

int push_history(Store *st, const HistRecord *record);
void handle_undo(Store *st);

void handle_add(Store *st, char tokens[][MAX_TOKEN], int count);
void handle_upd(Store *st, char tokens[][MAX_TOKEN], int count);
void handle_del(Store *st, char tokens[][MAX_TOKEN], int count);
void handle_goal(Store *st, char tokens[][MAX_TOKEN], int count);
void handle_list(Store *st, char tokens[][MAX_TOKEN], int count);
void handle_rank(Store *st, char tokens[][MAX_TOKEN], int count);
void handle_stats(Store *st);

#endif
