#ifndef CITY_APP_H
#define CITY_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUILDINGS 1024
#define MAX_DIM 80
#define MAX_LEVEL 5
#define MAX_BUDGET 5000000
#define MAX_HISTORY 100
#define INT_MAX_VALUE 2147483647
#define SERVED_RANGE 4

#define TYPE_RES 0
#define TYPE_COM 1
#define TYPE_IND 2
#define TYPE_PARK 3
#define TYPE_ROAD 4

extern const int COST[5];
extern const int UPKEEP[5];
extern const char *TYPE_NAMES[5];

typedef struct Building {
    int id;
    int type;
    int x;
    int y;
    int level;
} Building;

typedef struct City {
    int w;
    int h;
    long long budget;
    int tax;
    int tick;
    int next_id;
    long long total_rev;
    long long total_upk;
    Building *buildings;
    int count;
    int *grid;
} City;

typedef struct Metrics {
    long long pop;
    long long jobs;
    long long emp;
    long long happy;
    long long rev;
    long long upk;
    long long park;
    long long pol;
} Metrics;

typedef struct Pair {
    const Building *item;
    long long value;
} Pair;

typedef struct History {
    City frames[MAX_HISTORY];
    int depth;
} History;

int parse_int_strict(const char *text, int *value);
int parse_type(const char *text);
int in_range(int value, int low, int high);

void city_init(City *c, int w, int h, long long budget, int tax);
void city_free(City *c);
void city_copy(City *dst, const City *src);
int city_cell(const City *c, int x, int y);
Building *city_find(City *c, int id);
Building *city_add(City *c, int type, int x, int y, int level);
int city_remove(City *c, int id);
int *road_distances(const City *c);
int building_distance(const City *c, const int *dist, const Building *b);

long long upkeep_of(const Building *b);
void unit_outputs(const Building *b, int served, long long *pop, long long *jobs,
                  long long *park, long long *pol);
long long contribution(const Building *b, int served);
void compute_metrics(const City *c, const int *dist, Metrics *m);
long long city_score(const Metrics *m, long long budget);
void do_stats(const City *c);
const char *type_label(int code);

int do_init(char **args, int argc, City *city);
int do_build(City *c, char **args, int argc);
int do_upgrade(City *c, char **args, int argc);
int do_demolish(City *c, char **args, int argc);
int do_step(City *c, char **args, int argc);

void history_clear(History *h);
void history_record(History *h, const City *c);
int history_rollback(History *h, City *c);

void building_line(const City *c, const int *dist, const Building *b);
int do_query(City *c, char **args, int argc);
int do_list(City *c, char **args, int argc);

int do_rank(City *c, char **args, int argc);

#endif
