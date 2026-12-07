#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 20
#define MILE_CAP 2000000000LL
#define COST_CAP 1000000000000LL

typedef struct {
    long long seq;
    long long mileage;
    long long cost;
    char stype[8];
} Event;

typedef struct {
    char vid[ID_MAX + 1];
    long long interval;
    long long odometer;
    long long last_service;
    long long next_due;
    long long total_cost;
    long long service_count;
    Event *events;
    int event_count;
    int event_cap;
} Vehicle;

typedef struct {
    char kind[8];
    char vid[ID_MAX + 1];
    long long odometer;
    long long last_service;
    long long next_due;
    long long total_cost;
    long long event_count;
} Action;

typedef struct {
    Vehicle *vehicles;
    int count;
    int cap;
    Action *actions;
    int action_count;
    int action_cap;
    long long next_seq;
} Store;

typedef struct {
    bool is_error;
    bool is_quit;
    char cmd[16];
    char err[8];
    char vid[ID_MAX + 1];
    char stype[8];
    long long a;
    long long b;
} Parsed;

typedef struct {
    long long remaining;
    char vid[ID_MAX + 1];
    long long next_due;
} DueRow;

typedef struct {
    long long rank;
    char vid[ID_MAX + 1];
    long long metric;
    long long total_cost;
    long long count;
} RankRow;

typedef struct {
    long long count;
    long long total;
    long long average;
    long long median;
    char last_type[8];
} HistorySummary;

typedef struct {
    long long events;
    long long cost;
    long long average;
} FleetSummary;

bool split_line(char *line, char **tokens, int max_tokens, int *out_count);
bool valid_id(const char *text);
bool parse_integer(const char *text, long long *value);
bool integer_range(const char *text, long long low, long long high,
                   long long *value, char *err);
Parsed parse_command(char **tokens, int count);

void store_init(Store *store);
void store_free(Store *store);
Vehicle *store_find(Store *store, const char *vid);
Vehicle *store_create(Store *store, const char *vid, long long interval,
                      long long odo);
bool store_remove(Store *store, const char *vid);
Vehicle *store_at(Store *store, int index);
int store_count(const Store *store);
long long store_next_seq(Store *store);

const char *add_vehicle(Store *store, const Parsed *args, Vehicle **out);
const char *service_vehicle(Store *store, const Parsed *args, Vehicle **out);
const char *drive_vehicle(Store *store, const Parsed *args, Vehicle **out);
const char *due_status(const Vehicle *vehicle);

void record_add(Store *store, const Vehicle *vehicle);
void record_service(Store *store, const Vehicle *vehicle);
void record_drive(Store *store, const Vehicle *vehicle);
const char *undo(Store *store);

DueRow *due_list(Store *store, long long window, int *out_count);
Event *history_rows(const Vehicle *vehicle, int *out_count);

RankRow *ranked_rows(Store *store, long long top, int *out_count);
RankRow rank_row(long long rank, Vehicle *vehicle);

long long median_cost(const Vehicle *vehicle);
HistorySummary history_summary(const Vehicle *vehicle);
void history_header(const Vehicle *vehicle, char *out, size_t cap);
FleetSummary fleet_summary(Store *store);
void rank_header(int shown, Store *store, char *out, size_t cap);

#endif
