#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_ITEMS 512
#define MAX_HISTORY 4096
#define MAX_ID 32
#define MAX_TOKENS 16
#define MAX_LINE 1024
#define OUT_SIZE 65536

typedef struct {
    char id[MAX_ID];
    int field;
    int cost;
    int quality;
    int runs;
    int last;
} Item;

typedef struct {
    char kind[8];
    char id[MAX_ID];
    int cost;
    int quality;
    int runs;
    int last;
    int field;
} Action;

typedef struct {
    Item items[MAX_ITEMS];
    int item_count;
    Action history[MAX_HISTORY];
    int history_count;
} Store;

int split_line(char *line, char **tokens, int max_tokens);
int field_index(const char *text);
const char *field_name(int code);
int valid_id(const char *text);
int parse_bounded(const char *text, int low, int high, int *out);
void out_append(char *out, size_t cap, const char *fmt, ...);

Item *find_item(Store *store, const char *ident);
int add_item(Store *store, const Item *item);
int remove_item(Store *store, const char *ident);

void record_action(Store *store, const char *kind, const char *ident,
                   int cost, int quality, int runs, int last, int field);
void undo_last(Store *store, char *out, size_t cap);

void cmd_add(Store *store, int argc, char **argv, char *out, size_t cap);
void cmd_update(Store *store, int argc, char **argv, char *out, size_t cap);
void cmd_delete(Store *store, int argc, char **argv, char *out, size_t cap);
void cmd_run(Store *store, int argc, char **argv, char *out, size_t cap);
void cmd_query(Store *store, int argc, char **argv, char *out, size_t cap);
void cmd_rank(Store *store, int argc, char **argv, char *out, size_t cap);
void cmd_stats(Store *store, int argc, char **argv, char *out, size_t cap);
void dispatch(Store *store, int token_count, char **tokens, char *out, size_t cap);

#endif
