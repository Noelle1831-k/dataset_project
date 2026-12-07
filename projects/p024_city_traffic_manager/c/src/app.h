#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 40
#define MAX_ROADS 400
#define MAX_SIGNALS 200
#define MAX_TOKENS 16

typedef long long ll;

typedef struct {
    char id[MAX_NAME];
    char src[MAX_NAME];
    char dst[MAX_NAME];
    ll cap;
    ll demand;
    ll cost;
    ll queue;
    ll flow;
    ll moved;
} Road;

typedef struct {
    char node[MAX_NAME];
    ll green;
    ll cycle;
} Signal;

typedef struct {
    bool initialized;
    ll budget;
    ll tick;
    Road roads[MAX_ROADS];
    int nroads;
    Signal signals[MAX_SIGNALS];
    int nsignals;
    ll arrived;
    ll moved;
    ll delay;
    ll peak;
} City;

typedef enum {
    ACT_ADD = 0,
    ACT_DROP = 1,
    ACT_SIGNAL = 2,
    ACT_STEP = 3
} ActionKind;

typedef struct {
    ActionKind kind;
    char id[MAX_NAME];
    ll cost;
    Road road;
    int index;
    ll refund;
    char node[MAX_NAME];
    bool had_prev;
    Signal prev;
    ll tick;
    ll arrived;
    ll moved;
    ll delay;
    ll peak;
    int nsnap;
    ll *queues;
    ll *flows;
    ll *moveds;
} Action;

typedef struct {
    Action *items;
    int count;
    int capacity;
} Recorder;

void city_init(City *city);
void road_init(Road *road);
ll total_queued(const City *city);
int road_index(const City *city, const char *id);
Road *find_road(City *city, const char *id);
Signal *find_signal(City *city, const char *node);
ll record_peak(City *city);

void rec_init(Recorder *rec);
void rec_free(Recorder *rec);
void record_add(Recorder *rec, const char *id, ll cost);
void record_drop(Recorder *rec, const Road *road, int index, ll refund);
void record_signal(Recorder *rec, const char *node, const Signal *prev);
void record_step(Recorder *rec, const City *city);
int undo(City *city, Recorder *rec);

int tokenize(char *line, char **tokens, int max);
bool parse_int(const char *token, ll *out);
bool parse_range(const char *token, ll low, ll high, ll *out);
bool is_name(const char *token);
ll floor_div(ll numerator, ll denominator);

const char *cmd_init(City *city, char **tokens, int ntok);
const char *cmd_add(City *city, char **tokens, int ntok, Recorder *rec);
const char *cmd_drop(City *city, char **tokens, int ntok, Recorder *rec);
const char *cmd_signal(City *city, char **tokens, int ntok, Recorder *rec);
const char *cmd_step(City *city, char **tokens, int ntok, Recorder *rec);

void print_road(const Road *road);
int collect_matching(const City *city, const char *node, ll min_queue,
                     const Road **out);
ll congestion_bp(const Road *road);
const char *cmd_query(City *city, char **tokens, int ntok);

const char *cmd_rank(City *city, char **tokens, int ntok);

ll median_queue(const City *city);
const char *grade_for(ll service_bp);
ll service_ratio(const City *city);
const char *cmd_stats(const City *city, char **tokens, int ntok);

const char *dispatch(City *city, Recorder *rec, char **tokens, int ntok);

#endif
