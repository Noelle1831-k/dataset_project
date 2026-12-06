#ifndef NOTEGRAPH_APP_H
#define NOTEGRAPH_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 320
#define MAX_EDGES 1400
#define MAX_HISTORY 800
#define MAX_SAVED_EDGES 6000
#define MAX_TOKENS 10
#define TOKEN_LEN 48
#define MAX_LINE 1024

typedef struct {
    char id[17];
    char title[25];
    char color[8];
    long long weight;
} Node;

typedef struct {
    char src[17];
    char dst[17];
    char label[17];
    long long weight;
} Edge;

typedef struct {
    Node nodes[MAX_NODES];
    int node_count;
    Edge edges[MAX_EDGES];
    int edge_count;
} Graph;

typedef struct {
    char kind[12];
    char id[17];
    char src[17];
    char dst[17];
    char label[17];
    long long weight;
    Node node;
    int saved_start;
    int saved_count;
} Op;

typedef struct {
    Op ops[MAX_HISTORY];
    int op_count;
    Edge saved[MAX_SAVED_EDGES];
    int saved_count;
} History;

int tokenize_line(const char *line, char out[][TOKEN_LEN], int max_tokens);
bool parse_int(const char *text, long long *out);
bool valid_id(const char *text);
bool valid_title(const char *text);
bool valid_label(const char *text);
bool valid_color(const char *text);
bool clamp_int(const char *text, long long low, long long high, long long *out);

int graph_find_node(Graph *graph, const char *id);
int graph_find_edge(Graph *graph, const char *src, const char *dst);
bool graph_add_node(Graph *graph, const char *id, const char *title,
                    const char *color, long long weight);
bool graph_add_edge(Graph *graph, const char *src, const char *dst,
                    const char *label, long long weight);
bool graph_remove_node(Graph *graph, const char *id);
bool graph_remove_edge(Graph *graph, const char *src, const char *dst);
int graph_indegree(Graph *graph, const char *id);
int graph_degree(Graph *graph, const char *id);

void history_init(History *history);
void history_record(History *history, const Op *op);
void history_undo(Graph *graph, History *history);

void cmd_node(Graph *graph, History *history, char args[][TOKEN_LEN], int argc);
void cmd_edge(Graph *graph, History *history, char args[][TOKEN_LEN], int argc);
void cmd_delnode(Graph *graph, History *history, char args[][TOKEN_LEN], int argc);
void cmd_deledge(Graph *graph, History *history, char args[][TOKEN_LEN], int argc);

void print_path(Graph *graph, char args[][TOKEN_LEN], int argc);
void print_top(Graph *graph, char args[][TOKEN_LEN], int argc);
void print_stats(Graph *graph, char args[][TOKEN_LEN], int argc);

#endif
