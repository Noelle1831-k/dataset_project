#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 64
#define MAX_TOKENS 16
#define NAME_MAX 25
#define MAX_HIST 2000

typedef struct {
    int cid;
    char name[NAME_MAX];
    int grip;
    int power;
    int damage;
    int runs;
    long long best;
} Car;

typedef struct {
    int inited;
    int base;
    int segments;
    long long runs;
    int count;
    Car cars[MAX_CARS];
} World;

typedef struct {
    World snaps[MAX_HIST];
    int depth;
} History;

typedef struct {
    long long score;
    long long best;
    int damage;
    long long combo;
    int links;
} RunResult;

typedef struct {
    int cars;
    long long runs;
    long long total;
    long long mean;
    long long median;
    long long peak;
    int damaged;
} Stats;

/* parser */
int split_tokens(char *line, char **toks, int max_tokens);
int to_int(const char *tok, long long *out);
int in_range(long long value, long long lo, long long hi);
int is_name(const char *tok);
long long tdiv(long long num, long long den);

/* store */
void world_init(World *w);
void world_reset(World *w, int base, int segments);
Car *world_find(World *w, int cid);
const Car *world_find_const(const World *w, int cid);
Car *world_add(World *w, int cid, const char *name, int grip, int power);
int world_ids(const World *w, int *out);
int world_damaged(const World *w);

/* mutations */
RunResult simulate_run(World *w, Car *car, int speed, int entry, int drift);
void apply_upgrade(Car *car, int grip_delta, int power_delta);

/* history */
void hist_clear(History *h);
void hist_push(History *h, const World *w);
int hist_depth(const History *h);
int hist_rollback(History *h, World *w, int k);

/* ranking */
void ranked_cars(const World *w, const Car **out, int *n);
const Car *leader_car(const World *w);

/* query */
void car_line(const Car *car, char *buf, size_t cap);
void print_car(const Car *car);
void print_listing(const World *w, int limit);
void print_car_lines(const World *w);

/* analytics */
long long median_of(long long *values, int n);
void build_stats(const World *w, Stats *out);
void stats_line(const Stats *s, char *buf, size_t cap);

#endif
