#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BODIES 256
#define MAX_HISTORY 2048
#define MAX_TOKENS 16

typedef struct {
    char id[17];
    char name[25];
    char type[16];
    int dist;
    int radius;
    int moons;
} Body;

typedef struct {
    int kind;
    Body body;
} HistEntry;

typedef struct {
    Body items[MAX_BODIES];
    int count;
    HistEntry history[MAX_HISTORY];
    int hcount;
} Store;

void store_init(Store *state);
int find_body(Store *state, const char *body_id);
int insert_body(Store *state, const Body *body);
int remove_body(Store *state, const char *body_id);
int upsert_body(Store *state, const Body *body);
void copy_body(Body *target, const Body *source);
int body_score(const Body *body);

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, long long *out);
int parse_range(const char *text, int low, int high, int *out);
int valid_id(const char *text);
int valid_name(const char *text);
int valid_type(const char *text);
int valid_field(const char *text);

const char *command_add(Store *state, char **tokens, int count);
const char *command_update(Store *state, char **tokens, int count);
const char *command_delete(Store *state, char **tokens, int count);

void record_add(Store *state, const char *body_id);
void record_update(Store *state, const Body *body);
void record_delete(Store *state, const Body *body);
int history_depth(const Store *state);
const char *undo_command(Store *state);

void print_list(Store *state, const char *type, int max_dist, int has_max);
int rank_field(const char *field);
void print_top(Store *state, const char *field, int limit);
void print_route(Store *state, const char *start, int budget);
void print_stats(Store *state);

#endif
