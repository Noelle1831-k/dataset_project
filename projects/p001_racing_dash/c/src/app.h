#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 32
#define MAX_CARS 512
#define MAX_TOKENS 12
#define MAX_UNDO 256
#define MAX_PATH_CHARS 24

enum {
    DASH_OK = 0,
    DASH_SYNTAX = 1,
    DASH_ARG = 2,
    DASH_RANGE = 3,
    DASH_DUP_ID = 4,
    DASH_NO_CAR = 5,
    DASH_NO_RACE = 6,
    DASH_NO_UNDO = 7,
    DASH_UNKNOWN = 8,
    DASH_CAPACITY = 9
};

enum {
    STATUS_RUNNING = 0,
    STATUS_FINISHED = 1,
    STATUS_CRASHED = 2
};

typedef struct {
    char id[MAX_ID];
    int speed;
    int boost;
    int nos;
    int lane;
    int pos;
    int status;
    int traffic_hits;
    int ticks;
} Car;

typedef struct {
    bool active;
    int length;
    int tick;
    int car_count;
    Car *cars;
} Snapshot;

typedef struct {
    char label[16];
    Snapshot *state;
} UndoEntry;

typedef struct {
    bool has_race;
    int length;
    int tick;
    int car_count;
    Car cars[MAX_CARS];
    UndoEntry undo[MAX_UNDO];
    int undo_count;
} World;

const char *error_code(int code);
int tokenize(char *line, char *tokens[], int max_tokens);
bool is_int_token(const char *token);
bool valid_id(const char *token);
int parse_ranged(const char *token, int lo, int hi, int *value);

void world_init(World *world);
const char *status_name(int status);
Car *lookup_car(World *world, const char *id);
Car *add_car(World *world, const char *id, int speed, int boost, int nos, int lane);

Snapshot *snapshot_world(const World *world);
void restore_world(World *world, const Snapshot *snap);
void free_snapshot(Snapshot *snap);
void push_undo(World *world, const char *label);
void clear_undo(World *world);
int undo_cmd(World *world, char *out, size_t out_size);

int cmd_init(World *world, char **args, int argc, char *out, size_t out_size);
int cmd_add_car(World *world, char **args, int argc, char *out, size_t out_size);
int cmd_step(World *world, char **args, int argc, char *out, size_t out_size);
int cmd_traffic(World *world, char **args, int argc, char *out, size_t out_size);
int cmd_boost(World *world, char **args, int argc, char *out, size_t out_size);
int cmd_state(World *world, char **args, int argc, char *out, size_t out_size);
int cmd_standings(World *world, char **args, int argc, char *out, size_t out_size);
int cmd_stats(World *world, char **args, int argc, char *out, size_t out_size);

int order_cars(World *world, Car *out[], int max_cars);

#endif
