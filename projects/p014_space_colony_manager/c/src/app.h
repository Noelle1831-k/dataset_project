#ifndef SPACE_COLONY_APP_H
#define SPACE_COLONY_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRUCTURES 12
#define MAX_LEVEL 5
#define MAX_HISTORY 64
#define MAX_WORDS 8
#define TOKEN_LEN 32

enum {
    KIND_HAB = 0,
    KIND_LAB = 1,
    KIND_MINE = 2,
    KIND_REACTOR = 3,
    KIND_FARM = 4,
    KIND_ALL = -1
};

typedef struct {
    int id;
    int kind;
    int level;
} Structure;

typedef struct {
    int active;
    char planet[16];
    long long turn;
    long long credits;
    long long alloys;
    long long energy;
    long long science;
    long long food;
    int pop;
    int next_id;
    int nstructs;
    Structure structures[MAX_STRUCTURES];
} Colony;

typedef struct {
    int count;
    Colony snapshots[MAX_HISTORY];
} History;

int split_words(const char *line, char words[][TOKEN_LEN], int max_words);
void uppercase_copy(const char *source, char *target, size_t cap);
int parse_integer(const char *token, long long low, long long high, long long *out);
int valid_planet(const char *token, char *out);
int type_from_name(const char *token);
const char *type_name(int kind);
int require_args(int count, int expected);

void colony_init(Colony *colony, const char *planet, long long credits, long long alloys);
int colony_capacity(const Colony *colony);
int colony_total_levels(const Colony *colony);
Structure *lookup_structure(Colony *colony, int id);

void clear_history(History *history);
void push_snapshot(History *history, const Colony *colony);
int restore_snapshot(History *history, Colony *out);
void format_undo(const Colony *colony, const History *history, char *out, size_t cap);

int build_structure(Colony *colony, int kind, History *history, char *out, size_t cap);
int upgrade_structure(Colony *colony, int id, History *history, char *out, size_t cap);
int demolish_structure(Colony *colony, int id, History *history, char *out, size_t cap);
int advance_colony(Colony *colony, int ticks, History *history, char *out, size_t cap);

int filter_structures(const Colony *colony, int kind, Structure out[MAX_STRUCTURES]);
void type_counts(const Colony *colony, int counts[5]);
int level_extremes(const Structure *items, int count, int *low, int *high);
int level_total(const Structure *items, int count);

long long structure_output(const Colony *colony, const Structure *item);
int rank_structures(const Colony *colony, int kind, Structure out[MAX_STRUCTURES]);

void render_report(const Colony *colony, int kind, char *out, size_t cap);

#endif
