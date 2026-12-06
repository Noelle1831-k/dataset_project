#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_CAP 32
#define MAXTOK 64
#define MAXARGS 16
#define MAX_CARS 512
#define MAX_TRACKS 512
#define MAX_RACES 512
#define MAX_FIELD 8
#define STACK_LIMIT 64

typedef long long ll;

typedef struct {
    char cid[ID_CAP];
    int speed;
    int accel;
    int handling;
    int mass;
    char owner[ID_CAP];
    int used;
} Car;

typedef struct {
    char tid[ID_CAP];
    int length;
    int grip;
    int corners;
    int used;
} Track;

typedef struct {
    char cid[ID_CAP];
    ll progress;
    int damage;
    int finished;
} RaceCar;

typedef struct {
    char rid[ID_CAP];
    char track[ID_CAP];
    int tick;
    int n;
    RaceCar cars[MAX_FIELD];
    int used;
} Race;

typedef struct {
    int capacity;
    int initialized;
    int car_count;
    int track_count;
    int race_count;
    Car cars[MAX_CARS];
    Track tracks[MAX_TRACKS];
    Race races[MAX_RACES];
} Store;

typedef struct {
    int depth;
    Store stack[STACK_LIMIT];
} History;

/* parser.c */
int tokens_split(const char *line, char tok[MAXARGS][MAXTOK]);
int ident_ok(const char *s);
int int_parse(const char *s, ll *out);
int uint_parse(const char *s, ll low, ll high, ll *out);
void upper_copy(char *dst, const char *src, int cap);

/* store.c */
void store_reset(Store *store, int capacity);
int car_put(Store *store, const Car *car);
int track_put(Store *store, const Track *track);
int race_put(Store *store, const Race *race);
Car *car_find(Store *store, const char *cid);
Track *track_find(Store *store, const char *tid);
Race *race_find(Store *store, const char *rid);

/* mutations.c */
int car_build(char tok[MAXARGS][MAXTOK], int n, Car *out, const char **err);
int track_build(char tok[MAXARGS][MAXTOK], int n, Track *out, const char **err);
int race_build(Store *store, char tok[MAXARGS][MAXTOK], int n,
               Race *out, const char **err);
ll effective_speed(const Car *car, const Track *track, int damage);
int damage_gain(const Car *car, const Track *track, ll eff);
RaceCar *advance_race(Store *store, Race *race, int steps);
RaceCar *leader_ptr(Race *race);

/* history.c */
void history_init(History *history);
void history_clear(History *history);
void history_push(History *history, const Store *store);
int history_depth(const History *history);
int history_undo(History *history, Store *store, int want);

/* query.c */
void query_handle(Store *store, char tok[MAXARGS][MAXTOK], int n, char *out, int cap);

/* ranking.c */
int rank_less(const RaceCar *a, const RaceCar *b);
int ranked_cars(Race *race, RaceCar *board[MAX_FIELD]);
int top_k(Race *race, int k, RaceCar *board[MAX_FIELD]);
RaceCar *leader_first(Race *race);

/* analytics.c */
void stats_line(const Race *race, char *out, int cap);

#endif
