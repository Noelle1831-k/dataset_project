#ifndef TURBO_DRIFT_APP_H
#define TURBO_DRIFT_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_LEN 32
#define MAX_TOKENS 12
#define ID_LEN 9
#define LINE_LEN 512
#define MAX_CARS 128
#define MAX_EVENTS 4096
#define MAX_HISTORY 4096
#define TEXT_LEN 256

typedef struct Car {
    char id[ID_LEN];
    int power;
    int grip;
    int best;
    int runs;
} Car;

typedef struct Event {
    int seq;
    char car[ID_LEN];
    int speed;
    int angle;
    int ticks;
    int gain;
    int end;
} Event;

typedef struct Snapshot {
    int pos;
    int score;
    int combo;
    int tire;
    int seq;
    int event_count;
    char car_id[ID_LEN];
    int best;
    int runs;
} Snapshot;

typedef struct Store {
    bool ready;
    int track;
    int grip;
    int pos;
    int score;
    int combo;
    int tire;
    int seq;
    char active[ID_LEN];
    Car cars[MAX_CARS];
    int car_count;
    Event events[MAX_EVENTS];
    int event_count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} Store;

int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int(const char *token, int *value);
int valid_id(const char *token);
int in_range(int value, int low, int high);

void store_init(Store *store);
void store_reset(Store *store, int track, int grip);
Car *find_car(Store *store, const char *id);
void ordered_cars(const Store *store, Car *out, int *count);
int add_car(Store *store, const char *id, int power, int grip, int *created);
int remove_car(Store *store, const char *id);
void make_snapshot(const Store *store, const Car *car, Snapshot *snapshot);
void push_snapshot(Store *store, const Snapshot *snapshot);
void restore_snapshot(Store *store, const Snapshot *snapshot);

void cmd_init(char tokens[][TOKEN_LEN], int count, Store *store, char *out);
void cmd_car(char tokens[][TOKEN_LEN], int count, Store *store, char *out);
void cmd_select(char tokens[][TOKEN_LEN], int count, Store *store, char *out);
void cmd_drift(char tokens[][TOKEN_LEN], int count, Store *store, char *out);

void record_drift(Store *store, const Car *car);
int undo_depth(const Store *store);
void cmd_undo(char tokens[][TOKEN_LEN], int count, Store *store, char *out);

void cmd_query(char tokens[][TOKEN_LEN], int count, Store *store);

int comes_first(const Car *left, const Car *right);
void ranked_cars(const Store *store, Car *out, int *count);
int top_lines(const Store *store, char lines[3][TEXT_LEN]);

void cmd_stats(char tokens[][TOKEN_LEN], int count, Store *store);

#endif
