#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 1000000
#define MAX_MINUTES 100000
#define MAX_PHONE 999999999
#define MAX_PLACES 1024
#define MAX_ROUTES 8192
#define HISTORY_CAP 256
#define TOKEN_MAX 48
#define MAX_TOKENS 8
#define NAME_MAX 17
#define CAT_MAX 9
#define MODE_MAX 6
#define OUT_MAX 65536
#define INF_DIST 1000000000000000000LL

enum {
  UNDO_ADD_PLACE = 0,
  UNDO_ADD_ROUTE = 1,
  UNDO_DEL_PLACE = 2,
  UNDO_MARK = 3,
  UNDO_CONTACT = 4
};

typedef struct {
  int pid;
  char name[NAME_MAX];
  char category[CAT_MAX];
  int landmark;
  int contact;
  int used;
} Place;

typedef struct {
  int rid;
  int src;
  int dst;
  int minutes;
  char mode[MODE_MAX];
  int used;
} Route;

typedef struct {
  int kind;
  int pid;
  int value;
  Place place;
  Route *routes;
  int route_count;
} UndoEntry;

typedef struct {
  Place places[MAX_PLACES];
  Route routes[MAX_ROUTES];
  int nplaces;
  int nroutes;
  int next_rid;
  UndoEntry history[HISTORY_CAP];
  int nhistory;
} Store;

typedef struct {
  long long dist;
  int hops;
  int node;
} HeapNode;

typedef struct {
  long long dist;
  int pid;
} NearPair;

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *token, long long lo, long long hi, long long *out);
int parse_id(const char *token, int *out);
int parse_word(const char *token, char *out);
int parse_category(const char *token, char *out);
int parse_mode(const char *token, char *out);
int parse_flag(const char *token, int *out);
int parse_phone(const char *token, int *out);

void store_init(Store *store);
int store_find_place(Store *store, int pid);
int store_find_route(Store *store, int rid);
int store_add_place(Store *store, int pid, const char *name, const char *category);
int store_add_route(Store *store, int src, int dst, int minutes, const char *mode);
void store_remove_place(Store *store, int pid);
int store_degree(Store *store, int pid);
int store_landmark_count(Store *store);
int store_contact_count(Store *store);
int store_extra_place(Store *store);
int store_extra_route(Store *store);

void add_place_cmd(Store *store, int pid, const char *name, const char *category, char *out);
void add_route_cmd(Store *store, int src, int dst, int minutes, const char *mode, char *out);
void del_place_cmd(Store *store, int pid, char *out);
void mark_cmd(Store *store, int pid, int flag, char *out);
void contact_cmd(Store *store, int pid, int phone, char *out);

void history_record(Store *store, UndoEntry entry);
void history_undo(Store *store, char *out);

int collect_ids(Store *store, int *ids);
int find_pos(const int *ids, int count, int pid);
void shortest_paths(Store *store, int start, const int *ids, int count,
                    long long *dist, int *hops, int *prev);
void format_route(Store *store, int src, int dst, char *out);
void format_nearby(Store *store, int pid, int k, char *out);

void format_rank(Store *store, int limit, char *out);
int component_count(Store *store);
int mean_minutes(Store *store);
void format_stats(Store *store, char *out);

#endif
