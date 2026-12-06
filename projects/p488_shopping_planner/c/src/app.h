#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LISTS 256
#define MAX_ITEMS 2048
#define MAX_HISTORY 4096
#define MAX_TOKENS 20
#define INT_CAP 1000000000
#define NAME_MAX 24
#define CATEGORY_MAX 16
#define TOKEN_MAX 64

#define KIND_LIST_ADD 1
#define KIND_ITEM_ADD 2
#define KIND_ITEM_UPDATE 3
#define KIND_ITEM_REMOVE 4
#define KIND_CHECK 5

typedef struct {
    int id;
    char name[NAME_MAX + 1];
    int capacity;
} ShoppingList;

typedef struct {
    int id;
    int list_id;
    char name[NAME_MAX + 1];
    char category[CATEGORY_MAX + 1];
    int qty;
    long long price;
    int zone;
    int priority;
    int done;
} Item;

typedef struct {
    int kind;
    int item_id;
    int list_id;
    int qty;
    long long price;
    int priority;
    Item record;
} HistoryEntry;

typedef struct {
    int status;
    int value;
} ParseResult;

extern ShoppingList g_lists[MAX_LISTS];
extern int g_list_count;
extern Item g_items[MAX_ITEMS];
extern int g_item_count;
extern HistoryEntry g_undo[MAX_HISTORY];
extern int g_undo_count;

/* parser.c */
int split_ws(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
ParseResult parse_int(const char *token, int low, int high);
int valid_word(const char *token, int max_len);
int require_int(const char *token, int low, int high, int *ok);
int require_capacity(const char *token, int *ok);
int require_zone(const char *token, int *ok);
int require_priority(const char *token, int *ok);

/* store.c */
void reset_store(void);
ShoppingList *find_list(int list_id);
Item *find_item(int item_id);
int list_index(int list_id);
int item_index(int item_id);
int add_list(int list_id, const char *name, int capacity);
int add_item(const Item *record);
int remove_item(int item_id);
int remove_list(int list_id);
int count_in_list(int list_id);
int collect_items(int list_id, Item *out, int max_out);

/* mutations.c */
void handle_list_add(char tokens[][TOKEN_MAX], int count);
void handle_item_add(char tokens[][TOKEN_MAX], int count);
void handle_item_update(char tokens[][TOKEN_MAX], int count);
void handle_item_remove(char tokens[][TOKEN_MAX], int count);
void handle_check(char tokens[][TOKEN_MAX], int count);

/* history.c */
void reset_history(void);
void push_list_add(int list_id);
void push_item_add(int item_id);
void push_item_update(const Item *item);
void push_item_remove(const Item *item);
void push_check(int item_id);
void undo_command(void);

/* query.c */
int unchecked_of(int list_id, Item *out, int max_out);
int route_key_less(const Item *left, const Item *right, int current_zone);
int plan_route(int list_id, int *out_ids, int max_out, long long *distance);
void handle_route(char tokens[][TOKEN_MAX], int count);
void handle_filter(char tokens[][TOKEN_MAX], int count);

/* ranking.c */
long long line_cost(const Item *item);
int ranked_unchecked(int list_id, Item *out, int max_out);
void handle_top(char tokens[][TOKEN_MAX], int count);

/* analytics.c */
long long line_discount(const Item *item);
void handle_total(char tokens[][TOKEN_MAX], int count);
void handle_stats(char tokens[][TOKEN_MAX], int count);

#endif
