#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SETS 64
#define MAX_NAME 24
#define MAX_CAP 5000
#define MAX_VALUE 1000000
#define MIN_VALUE -1000000
#define ACT_NEW 1
#define ACT_ADD 2
#define ACT_DEL 3
#define ACT_SET 4
#define TOKEN_SIZE 64
#define MAX_TOKENS 16

typedef struct {
    char name[MAX_NAME + 1];
    int cap;
    long long *values;
    int len;
} Dataset;

typedef struct {
    int kind;
    int ds;
    int slot;
    long long old_value;
    long long new_value;
} Action;

typedef struct {
    Dataset sets[MAX_SETS];
    int nsets;
    Action *hist;
    int nhist;
    int hist_cap;
} App;

typedef struct {
    long long value;
    int count;
} FreqRow;

int split_ws(char *line, char tokens[][TOKEN_SIZE], int max_tokens);
bool parse_int_token(const char *tok, long long *out);
bool valid_name(const char *name);
bool parse_cap(const char *tok, long long *out);
bool parse_value(const char *tok, long long *out);
bool parse_positive(const char *tok, long long *out);

int find_ds(const App *app, const char *name);
int create_ds(App *app, const char *name, int cap);
void remove_ds(App *app, int index);
bool insert_at(Dataset *ds, int index, long long value);
bool remove_at(Dataset *ds, int index, long long *out);
bool set_at(Dataset *ds, int index, long long value, long long *out);

void do_new(App *app, const char *name, int cap);
void do_add(App *app, const char *name, long long value);
void do_del(App *app, const char *name, long long value);
void do_set(App *app, const char *name, int slot, long long value);

bool push_action(App *app, int kind, int ds, int slot, long long old_value, long long new_value);
bool undo_one(App *app);
int undo_many(App *app, int count);

int lower_bound(const long long *arr, int n, long long target);
int upper_bound(const long long *arr, int n, long long target);
void freq_table(const Dataset *ds, bool has_low, long long low, bool has_high, long long high,
                FreqRow **out_rows, int *out_n, long long *matched);
int find_first(const Dataset *ds, long long value);
int count_distinct(const Dataset *ds);

void ranked_entries(const Dataset *ds, FreqRow **out_rows, int *out_n);
void print_top(const Dataset *ds, const char *name, int count);

long long scaled_cents(long long num, long long den);
void format_cents(long long cents, char *out, size_t size);
void print_stats(const Dataset *ds, const char *name);

#endif
