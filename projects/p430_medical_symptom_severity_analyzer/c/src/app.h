#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 2048
#define MAX_ACTIONS 4096
#define MAX_SYM_LEN 16
#define SYM_SIZE 20
#define TOKEN_LEN 64
#define MAX_TOKENS 16
#define KIND_LOG 1
#define KIND_UPDATE 2
#define KIND_DELETE 3

typedef struct {
    int id;
    char sym[SYM_SIZE];
    int day;
    int severity;
    int duration;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int size;
    int next_id;
} Store;

typedef struct {
    int kind;
    Record rec;
} Action;

typedef struct {
    Action actions[MAX_ACTIONS];
    int size;
} History;

typedef struct {
    bool ok;
    const char *error;
    int kind;
    Record rec;
} MutationResult;

typedef struct {
    bool ok;
    const char *error;
    int kind;
    int id;
} UndoResult;

bool parse_integer(const char *text, int *value);
bool is_sym(const char *text);
bool valid_day(int value);
bool valid_severity(int value);
bool valid_duration(int value);
int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);

void store_init(Store *store);
Record *store_find_id(Store *store, int record_id);
Record *store_find_pair(Store *store, const char *sym, int day);
bool store_add(Store *store, const char *sym, int day, int severity,
               int duration, Record *out);
bool store_remove_id(Store *store, int record_id);
bool store_replace(Store *store, const Record *rec);
bool store_restore(Store *store, const Record *rec);
int store_sorted(Store *store, Record *out, int max_records);
int store_matching(Store *store, const char *sym, Record *out, int max_records);

MutationResult create_record(Store *store, const char *sym, int day,
                             int severity, int duration);
MutationResult update_record(Store *store, int record_id, int severity,
                             int duration);
MutationResult delete_record(Store *store, int record_id);

void history_record(History *history, int kind, const Record *rec);
UndoResult history_undo(History *history, Store *store);

int lower_bound_day(const Record *rows, int count, int target);
int filter_range(Store *store, const char *sym, int start_day, int end_day,
                 Record *out, int max_records);

int rank_records(Store *store, int limit, const char *sym, Record *out,
                 int max_records);

int severity_median_x100(const int *values, int count);
void compute_stats(Store *store, const char *sym, char *out, int out_size);

void handle_command(char tokens[][TOKEN_LEN], int count, Store *store,
                    History *history);
const char *kind_name(int kind);

#endif
