#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_ID_LEN 16
#define MAX_PATH_LEN 200
#define MAX_TOKENS 16
#define TOKEN_LEN 224
#define DEFAULT_CAPACITY 100000LL
#define MAX_SIZE 1000000000000LL
#define MAX_COUNT 1000000000LL

typedef struct {
    char id[MAX_ID_LEN + 1];
    long long size;
    char path[MAX_PATH_LEN + 1];
    char ext[MAX_PATH_LEN + 1];
    long long seq;
} Record;

typedef struct {
    Record *items;
    int count;
    int cap;
    long long limit;
    long long order;
} Store;

typedef struct {
    char action[8];
    char id[MAX_ID_LEN + 1];
    long long size;
    char path[MAX_PATH_LEN + 1];
} Action;

typedef struct {
    Action *items;
    int count;
    int cap;
} History;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    char **items;
    int count;
    int cap;
} Lines;

/* parser helpers */
bool is_digit(char ch);
bool is_alpha(char ch);
bool is_alnum(char ch);
void tokens_split(const char *line, Tokens *out);
void tokens_tail(const Tokens *in, Tokens *out);
bool parse_integer(const char *text, long long *out);
bool parse_size(const char *text, long long *out);
bool parse_count(const char *text, long long *out);
bool valid_id(const char *text);
bool valid_path(const char *text);
void extract_ext(const char *path, char *out);
void lines_init(Lines *lines);
void lines_free(Lines *lines);
void lines_push(Lines *lines, const char *text);
void lines_pushf(Lines *lines, const char *fmt, ...);

/* store */
void store_init(Store *store);
void store_free(Store *store);
int store_count(const Store *store);
int store_find(const Store *store, const char *fid);
int store_is_full(const Store *store);
int store_insert(Store *store, const char *fid, long long size, const char *path);
int store_restore(Store *store, const char *fid, long long size, const char *path);
int store_remove(Store *store, const char *fid, Record *removed);
int store_update_size(Store *store, const char *fid, long long size, long long *previous);
void store_set_capacity(Store *store, long long capacity);
long long store_total(const Store *store);

/* history */
void history_init(History *hist);
void history_free(History *hist);
int history_depth(const History *hist);
void history_record(History *hist, const char *action, const char *fid,
                    long long size, const char *path);
int history_can_undo(const History *hist, long long steps);
int history_undo(History *hist, Store *store, long long steps, Lines *out);

/* mutations */
void cmd_add(Store *store, History *hist, const Tokens *args, Lines *out);
void cmd_update(Store *store, History *hist, const Tokens *args, Lines *out);
void cmd_del(Store *store, History *hist, const Tokens *args, Lines *out);
void cmd_cap(Store *store, History *hist, const Tokens *args, Lines *out);
void cmd_undo(Store *store, History *hist, const Tokens *args, Lines *out);

/* query */
void cmd_get(Store *store, const Tokens *args, Lines *out);
void cmd_list(Store *store, const Tokens *args, Lines *out);
void cmd_top(Store *store, const Tokens *args, Lines *out);

/* ranking */
int record_cmp(const void *left, const void *right);
int sort_records(Record *records, int count);
int select_top(const Store *store, long long limit, Record *out);
void cmd_top_lines(const Store *store, long long limit, Lines *out);
long long rank_of(const Store *store, const char *fid);

/* analytics */
long long median_size(long long *sizes, int count);
void cmd_stats(Store *store, const Tokens *args, Lines *out);
void cmd_ext(Store *store, const Tokens *args, Lines *out);

/* main */
void dispatch_command(Store *store, History *hist, const Tokens *tokens, Lines *out);
int run_stream(void);

#endif
