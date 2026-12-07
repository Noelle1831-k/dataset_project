#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SITES 5
#define MAX_TREASURES 11
#define MAX_HISTORY 512
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 32

typedef struct {
    const char *id;
    int depth;
    int hazard;
} Site;

typedef struct {
    const char *id;
    const char *site;
    int value;
    int weight;
} Treasure;

typedef struct {
    int oxygen;
    int current;
    int score;
    int ops;
    int dives;
    int scans;
    int visits[MAX_SITES];
    int revealed[MAX_TREASURES];
    int collected[MAX_TREASURES];
} Snapshot;

typedef struct {
    int initialized;
    int oxygen;
    int capacity;
    int current;
    int score;
    int ops;
    int undos;
    int dives;
    int scans;
    int visits[MAX_SITES];
    int revealed[MAX_TREASURES];
    int collected[MAX_TREASURES];
    int history_count;
    Snapshot history[MAX_HISTORY];
} State;

extern const Site SITES[MAX_SITES];
extern const Treasure TREASURES[MAX_TREASURES];

int split_line(char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens);
bool parse_int(const char *token, long *value);
bool parse_positive(const char *token, int limit, int *value);
bool parse_count(char tokens[][MAX_TOKEN_LEN], int count, int index,
                 int default_value, int limit, int *value);

void init_state(State *state, int oxygen, int capacity);
int find_site(const char *site_id);
int find_treasure(const char *treasure_id);
int used_weight(const State *state);
int visited_count(const State *state);
int available_count(const State *state, int site_index);
const char *site_state_name(const State *state, int index);
const char *treasure_state_name(const State *state, int index);
void take_snapshot(const State *state, Snapshot *snapshot);
void restore_snapshot(State *state, const Snapshot *snapshot);

void push_history(State *state);
void undo_command(State *state);

void init_command(State *state, int oxygen, int capacity);
void dive_command(State *state, const char *site_id);
void scan_command(State *state);
void collect_command(State *state, const char *treasure_id);

void query_command(State *state, char tokens[][MAX_TOKEN_LEN], int count);
void rank_command(State *state, int limit);
void stats_command(State *state);

#endif
