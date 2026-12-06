#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>

#define ID_MIN 1
#define ID_MAX 999999
#define AMOUNT_MIN 100
#define AMOUNT_MAX 100000000
#define UNITS_MIN 1
#define UNITS_MAX 1000000
#define WORD_MIN 1
#define WORD_MAX 16
#define REGION_MAX 12
#define LIMIT_MIN 1
#define LIMIT_MAX 1000
#define MAX_RECORDS 512
#define MAX_HISTORY 4096
#define NAME_LEN 20
#define REGION_LEN 16
#define TOKEN_MAX 16

typedef struct {
    int id;
    char rep[NAME_LEN];
    char region[REGION_LEN];
    int amount;
    int units;
} Record;

typedef struct {
    Record items[MAX_RECORDS];
    int size;
    int peak_size;
} Store;

typedef struct {
    char op[8];
    int id;
    int amount;
    int units;
    Record rec;
} Action;

typedef struct {
    Action items[MAX_HISTORY];
    int size;
    int replays;
} History;

typedef struct {
    char rep[NAME_LEN];
    long long total;
    long long units;
    int count;
} RepRow;

typedef struct {
    int count;
    long long total;
    long long mean;
    int median;
    int max_value;
    int min_value;
    long long units;
    int reps;
} Stats;

extern jmp_buf g_error_env;
extern char g_error_code[16];

_Noreturn void fail(const char *code);
int split_tokens(char *line, char *tokens[], int max_tokens);
int parse_int(const char *token, int lo, int hi);
bool valid_word(const char *token, size_t max_len);
const char *parse_name(const char *token);
const char *parse_region(const char *token);
int parse_id(const char *token);
int parse_amount(const char *token);
int parse_units(const char *token);
int parse_limit(const char *token);
void need_argc(int argc, int expected);
void need_range(int argc, int low, int high);

Record make_record(int rid, const char *rep, const char *region, int amount, int units);
void store_init(Store *store);
int store_lower_bound(Store *store, int id);
int store_find(Store *store, int id);
bool store_has(Store *store, int id);
Record *store_require(Store *store, int id);
bool store_insert(Store *store, Record rec);
bool store_remove(Store *store, int id, Record *out);
bool store_replace(Store *store, int id, int amount, int units);

Action make_action(const char *op, int id, int amount, int units);
void history_init(History *history);
void history_push(History *history, Action action);
bool history_pop(History *history, Action *out);
const char *apply_inverse(Store *store, const Action *action);

void cmd_add(Store *store, History *history, int argc, char *argv[]);
void cmd_update(Store *store, History *history, int argc, char *argv[]);
void cmd_delete(Store *store, History *history, int argc, char *argv[]);
void cmd_undo(Store *store, History *history, int argc);

void cmd_get(Store *store, int argc, char *argv[]);
bool record_matches(const Record *rec, const char *region, bool has_range, int low, int high);
void cmd_list(Store *store, int argc, char *argv[]);

int aggregate_rows(Store *store, const char *region, RepRow *rows, int max_rows);
int compare_rows(const void *left, const void *right);
void cmd_rank(Store *store, int argc, char *argv[]);

long long integer_mean(long long total, int count);
int lower_median(const int *amounts, int count);
Stats compute_stats(Store *store, const char *region);
void cmd_stats(Store *store, int argc, char *argv[]);

void dispatch(Store *store, History *history, int argc, char *argv[]);
int run(void);

#endif
