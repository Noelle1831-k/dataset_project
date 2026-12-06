#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 64
#define MAX_NAME 64
#define MAX_PLAN 16
#define MAX_TOKENS 20
#define MAX_DEPTH 4096

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    char plan[MAX_PLAN];
    long long age;
    long long adh;
    long long phy;
    long long fol;
} Patient;

typedef struct {
    Patient *items;
    int count;
    int cap;
} Store;

typedef struct {
    char kind[8];
    char id[MAX_ID];
    int has_record;
    Patient record;
} Entry;

typedef struct {
    Entry *items;
    int count;
    int cap;
    long long dropped;
} History;

typedef struct {
    char plan[MAX_PLAN];
    char field[16];
    char op[8];
    long long value;
} Filter;

#define LOW_AGE 0
#define HIGH_AGE 130
#define LOW_BP 0
#define HIGH_BP 10000

int tokenize(char *line, char *tokens[], int max_tokens);
int is_int_text(const char *text);
int to_int(const char *text, long long *out);
int in_range(long long value, long long low, long long high);
int valid_plan(const char *token);
int valid_kind(const char *token);
int valid_op(const char *token);
int valid_num_field(const char *token);
int valid_text_field(const char *token);
int compare_values(long long left, const char *op, long long right);

void store_init(Store *store);
void store_free(Store *store);
int store_has(Store *store, const char *pid);
Patient *store_get(Store *store, const char *pid);
int store_insert(Store *store, const Patient *record);
int store_remove(Store *store, const char *pid, Patient *out);
void store_sort_ids(Store *store);
Patient *store_records(Store *store);
int store_filter_plan(Store *store, const char *plan, Patient *out, int cap);
long long score_of(const Patient *record);
char tier_of(long long score);
long long field_value(const Patient *record, const char *field);

const char *cmd_add(Store *store, char *args[], int argc, Entry *entry);
const char *cmd_milestone(Store *store, char *args[], int argc, Entry *entry);
const char *cmd_update(Store *store, char *args[], int argc, Entry *entry);
const char *cmd_delete(Store *store, char *args[], int argc, Entry *entry);

void history_init(History *history);
void history_free(History *history);
void history_push(History *history, const Entry *entry);
const char *history_undo(History *history, Store *store);
int history_replay(History *history, Store *store, int times);

void run_query(Store *store, char *args[], int argc);
void run_rank(Store *store, char *args[], int argc);
void run_stats(Store *store, char *args[], int argc);

int rank_less(const Patient *a, const Patient *b, const char *field, int direction);
int top_k(Store *store, long long k, const char *field, Patient *out, int cap);

void dispatch(Store *store, History *history, char *tokens[], int count);

#endif
