#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ROOMS 1000
#define MAX_HISTORY 512
#define MAX_NAME 16
#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define HOT_BPS 9000

#define ERR_ARG "ERR ARG"
#define ERR_ID "ERR ID"
#define ERR_RANGE "ERR RANGE"
#define ERR_DUP "ERR DUP"
#define ERR_NOTFOUND "ERR NOTFOUND"
#define ERR_CAP "ERR CAP"
#define ERR_FULL "ERR FULL"
#define ERR_EMPTY "ERR EMPTY"
#define ERR_CMD "ERR CMD"

typedef struct {
  char id[MAX_NAME + 1];
  char zone[MAX_NAME + 1];
  int capacity;
  int area;
  int occupancy;
} Room;

typedef struct {
  Room rooms[MAX_ROOMS];
  int count;
} Store;

typedef struct {
  char op[8];
  Room room;
  int previous;
} Entry;

typedef struct {
  Entry entries[MAX_HISTORY];
  int count;
} History;

int tokenize(const char *line, char tokens[][MAX_TOKEN], int limit);
bool valid_name(const char *text);
bool parse_int(const char *text, int low, int high, int *out);
bool parse_room_args(char tokens[][MAX_TOKEN], int count, Room *room, const char **err);
bool parse_occ_args(char tokens[][MAX_TOKEN], int count, char *id, int *occupants, const char **err);
bool parse_id_args(char tokens[][MAX_TOKEN], int count, int expect, char *id, const char **err);

int store_size(const Store *store);
bool store_has(const Store *store, const char *id);
Room *store_get(Store *store, const char *id);
bool store_insert(Store *store, const Room *room);
bool store_drop(Store *store, const char *id);
bool store_snapshot(const Store *store, const char *id, Room *out);
bool store_restore(Store *store, const Room *snap);
int store_copy_rooms(const Store *store, Room *out, int limit);

int room_bps(const Room *room);
int room_idle(const Room *room);
int compare_room_id(const void *left, const void *right);
int compare_room_score(const void *left, const void *right);

void mutation_add(Store *store, History *history, char tokens[][MAX_TOKEN], int count);
void mutation_occ(Store *store, History *history, char tokens[][MAX_TOKEN], int count);
void mutation_del(Store *store, History *history, char tokens[][MAX_TOKEN], int count);

void history_push(History *history, const char *op, const Room *snap, int previous);
bool history_pop(History *history, Entry *out);
void undo_command(History *history, Store *store);

void query_aggregate(const Room *rooms, int count, int *occupancy, int *capacity, int *bps);
int query_collect_zone(const Store *store, const char *zone, Room *out, int limit);
void query_util(const Store *store, char tokens[][MAX_TOKEN], int count);
void query_over(const Store *store, char tokens[][MAX_TOKEN], int count);
void query_zone(const Store *store, char tokens[][MAX_TOKEN], int count);

void rank_command(const Store *store, char tokens[][MAX_TOKEN], int count);

int stats_median(const Room *rooms, int count);
int stats_hot(const Room *rooms, int count);
int stats_area(const Room *rooms, int count);
void stats_command(const Store *store);

#endif
