#ifndef TURBO_RALLY_APP_H
#define TURBO_RALLY_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 48
#define SEGMENT_METRES 100
#define HISTORY_LIMIT 32
#define MAX_ID 16
#define MAX_NAME 20
#define INT_TEXT_MAX 12
#define TOKEN_MAX 32
#define MAX_TOKENS 8
#define OUT_MAX 64
#define OUT_WIDTH 192

#define READY 0
#define RACING 1
#define FINISHED 2
#define RETIRED 3

#define ERR_ARGS "ERR ARGS"
#define ERR_CMD "ERR CMD"
#define ERR_NUM "ERR NUM"
#define ERR_ID "ERR ID"
#define ERR_RANGE "ERR RANGE"
#define ERR_TIRE "ERR TIRE"
#define ERR_STATE "ERR STATE"
#define ERR_DUP "ERR DUP"
#define ERR_FULL "ERR FULL"
#define ERR_NOENT "ERR NOENT"
#define ERR_RETIRED "ERR RETIRED"
#define ERR_FINISHED "ERR FINISHED"
#define ERR_EMPTY "ERR EMPTY"
#define ERR_SURFACE "ERR SURFACE"
#define ERR_WEATHER "ERR WEATHER"

typedef struct {
    char vid[MAX_ID + 1];
    char name[MAX_NAME + 1];
    int power;
    int mass;
    int tire;
    int damage;
    int done;
    int total_ms;
    int status;
} Vehicle;

typedef struct {
    int initialized;
    int surface;
    int weather;
    int length;
    Vehicle vehicles[CAPACITY];
    int count;
} Store;

typedef struct {
    Store snaps[HISTORY_LIMIT];
    int count;
    int limit;
} History;

typedef struct {
    char word[MAX_TOKENS][TOKEN_MAX];
    int count;
} Tokens;

typedef struct {
    char line[OUT_MAX][OUT_WIDTH];
    int count;
} Out;

typedef struct {
    int mean;
    int median;
    int best;
    int worst;
    char best_vid[MAX_ID + 1];
} TimeStats;

void copy_word(char *dst, size_t cap, const char *src);
void out_reset(Out *out);
void out_line(Out *out, const char *text);

int tokenize(const char *line, Tokens *tokens);
int parse_integer(const char *text, int *out);
int in_range(int value, int low, int high);
int parse_word(const char *text, int limit);
int lookup(const char *const *table, int count, const char *word);
int parse_count(const Tokens *tokens, int least, int most);
int clamp_int(int value, int low, int high);

void store_init(Store *store);
void store_reset(Store *store);
int store_stage_seed(const Store *store);
int store_segments_cap(const Store *store);
int store_find(const Store *store, const char *vid);
int store_add(Store *store, const Vehicle *vehicle);
int store_remove(Store *store, const char *vid);
int seed_hash(const char *vid);

int grip_for(const Store *store, int tire);
int hazard_rate(const Store *store);
int lcg_next(int seed);
int segment_seed(const Store *store, const char *vid, int number);
int base_speed(int power, int mass);
int do_init(Store *store, const Tokens *tokens, Out *out);
int do_add(Store *store, const Tokens *tokens, Out *out);
int do_del(Store *store, const Tokens *tokens, Out *out);
int do_run(Store *store, const Tokens *tokens, Out *out);

void history_init(History *history);
void history_push(History *history, const Store *store);
void history_drop(History *history);
int history_rollback(History *history, Store *store, int steps);
int do_undo(Store *store, History *history, const Tokens *tokens, Out *out);

const char *status_name(const Vehicle *vehicle);
int is_active(const Vehicle *vehicle);
int progress_of(const Vehicle *vehicle, int cap);
void describe(const Vehicle *vehicle, char *buf, size_t cap);
int do_query(Store *store, const Tokens *tokens, Out *out);
int list_ready(const Store *store, Out *out);
int retired_count(const Store *store);

int rank_less(const Vehicle *left, const Vehicle *right);
int ordered(const Store *store, Vehicle *out, int max);
int top_rows(const Store *store, int limit, Vehicle *out, int max);
void format_row(int position, const Vehicle *vehicle, char *buf, size_t cap);
int do_rank(Store *store, const Tokens *tokens, Out *out);
int finished_rows(const Store *store, Vehicle *out, int max);

int count_status(const Store *store, int code);
int total_damage(const Store *store);
int floor_mean(const int *values, int n);
int lower_median(const int *values, int n);
TimeStats time_stats(const Store *store);
void format_stats(const Store *store, Out *out);
int do_stats(Store *store, const Tokens *tokens, Out *out);
void summary(const Store *store, char *buf, size_t cap);

#endif
