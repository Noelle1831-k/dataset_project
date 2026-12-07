#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 17
#define MAX_CELL 17
#define MAX_DS 16
#define MAX_COLS 8
#define MAX_ROWS 256
#define MAX_HISTORY 16
#define MAX_TOKEN 64
#define MAX_TOKENS 16
#define OUT_CAP 2048
#define PAYLOAD_CAP 170000

typedef struct {
    char name[MAX_NAME];
    char type[8];
} Column;

typedef struct {
    char cells[MAX_COLS][MAX_CELL];
} Row;

typedef struct {
    char name[MAX_NAME];
    char fmt[8];
    int ncols;
    int nrows;
    Column cols[MAX_COLS];
    Row rows[MAX_ROWS];
} Dataset;

typedef struct {
    int nds;
    Dataset *ds;
} Snapshot;

typedef struct {
    int nds;
    Dataset datasets[MAX_DS];
    int hist_len;
    Snapshot hist[MAX_HISTORY];
} Store;

int tokenize_line(char *line, char tokens[MAX_TOKENS][MAX_TOKEN]);
bool valid_name(const char *tok);
bool valid_format(const char *tok);
bool valid_type(const char *tok);
bool parse_index(const char *tok, int *out);
bool parse_k(const char *tok, int *out);
bool coerce_cell(const char *raw, const char *ctype, char *out);

void store_init(Store *st);
Dataset *find_ds(Store *st, const char *name);
Dataset *create_ds(Store *st, const char *name, const char *fmt);
int find_col(const Dataset *ds, const char *name);
void add_col(Dataset *ds, const char *name, const char *type);
int add_row(Dataset *ds, char cells[MAX_COLS][MAX_CELL]);
const char *get_cell(const Dataset *ds, int ridx, int cidx);
void set_cell(Dataset *ds, int ridx, int cidx, const char *value);
int delete_row(Dataset *ds, int ridx);
void copy_dataset(Dataset *dst, const Dataset *src);

void cmd_ds(Store *st, char **argv, int argc, char *out);
void cmd_col(Store *st, char **argv, int argc, char *out);
void cmd_row(Store *st, char **argv, int argc, char *out);
void cmd_set(Store *st, char **argv, int argc, char *out);
void cmd_delrow(Store *st, char **argv, int argc, char *out);

void history_push(Store *st);
void cmd_undo(Store *st, char **argv, int argc, char *out);

uint32_t fnv1a(const char *text);
void cell_text(const Column *col, const char *raw, const char *fmt, char *out);
int select_cols(const Dataset *ds, const char *spec, int *indices);
void render_payload(const Dataset *ds, const char *fmt, const int *indices, int nsel, char *out);
void cmd_conv(Store *st, char **argv, int argc, char *out);

int compare_cells(const char *raw_a, const char *raw_b, const char *ctype, bool desc);
int order_rows(const Dataset *ds, int cidx, bool desc, int *indices);
bool parse_order(const char *tok, bool *desc);
void join_indices(const int *indices, int count, char *out);
void cmd_sort(Store *st, char **argv, int argc, char *out);
void cmd_top(Store *st, char **argv, int argc, char *out);

long long trunc_div(long long num, long long den);
int collect_ints(const Dataset *ds, long long *values, int *nulls);
long long median_of(long long *values, int count);
void cmd_stat(Store *st, char **argv, int argc, char *out);

void dispatch(Store *st, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out);

#endif
