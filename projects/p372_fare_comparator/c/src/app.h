#ifndef APP_H
#define APP_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_PLANS 128
#define MAX_TRIPS 128
#define MAX_HISTORY 2048
#define MAX_LIMIT 50
#define MAX_TOKENS 16

typedef struct {
    char id[MAX_ID + 1];
    char mode[12];
    long long base;
    long long per_km;
    long long per_min;
    long long discount;
} Plan;

typedef struct {
    char id[MAX_ID + 1];
    long long distance;
    long long duration;
    long long passengers;
} Trip;

typedef struct {
    char kind[8];
    char id[MAX_ID + 1];
    bool has_plan;
    Plan plan;
} HistoryEntry;

typedef struct {
    Plan plans[MAX_PLANS];
    int plan_count;
    Trip trips[MAX_TRIPS];
    int trip_count;
} Store;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char trip_id[MAX_ID + 1];
    char mode[12];
    int limit;
    char error[16];
} CompareArgs;

typedef struct {
    char id[MAX_ID + 1];
    char mode[12];
    long long total;
} RankedRow;

typedef struct {
    long long public_count;
    long long rideshare_count;
    long long taxi_count;
} ModeCounts;

typedef struct {
    long long plans;
    long long trips;
    long long quotes;
    long long minimum;
    long long maximum;
    long long total;
    long long average;
    ModeCounts modes;
} Stats;

int tokenize_line(char *line, char *tokens[], int max_tokens);
bool valid_id(const char *text);
bool parse_ll(const char *text, long long low, long long high, long long *out);
bool normalize_mode(const char *text, char *out);
long long parse_limit(const char *text);
bool split_compare(char *tokens[], int count, CompareArgs *args);
void upper_copy(const char *text, char *out, int capacity);

int find_plan_index(Store *store, const char *id);
Plan *find_plan(Store *store, const char *id);
const char *put_plan(Store *store, const Plan *plan);
const char *remove_plan(Store *store, const char *id);
int find_trip_index(Store *store, const char *id);
Trip *find_trip(Store *store, const char *id);
const char *add_trip(Store *store, const Trip *trip);
const char *remove_trip(Store *store, const char *id);

const char *add_plan_command(Store *store, History *history, char *tokens[], int count);
const char *update_plan_command(Store *store, History *history, char *tokens[], int count);
const char *delete_plan_command(Store *store, History *history, char *tokens[], int count);
const char *add_trip_command(Store *store, History *history, char *tokens[], int count);
const char *parse_undo(char *tokens[], int count, long long *steps);

const char *history_record(History *history, const char *kind, const char *id, const Plan *plan);
const char *history_undo(Store *store, History *history, long long steps);

int visible_plans(Store *store, const char *mode, Plan *out);
int visible_trips(Store *store, Trip *out);
ModeCounts mode_counts(const Plan *plans, int count);
const char *parse_stats_mode(char *tokens[], int count, char *mode);

const char *compare_fares(Store *store, const CompareArgs *args, RankedRow *rows, int *row_count);
void ranks_with_ties(const RankedRow *rows, int count, int *ranks);
int best_row(const RankedRow *rows, int count);

long long ceil_div(long long value, long long divisor);
long long compute_total(const Plan *plan, const Trip *trip);
Stats summarize(Store *store, const char *mode);
void print_stats(const Stats *stats);
#endif
