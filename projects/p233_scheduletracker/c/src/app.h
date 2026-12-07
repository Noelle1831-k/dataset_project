#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 2048
#define MAX_HISTORY 256
#define MAX_LINE 4096
#define MAX_TOKENS 32
#define MAX_ID 16
#define MAX_TITLE 20
#define MAX_DAY 6
#define MAX_END 1440
#define MAX_DUR 1440
#define MAX_PRIO 100

typedef struct {
  char id[MAX_ID + 1];
  char title[MAX_TITLE + 1];
  long long day;
  long long start;
  long long dur;
  long long prio;
  int done;
} Task;

typedef struct {
  Task items[MAX_TASKS];
  int count;
} Store;

typedef struct {
  char kind[8];
  Task task;
} HistoryEntry;

typedef struct {
  HistoryEntry items[MAX_HISTORY];
  int count;
} History;

extern char g_error[12];

void set_error(const char *code);
int tokenize_line(char *line, char **tokens, int max_tokens);
int is_int_token(const char *text);
long long parse_integer(const char *text, int *ok);
int valid_id(const char *text);
int valid_title(const char *text);
void upper_copy(const char *src, char *dst);
int check_day(long long value);
int check_span(long long start, long long dur);
int check_prio(long long value);
int parse_status(const char *text, int *ok);

void store_init(Store *store);
Task *store_find(Store *store, const char *task_id);
int store_add(Store *store, const Task *task);
int store_remove(Store *store, const char *task_id);
int store_size(const Store *store);
int store_all_sorted(const Store *store, Task *out);
int store_day_sorted(const Store *store, long long day, Task *out);

void history_init(History *history);
void history_record(History *history, const char *kind, const Task *task);
int history_undo(History *history, Store *store, long long count);
int undo_count(char **args, int argc, long long *value);
int history_depth(const History *history);

int add_task(Store *store, History *history, char **args, int argc,
             char *out, size_t out_size);
int update_task(Store *store, History *history, char **args, int argc,
                char *out, size_t out_size);
int delete_task(Store *store, History *history, char **args, int argc,
                char *out, size_t out_size);

void format_task(const Task *task, char *out, size_t out_size);
int query_day(Store *store, char **args, int argc);
long long score_of(const Task *task);
int rank_top(Store *store, char **args, int argc);
int plan_day(Store *store, char **args, int argc);
long long median_of(long long *values, int count);
long long busiest_day(Store *store);
int print_stats(Store *store);

int run(FILE *input);

#endif
