#ifndef SCHEDULESYNC_APP_H
#define SCHEDULESYNC_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STORE_CAP 4096
#define HISTORY_CAP 256

typedef struct Task {
    long long ident;
    char title[33];
    int priority;
    int start;
    int duration;
    char tag[33];
} Task;

typedef struct Store {
    Task *items[STORE_CAP];
    int count;
} Store;

typedef struct HistoryEntry {
    char action[8];
    long long ident;
    int has_before;
    Task *before;
} HistoryEntry;

typedef struct History {
    HistoryEntry entries[HISTORY_CAP];
    int count;
} History;

typedef struct AddValues {
    long long ident;
    char title[33];
    int priority;
    int start;
    int duration;
    char tag[33];
} AddValues;

typedef struct UpdateValues {
    long long ident;
    int priority;
    int start;
    int duration;
} UpdateValues;

Task *task_create(long long ident, const char *title, int priority,
                  int start, int duration, const char *tag);
Task *task_clone(const Task *source);
void task_free(Task *task);

void store_init(Store *store);
bool store_has(Store *store, long long ident);
Task *store_get(Store *store, long long ident);
bool store_insert(Store *store, Task *task);
bool store_remove(Store *store, long long ident);
void store_replace(Store *store, Task *task);

void history_init(History *history);
void history_record(History *history, const char *action, long long ident,
                    const Task *before);
bool history_undo(History *history, Store *store, char *action, size_t cap,
                  long long *ident);

int tokenize_line(char *line, char **tokens, int capacity);
bool parse_long(const char *text, long long low, long long high,
                long long *value);
bool valid_word(const char *text, size_t limit);
bool parse_add(char **args, int nargs, AddValues *out);
bool parse_update(char **args, int nargs, UpdateValues *out);
bool parse_window(char **args, int nargs, long long *begin, long long *end);

void task_add(Store *store, History *history, const AddValues *values,
              char *out, size_t cap);
void task_update(Store *store, History *history, const UpdateValues *values,
                 char *out, size_t cap);
void task_delete(Store *store, History *history, long long ident,
                 char *out, size_t cap);
void task_rollback(Store *store, History *history, char *out, size_t cap);

int query_collect(Store *store, long long begin, long long end,
                  int min_priority, bool has_minimum, Task **rows, int cap);
void query_print(Store *store, FILE *out, long long begin, long long end,
                 int min_priority, bool has_minimum);
void ranking_print(Store *store, FILE *out, long long limit);
void report_print(Store *store, FILE *out, long long begin, long long end);

#endif
