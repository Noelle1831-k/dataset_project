#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[25];
    char dest[10];
    char freq[10];
    int priority;
    int size;
    int enabled;
    int last_day;
} Job;

typedef struct {
    Job *jobs;
    int count;
    int capacity;
} Store;

typedef struct {
    Store *items;
    int count;
    int capacity;
} History;

typedef struct {
    int count;
    int enabled;
    int total_size;
    int average;
    int local;
    int external;
    int cloud;
} Stats;

typedef int (*MutationFn)(Store *store, char **args, int argc, char *err);

void upper_copy(const char *text, char *out, size_t cap);
int parse_line(char *line, char *cmd, size_t cmd_cap, char **args, int *argc);
int parse_int_token(const char *text, int low, int high, int *value, char *err);
int parse_enum(const char *text, const char **allowed, int count,
               char *value, size_t cap, char *err);
int parse_name(const char *text, char *value, size_t cap, char *err);

void store_init(Store *store);
void store_free(Store *store);
void store_clone(Store *dst, const Store *src);
Job *store_find(Store *store, int job_id);
int store_insert(Store *store, const Job *job);
int store_remove(Store *store, int job_id);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const Store *store);
int history_undo(History *history, Store *store);
int history_depth(const History *history);

int add_job(Store *store, char **args, int argc, char *err);
int update_job(Store *store, char **args, int argc, char *err);
int delete_job(Store *store, char **args, int argc, char *err);
int toggle_job(Store *store, char **args, int argc, char *err);
int plan_jobs(Store *store, int day, int capacity, int *used,
              Job **runs, int max_runs);

int query_filter(Store *store, char **args, int argc, Job **out,
                 int max_out, int *out_count, char *err);
void query_print(Job **jobs, int count);

int rank_jobs(Store *store, const char *raw, Job **out, int max_out,
              int *out_count, char *err);
void ranking_print(Job **jobs, int count);
int is_due(const Job *job, int day);
Job **due_jobs(Store *store, int day, int *count);

Stats compute_stats(Store *store);
void stats_print(const Stats *stats);

#endif
