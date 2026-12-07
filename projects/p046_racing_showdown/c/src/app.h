#ifndef RACING_SHOWDOWN_APP_H
#define RACING_SHOWDOWN_APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 12
#define ID_BUF 13
#define CLASS_BUF 10
#define MAX_TOKENS 8
#define TOKEN_BUF 64
#define MAX_CARS 256

typedef struct {
    char items[MAX_TOKENS][TOKEN_BUF];
    size_t count;
} ArgList;

typedef struct {
    long long power;
    long long grip;
    long long mass;
} Eff;

typedef struct {
    char id[ID_BUF];
    char klass[CLASS_BUF];
    long long power;
    long long grip;
    long long weight;
    long long level;
    long long slots;
} Car;

typedef struct {
    char id[ID_BUF];
    long long time;
    long long score;
    long long dist;
} RaceEntry;

typedef struct {
    Car *cars;
    size_t car_count;
    size_t car_cap;
    RaceEntry *races;
    size_t race_count;
    size_t race_cap;
} Garage;

typedef struct {
    char action[16];
    char id[ID_BUF];
    long long prev;
    long long power;
    long long grip;
    long long slots;
} Record;

typedef struct {
    Record *items;
    size_t count;
    size_t cap;
} Timeline;

typedef struct {
    char text[256];
    bool has_record;
    Record record;
} Outcome;

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} Buffer;

size_t tokenize(const char *line, ArgList *out);
bool parse_int(const char *text, long long *out);
bool valid_id(const char *text);
bool valid_class(const char *text);
bool valid_feat(const char *text);
bool in_range(long long value, long long low, long long high);
void upper_copy(char *dst, const char *src);
void outcome_error(Outcome *out, const char *code);

Eff car_effective(const Car *car);
const char *build_car(const ArgList *args, Car *out);
Car *garage_get(Garage *garage, const char *cid);
bool garage_insert(Garage *garage, const Car *car);
bool garage_remove(Garage *garage, const char *cid);
size_t garage_drop_races(Garage *garage, const char *cid);
bool garage_pop_race(Garage *garage, RaceEntry *out);
bool garage_add_race(Garage *garage, const RaceEntry *entry);
size_t garage_sorted_cars(const Garage *garage, Car **dst, size_t cap);
void garage_totals(const Garage *garage, long long *cars, long long *races,
                   long long *upgrades, long long *feats);
void garage_free(Garage *garage);

void simulate(const Car *car, long long track, long long obstacles,
              long long powerups, long long *ticks, long long *score,
              long long *dist);
void cmd_car(Garage *garage, const ArgList *args, Outcome *out);
void cmd_upgrade(Garage *garage, const ArgList *args, Outcome *out);
void cmd_race(Garage *garage, const ArgList *args, Outcome *out);
void cmd_feat(Garage *garage, const ArgList *args, Outcome *out);

void timeline_push(Timeline *timeline, const Outcome *outcome);
const char *timeline_undo(Timeline *timeline, Garage *garage);
void timeline_free(Timeline *timeline);

void cmd_list(Garage *garage, const ArgList *args, Buffer *out);
void cmd_rank(Garage *garage, const ArgList *args, Buffer *out);
void cmd_stats(Garage *garage, const ArgList *args, Buffer *out);

void buffer_init(Buffer *buf);
void buffer_append(Buffer *buf, const char *text);
void buffer_appendf(Buffer *buf, const char *fmt, ...);
void buffer_free(Buffer *buf);

void dispatch(Garage *garage, Timeline *timeline, const char *verb,
              const ArgList *args, Buffer *out);

#endif
