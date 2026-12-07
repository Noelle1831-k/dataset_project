#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ID 1000000000
#define MAX_LOC 10000000
#define MAX_NODES 2048
#define MAX_EDGES 8192
#define MAX_HISTORY 20000
#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define MAX_NAME 33
#define MAX_LINE 65536

typedef struct {
  int id;
  char name[MAX_NAME];
  char kind[16];
  int loc;
} Node;

typedef struct {
  int src;
  int dst;
} Edge;

typedef struct {
  Node nodes[MAX_NODES];
  int node_count;
  Edge edges[MAX_EDGES];
  int edge_count;
} Store;

typedef struct {
  int kind;
  int a;
  int b;
  Node node;
  Edge *edges;
  int edge_count;
} HistoryEntry;

typedef struct {
  HistoryEntry entries[MAX_HISTORY];
  int count;
} History;

typedef struct {
  int id;
  int score;
} ScorePair;

enum MutationStatus {
  M_OK = 0,
  M_DUP = 1,
  M_NOTFOUND = 2,
  M_NOEDGE = 3,
  M_FULL = 4,
  M_SELF = 5
};

enum HistoryKind {
  HIST_ADD = 1,
  HIST_DEL = 2,
  HIST_DEP = 3,
  HIST_UNDEP = 4
};

int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]);
bool parse_integer(const char *text, long long *out);
bool parse_kind(const char *text, char *out);
bool is_name(const char *text);

void store_init(Store *store);
int store_find(const Store *store, int nid);
bool store_has_node(const Store *store, int nid);
Node *store_get(Store *store, int nid);
bool store_add_node(Store *store, const Node *node);
bool store_restore_node(Store *store, const Node *node);
bool store_drop_node(Store *store, int nid);
bool store_has_edge(const Store *store, int src, int dst);
bool store_add_edge(Store *store, int src, int dst);
bool store_drop_edge(Store *store, int src, int dst);
int store_drop_incident(Store *store, int nid);
int store_outgoing(const Store *store, int nid, int *out);
int store_incoming(const Store *store, int nid, int *out);
int store_all_ids(const Store *store, int *out);

void history_init(History *history);
void history_record_add(History *history, int nid);
void history_record_del(History *history, const Node *node, const Edge *edges, int count);
void history_record_dep(History *history, int src, int dst);
void history_record_undep(History *history, int src, int dst);
int history_undo(Store *store, History *history, int count);

int insert_node(Store *store, History *history, int nid, const char *name,
                const char *kind, int loc);
int link_nodes(Store *store, History *history, int src, int dst);
int unlink_nodes(Store *store, History *history, int src, int dst);
int delete_node(Store *store, History *history, int nid, int *removed);

int reverse_reach(const Store *store, int origin, int *out);
bool reaches(const Store *store, int start, int target);
int find_cycle(const Store *store, int *out);
int nodes_on_cycle(const Store *store);
int ids_of_kind(const Store *store, const char *kind, int *out);

int impact_scores(const Store *store, const char *kind, ScorePair *out);
int rank_nodes(const Store *store, int k, const char *kind, ScorePair *out);

int longest_path(const Store *store);
int orphan_count(const Store *store);
int average_fanout_bp(const Store *store);
void stats_line(const Store *store, char *out, size_t capacity);
void impact_line(int nid, const int *dependents, int count, char *out, size_t capacity);
void cycle_line(int count, const int *cycle, char *out, size_t capacity);
void rank_line(int k, const ScorePair *pairs, int count, char *out, size_t capacity);

#endif
