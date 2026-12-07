#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VEHICLES 64
#define MAX_HISTORY 1024
#define MAX_LINE 4096
#define MAX_TOKENS 12
#define MAX_TOKEN 64

typedef struct Vehicle {
    char id[17];
    int speed;
    int fuel;
    int grip;
    int progress;
    int damage;
    int ticks;
    int finished;
    int finish_time;
} Vehicle;

typedef struct Race {
    bool initialized;
    int track_len;
    int clock;
    int count;
    Vehicle vehicles[MAX_VEHICLES];
} Race;

typedef struct History {
    Race *snapshots[MAX_HISTORY];
    int depth;
} History;

void race_init(Race *race);
void race_initialize(Race *race, int track_len);
bool race_add(Race *race, const Vehicle *vehicle);
Vehicle *race_get(Race *race, const char *vid);

void history_init(History *history);
void history_free(History *history);
bool history_push(History *history, Race *race);
void history_undo(History *history, Race *race,
                  char args[][MAX_TOKEN], int argc);

bool tokenize_line(const char *line, char tokens[][MAX_TOKEN], int *count);
bool parse_int(const char *token, long long *value);
bool valid_id(const char *token);
int terrain_code(int progress);
int terrain_bp(int progress);

void add_vehicle(Race *race, History *history,
                 char args[][MAX_TOKEN], int argc);
void step_vehicle(Race *race, History *history,
                  char args[][MAX_TOKEN], int argc);
void query_vehicle(Race *race, char args[][MAX_TOKEN], int argc);
void print_rank(Race *race, char args[][MAX_TOKEN], int argc);
Vehicle *race_leader(Race *race);
void print_stats(Race *race);

#endif
