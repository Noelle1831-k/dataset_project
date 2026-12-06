#ifndef TRAFFIC_APP_H
#define TRAFFIC_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <limits.h>

#define MAX_ROADS 256
#define MAX_HISTORY 2000
#define MAX_ID 20
#define ID_SIZE 21
#define MAX_NODES 512
#define MAX_ARGS 16
#define MAX_OUT_LINES 260
#define MAX_OUT_LEN 160

typedef struct Road {
    char id[ID_SIZE];
    char a[ID_SIZE];
    char b[ID_SIZE];
    long long length;
    long long quality;
    long long flow;
    long long accident;
    int used;
} Road;

typedef struct HistoryEntry {
    char kind[12];
    char id[ID_SIZE];
    int has_before;
    Road before;
} HistoryEntry;

typedef struct State {
    Road roads[MAX_ROADS];
    int road_count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} State;

typedef struct Output {
    char lines[MAX_OUT_LINES][MAX_OUT_LEN];
    int count;
} Output;

void state_init(State *state);
Road road_make(const char *id, const char *a, const char *b,
               long long length, long long quality);
Road *road_find(State *state, const char *id);
int road_store(State *state, const Road *road);
int road_remove(State *state, const char *id);
int road_collect(State *state, Road **rows);
int road_incident(State *state, const char *node, Road **rows);
int node_exists(State *state, const char *node);
int road_count(State *state);

int valid_id(const char *token);
int parse_integer(const char *token, long long *value);
int exact_args(int argc, int count);
int parse_command(char *line, char *command, char **args, int *argc);

void output_clear(Output *out);
void output_add(Output *out, const char *text);
void output_format(Output *out, const char *format, ...);

void history_record(State *state, const char *kind, const char *id, const Road *before);
void command_undo(State *state, int argc, char **args, Output *out);

void command_road(State *state, int argc, char **args, Output *out);
void command_flow(State *state, int argc, char **args, Output *out);
void command_accident(State *state, int argc, char **args, Output *out);
void command_quality(State *state, int argc, char **args, Output *out);
void command_del(State *state, int argc, char **args, Output *out);

long long edge_cost(const Road *road, const char *mode);
int route_cost(State *state, const char *start, const char *finish,
               const char *mode, long long *result);
void command_route(State *state, int argc, char **args, Output *out);
void format_road(const Road *road, char *buffer, size_t size);
void command_list(State *state, int argc, char **args, Output *out);

long long congestion_score(const Road *road);
void command_top(State *state, int argc, char **args, Output *out);

void network_stats(State *state, char *buffer, size_t size);
void command_stats(State *state, int argc, char **args, Output *out);

#endif
