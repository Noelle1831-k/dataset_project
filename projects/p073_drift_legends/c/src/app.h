#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INT_LIMIT 2000000000LL
#define UNDO_DEPTH 48
#define RUN_LIMIT 512
#define MAX_CORNERS 8
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 32

typedef struct {
    const char *id;
    int grip;
    int power;
    int mass;
} Car;

typedef struct {
    int ideal_angle;
    int tightness;
} Corner;

typedef struct {
    const char *id;
    int bonus;
    int corner_count;
    Corner corners[MAX_CORNERS];
} Track;

typedef struct {
    char kind[8];
    long long score;
    int combo;
    int max_combo;
    int fuel;
    int drifts;
    int corner_index;
    int grip_bp;
    int power_bp;
    int weight_bp;
} Snapshot;

typedef struct {
    char car[16];
    char track[16];
    int fuel_cap;
    int fuel;
    int grip_bp;
    int power_bp;
    int weight_bp;
    long long score;
    int combo;
    int max_combo;
    int drifts;
    int corner_index;
    Snapshot history[UNDO_DEPTH];
    int history_count;
} Session;

typedef struct {
    int run_id;
    char car[16];
    char track[16];
    long long score;
    int drifts;
    int max_combo;
} Run;

typedef struct {
    Run runs[RUN_LIMIT];
    int run_count;
    int next_id;
} Garage;

typedef struct {
    Session session;
    int has_session;
    Garage garage;
} App;

typedef struct {
    int count;
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
} Line;

typedef struct {
    int ok;
    const char *err;
    long long gain;
    int combo;
    int cost;
} DriftResult;

typedef struct {
    int ok;
    const char *err;
} SetupResult;

typedef struct {
    int ok;
    const char *err;
    Run run;
} FinishResult;

typedef struct {
    int runs;
    long long total;
    long long mean;
    long long median;
    long long max;
    long long min;
    int top_combo;
    int cars;
    int tracks;
} Stats;

void split_line(const char *input, Line *line);
int parse_int(const char *tok, long long *out);
int parse_ints(const Line *line, long long *values);
int in_range(long long value, long long low, long long high);

const Car *find_car(const char *id);
const Track *find_track(const char *id);
Corner corner_at(const Track *track, int index);
void session_init(Session *session, const Car *car, const Track *track, int fuel);
void snapshot_take(const Session *session, const char *kind, Snapshot *out);
void history_push(Session *session, const Snapshot *record);
int garage_archive(Garage *garage, const Run *run, Run *out);
int garage_drop(Garage *garage, int run_id, Run *out);

DriftResult apply_drift(Session *session, const Car *car, const Track *track,
                        long long angle, long long speed, long long ticks);
SetupResult apply_setup(Session *session, long long grip_bp, long long power_bp,
                        long long weight_bp);
FinishResult finish_run(Session *session, Garage *garage, const Car *car, const Track *track);

int undo(Session *session, Snapshot *out);
int record_count(const Session *session);
int replay(Session *session, Snapshot *records, int count);

void format_state(const Session *session, const Track *track, char *out, size_t cap);
int filter_runs(const Run *runs, int count, const char *car_id, Run *out, int cap);
int count_distinct(const Run *runs, int count, int by_car);
long long total_score(const Run *runs, int count);

int rank_runs(const Run *runs, int count, int limit, Run *out);
void format_rank_header(int shown, char *out, size_t cap);
void format_rank_entry(int position, const Run *entry, char *out, size_t cap);

void compute_stats(const Run *runs, int count, Stats *stats);
void format_stats(const Stats *stats, char *out, size_t cap);

#endif
