#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LIMIT 16
#define IDX_LIMIT 1000
#define VAL_LIMIT 500
#define SAMPLE_CAP 50
#define HISTORY_CAP 32
#define TOKEN_CAP 16
#define LINE_CAP 4096

typedef struct {
    int index;
    int value;
} Sample;

typedef struct {
    char name[NAME_LIMIT + 1];
    char group[NAME_LIMIT + 1];
    Sample samples[SAMPLE_CAP];
    int count;
} Variable;

typedef struct {
    Variable *vars;
    int count;
    int cap;
} Store;

typedef struct {
    char command[8];
    Store state;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_CAP];
    int count;
} History;

typedef struct {
    char *data;
    int len;
    int cap;
} Buffer;

void buffer_init(Buffer *buf);
void buffer_free(Buffer *buf);
void buffer_text(Buffer *buf, const char *text);
void buffer_line(Buffer *buf, const char *text);
void buffer_format(Buffer *buf, const char *fmt, ...);

int tokenize(char *line, char **tokens);
void normalize_command(char *text);
int is_name(const char *text);
int scan_integer(const char *text, long long limit, long long *out);
int parse_index(const char *text, int *out);
int parse_value(const char *text, int *out);
int parse_positive(const char *text, int maximum, int *out);

int variable_count(const Variable *var);
int variable_find(const Variable *var, int index);
int variable_put(Variable *var, int index, int value);
int variable_drop(Variable *var, int index);
long long variable_sum(const Variable *var);
long long variable_squares(const Variable *var);
int variable_mean_milli(const Variable *var);
long long variable_var_num(const Variable *var);

void store_init(Store *store);
void store_free(Store *store);
Variable *store_lookup(Store *store, const char *name);
int store_create(Store *store, const char *name, const char *group);
Variable *store_ordered(Store *store, int *out_count);
int store_total_samples(Store *store);
Store store_snapshot(const Store *store);
void store_restore(Store *store, Store *snapshot);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const char *command, Store *store);
int history_undo(History *history, Store *store, char *command_out);
int history_depth(History *history);

void command_var(Store *store, History *history, char **args, int argc,
                 Buffer *out);
void command_add(Store *store, History *history, char **args, int argc,
                 Buffer *out);
void command_del(Store *store, History *history, char **args, int argc,
                 Buffer *out);
void command_undo(Store *store, History *history, char **args, int argc,
                  Buffer *out);

void query_list(Store *store, char **args, int argc, Buffer *out);
void query_range(Store *store, char **args, int argc, Buffer *out);
void command_rank(Store *store, char **args, int argc, Buffer *out);

long long isqrt_ll(long long number);
const char *direction(long long rbp);
const char *strength(long long rbp);
void correlation(const Variable *first, const Variable *second,
                 long long *rbp_out, int *pairs_out);
void command_corr(Store *store, char **args, int argc, Buffer *out);
void command_stats(Store *store, char **args, int argc, Buffer *out);
void command_matrix(Store *store, char **args, int argc, Buffer *out);

void dispatch(Store *store, History *history, char **tokens, int count,
              Buffer *out);
int run_stream(void);

#endif
