#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1200
#define MAX_HISTORY 4096
#define MAX_NAME 40
#define MAX_TOKENS 32

typedef struct {
    int id;
    char name[MAX_NAME];
    int cost;
    int power;
    int prereq;
    int learned;
    int order;
} Node;

typedef struct {
    char kind[12];
    int id;
    int cost;
    int power;
    Node node;
} Record;

typedef struct {
    bool initialized;
    char label[MAX_NAME];
    int total;
    Node nodes[MAX_NODES];
    int node_count;
    int next_order;
    Record history[MAX_HISTORY];
    int history_count;
} Store;

extern Store g_store;

int parser_split(char *line, char *tokens[], int max_tokens);
bool parser_range(const char *text, int low, int high, int *result);
bool parser_valid_name(const char *text);

void store_reset(Store *state, const char *label, int points);
Node *store_find(Store *state, int node_id);
int store_node_count(const Store *state);
int store_learned_count(const Store *state);
int store_used_points(const Store *state);
int store_remaining_points(const Store *state);
Node store_snapshot(const Node *node);

const char *mutations_add(Store *state, int node_id, const char *name,
                          int cost, int power, int prereq);
const char *mutations_update(Store *state, int node_id, int cost, int power);
const char *mutations_remove(Store *state, int node_id);
const char *mutations_learn(Store *state, int node_id);
int mutations_ready(Store *state, int *ids);

void history_push(Store *state, const char *kind, int node_id,
                  int cost, int power, const Node *node);
int history_depth(const Store *state);
bool history_undo(Store *state, char *kind_out, int *node_id);
void history_clear(Store *state);

int query_execute(Store *state, char *args[], int arg_count);

int ranking_learned(Store *state, int *ids, int limit);

int analytics_median(const Store *state);
int analytics_average(const Store *state);
long long analytics_score(const Store *state);
void analytics_report(const Store *state, char *buffer, size_t capacity);

#endif
