#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKETS 4
#define MAX_CLIENTS 256
#define HISTORY_LIMIT 64
#define NAME_MAX 32
#define TOKEN_MAX 64
#define MAX_TOKENS 8
#define LINE_MAX_LEN 512

typedef struct {
  int cid;
  char name[NAME_MAX];
  int risk;
  long long capital;
  long long goal;
  int alloc[BUCKETS];
  int score;
  bool active;
} Client;

typedef struct {
  int kind;
  int cid;
  bool before_active;
  int before_alloc[BUCKETS];
  int before_score;
  long long before_tick;
  long long before_wealth;
  int cap_cids[MAX_CLIENTS];
  long long cap_values[MAX_CLIENTS];
  int cap_count;
} HistoryEntry;

typedef struct {
  long long tick;
  long long wealth;
  int capacity;
  Client clients[MAX_CLIENTS];
  int client_count;
  HistoryEntry history[HISTORY_LIMIT];
  int history_count;
} Store;

enum {
  KIND_NONE = 0,
  KIND_ADD = 1,
  KIND_ADVISE = 2,
  KIND_DELETE = 3,
  KIND_STEP = 4
};

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
void trim_line(char *line);
bool parse_int_token(const char *tok, long long *out);
bool parse_non_negative_token(const char *tok, long long *out);
bool parse_bounds_token(const char *tok, long long lo, long long hi, long long *out);
bool name_is_valid(const char *tok);
long long clamp_ll(long long value, long long lo, long long hi);

void store_reset(Store *store, long long cash, int capacity);
int store_find(const Store *store, int cid);
Client *store_client(Store *store, int cid);
void store_add(Store *store, const Client *client);
int store_active_count(const Store *store);
void store_push_history(Store *store, const HistoryEntry *entry);
bool store_pop_history(Store *store, HistoryEntry *out);

int risk_target(int risk);
int alignment_points(int risk, int equity_bp, int alt_bp);
int coverage_points(long long capital, long long goal, int equity_bp, int alt_bp);
int diversity_points(const int *alloc);
int score_plan(const Client *client, const int *alloc);
const char *add_client(Store *store, int cid, const char *name, int risk,
                       long long capital, long long goal);
const char *advise_client(Store *store, int cid, const int *alloc);
const char *delete_client(Store *store, int cid);
void advance_ticks(Store *store, int steps);

const char *record_undo(Store *store);

bool match_risk(const Client *client, int risk);
bool match_active(const Client *client);
int select_clients(const Store *store, int risk, int *out, int max_out);
int range_scan(const Store *store, long long low_cap, long long high_cap,
               int *out, int max_out);
int find_by_name(const Store *store, const char *name);
void client_line(const Client *client, char *out, size_t cap);
void alloc_line(const Client *client, char *out, size_t cap);
int distinct_risks(const Store *store, int *out, int max_out);

bool rank_before(const Client *a, const Client *b);
void insert_sort_clients(int *ids, int count, const Client *clients);
int top_k(const Store *store, int k, int *out, int max_out);
void best_worst(const Store *store, int *best_cid, int *worst_cid);
int rank_positions(const Store *store, int *out, int max_out);

int total_clients(const Store *store);
long long total_capital(const Store *store);
int mean_score(const Store *store);
int median_score(const Store *store);
int outlier_count(const Store *store);
long long growth_projection(const Client *client, int ticks);
void stats_line(const Store *store, char *out, size_t cap);
void state_line(const Store *store, char *out, size_t cap);

#endif
