#ifndef THREAT_APP_H
#define THREAT_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 4096
#define FIELD_MAX 64
#define TOKEN_MAX 16

typedef struct {
    char id[FIELD_MAX];
    int severity;
    int confidence;
    char source[FIELD_MAX];
    int status;
} Threat;

typedef struct {
    char kind[16];
    Threat snapshot;
} Action;

typedef struct {
    Threat items[CAPACITY];
    int count;
} Store;

typedef struct {
    Action actions[CAPACITY];
    int count;
} History;

void copy_field(char *destination, size_t capacity, const char *source);
void make_threat(Threat *record, const char *id, int severity, int confidence,
                 const char *source, int status);

void store_init(Store *store);
int store_count(const Store *store);
int store_full(const Store *store);
Threat *store_find(Store *store, const char *id);
int store_index_of(const Store *store, const char *id);
int store_insert(Store *store, const Threat *record);
int store_remove(Store *store, const char *id, Threat *removed);
int store_replace(Store *store, const char *id, const Threat *record);

void history_init(History *history);
void history_push(History *history, const char *kind, const Threat *snapshot);
int history_empty(const History *history);
int history_size(const History *history);
const Action *history_peek(const History *history);
int history_undo(Store *store, History *history, char *id_out, size_t capacity);

int split_tokens(char *line, char **tokens, int max_tokens);
int valid_id(const char *text);
int parse_int(const char *text, int *value, int minimum, int maximum);
int parse_status(const char *text);
const char *status_name(int code);
int exact_args(int actual, int expected);
int parse_sign(const char *text);

int mutations_dispatch(Store *store, History *history, const char *command,
                       int argc, char **argv, char *output, size_t capacity);

int query_matches(const Threat *record, int status_code, int minimum_severity);
void query_list(Store *store, int argc, char **argv);

int ranking_key(const Threat *left, const Threat *right);
void ranking_rank(Store *store, int argc, char **argv);

int analytics_mean_floor(int total, int count);
int analytics_median(const int *values, int count);
void analytics_stats(Store *store, int argc, char **argv);

#endif
