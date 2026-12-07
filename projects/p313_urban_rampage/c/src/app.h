#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_HEAT 10000
#define MAX_CREW 999
#define MAX_CRIMES 1000000
#define MAX_LEVEL 9
#define UNDO_MAX 64
#define MAX_DISTRICTS 64
#define MAX_TOKENS 8
#define NAME_MAX 25

typedef struct {
    int id;
    char name[NAME_MAX];
    int heat;
    int crew;
    int crimes;
    int level;
} District;

typedef struct {
    int create;
    District snap;
} Entry;

typedef struct {
    int seed;
    int capacity;
    int heat_limit;
    int tick;
    int has_init;
    int count;
    District districts[MAX_DISTRICTS];
} World;

typedef struct {
    Entry entries[UNDO_MAX];
    int depth;
} History;

int tokenize(const char *line, char *tokens[], char *scratch, int max_tokens);
bool parse_int(const char *tok, int *out);
bool parse_range(const char *tok, int lo, int hi, int *out);
bool valid_name(const char *tok);
int clamp_int(int value, int lo, int hi);

void world_reset(World *world, int seed, int capacity, int heat_limit);
void world_clear(World *world);
int world_size(const World *world);
District *world_find(World *world, int id);
District *world_find_by_name(World *world, const char *name);
bool world_add(World *world, const District *node);
bool world_remove(World *world, int id);
int world_ordered(const World *world, District *out, int max_out);

const char *parse_add(char *tokens[], int ntokens, District *out);
const char *parse_act(char *tokens[], int ntokens, int *id, char **kind, int *mag);
void compute_act(const District *node, const char *kind, int mag, int *heat, int *crew, int *crimes);
void apply_add(World *world, const District *node, History *hist);
void apply_act(World *world, int id, const char *kind, int mag, History *hist);

void history_clear(History *hist);
int history_depth(const History *hist);
void history_record_create(History *hist, const District *snap);
void history_record_update(History *hist, const District *snap);
int history_undo(History *hist, int count, World *world);

void query_dispatch(World *world, char *tokens[], int ntokens);
void rank_cmd(World *world, char *tokens[], int ntokens);
void print_stats(const World *world);
void print_state(const World *world, const History *hist);
void print_row(const District *node);
bool dispatch(World *world, History *hist, const char *line);

#endif
