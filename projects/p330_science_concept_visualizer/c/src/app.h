#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX_LEN 24
#define TITLE_MAX_LEN 20
#define TAG_MAX_COUNT 8
#define MAX_SCENES 512
#define MAX_EDGES 2048
#define HISTORY_CAP 48
#define UNDO_LIMIT 64
#define TOKEN_MAX 64
#define MAX_TOKENS 16

typedef struct {
    char sid[ID_MAX_LEN + 1];
    char domain[8];
    char title[TITLE_MAX_LEN + 1];
    int duration;
    int layers;
    int complexity;
    char tags[TAG_MAX_COUNT][ID_MAX_LEN + 1];
    int tag_count;
    int revision;
} Scene;

typedef struct {
    char a[ID_MAX_LEN + 1];
    char b[ID_MAX_LEN + 1];
    int weight;
} Edge;

typedef struct {
    Scene scenes[MAX_SCENES];
    int scene_count;
    Edge edges[MAX_EDGES];
    int edge_count;
} Store;

typedef Store Snapshot;

typedef struct {
    Snapshot *slots;
    int count;
} History;

void store_init(Store *store);
int store_find(const Store *store, const char *sid);
bool store_has(const Store *store, const char *sid);
bool store_put(Store *store, const Scene *scene);
bool store_remove(Store *store, const char *sid);
void store_set_edge(Store *store, const char *a, const char *b, int weight);
int store_edge_weight(const Store *store, const char *a, const char *b);
int store_degree(const Store *store, const char *sid);
int store_collect_ids(const Store *store, int *idx);
void store_restore(Store *store, const Snapshot *snap);

void history_init(History *hist);
void history_free(History *hist);
void history_record(History *hist, const Store *store);
int history_depth(const History *hist);
int history_undo(History *hist, Store *store, int steps);

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool parse_int(const char *token, long long *out);
bool is_word(const char *token, int max_len);
bool is_valid_id(const char *token);
bool normalize_domain(const char *token, char *out);
bool split_tags(const char *token, char tags[][ID_MAX_LEN + 1], int *count);
bool int_in_range(const char *token, long long low, long long high,
                  long long *value, const char **err);

char *add_scene(Store *store, History *hist,
                char args[][TOKEN_MAX], int argc);
char *update_scene(Store *store, History *hist,
                   char args[][TOKEN_MAX], int argc);
char *delete_scene(Store *store, History *hist,
                   char args[][TOKEN_MAX], int argc);
char *link_scenes(Store *store, History *hist,
                  char args[][TOKEN_MAX], int argc);
char *undo_command(Store *store, History *hist,
                   char args[][TOKEN_MAX], int argc);
char *query_scenes(Store *store, char args[][TOKEN_MAX], int argc);
char *rank_scenes(Store *store, char args[][TOKEN_MAX], int argc);
char *stats_scenes(Store *store, char args[][TOKEN_MAX], int argc);
char *dispatch(Store *store, History *hist,
               char tokens[][TOKEN_MAX], int count);

#endif
