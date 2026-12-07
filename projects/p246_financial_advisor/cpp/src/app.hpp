#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

using std::map;
using std::string;
using std::vector;

const int BUCKETS = 4;
const int HISTORY_LIMIT = 64;

struct Client {
  int cid = 0;
  string name;
  int risk = 1;
  long long capital = 0;
  long long goal = 0;
  int alloc[4] = {2500, 2500, 2500, 2500};
  int score = 0;
  bool active = true;

  Client() {}

  Client(int id, const string &nm, int rk, long long cap, long long gl) {
    cid = id;
    name = nm;
    risk = rk;
    capital = cap;
    goal = gl;
    for (int i = 0; i < BUCKETS; i++) {
      alloc[i] = 2500;
    }
    score = 0;
    active = true;
  }
};

struct HistoryEntry {
  string kind;
  int cid = 0;
  bool before_active = true;
  int before_alloc[4] = {0, 0, 0, 0};
  int before_score = 0;
  long long before_tick = 0;
  long long before_wealth = 0;
  vector<std::pair<int, long long> > caps;

  HistoryEntry() {}
  explicit HistoryEntry(const string &k) { kind = k; }
};

struct Store {
  long long tick = 0;
  long long wealth = 0;
  int capacity = 0;
  vector<Client> clients;
  map<int, int> index;
  vector<HistoryEntry> history;

  Store() {}
};

vector<string> tokenize_line(const string &line);
bool parse_int_token(const string &tok, long long &out);
bool parse_non_negative_token(const string &tok, long long &out);
bool parse_bounds_token(const string &tok, long long lo, long long hi, long long &out);
bool name_is_valid(const string &tok);
long long clamp_ll(long long value, long long lo, long long hi);

void store_reset(Store &store, long long cash, int capacity);
int store_find(const Store &store, int cid);
Client *store_client(Store &store, int cid);
void store_add(Store &store, const Client &client);
int store_active_count(const Store &store);
void store_reindex(Store &store);
void store_push_history(Store &store, const HistoryEntry &entry);
bool store_pop_history(Store &store, HistoryEntry &out);

int risk_target(int risk);
int alignment_points(int risk, int equity_bp, int alt_bp);
int coverage_points(long long capital, long long goal, int equity_bp, int alt_bp);
int diversity_points(const int *alloc);
int score_plan(const Client &client, const int *alloc);
string add_client(Store &store, int cid, const string &name, int risk,
                  long long capital, long long goal);
string advise_client(Store &store, int cid, const int *alloc);
string delete_client(Store &store, int cid);
void advance_ticks(Store &store, int steps);

string record_undo(Store &store);

bool match_risk(const Client &client, int risk);
bool match_active(const Client &client);
void select_clients(Store &store, int risk, vector<int> &out);
void range_scan(Store &store, long long low_cap, long long high_cap, vector<int> &out);
int find_by_name(Store &store, const string &name);
string client_line(const Client &client);
string alloc_line(const Client &client);
vector<int> distinct_risks(const Store &store);

bool rank_before(const Client &a, const Client &b);
void insert_sort_clients(vector<int> &ids, const vector<Client> &clients);
void top_k(Store &store, int k, vector<int> &out);
void best_worst(Store &store, int &best_cid, int &worst_cid);
vector<int> rank_positions(Store &store);

int total_clients(const Store &store);
long long total_capital(const Store &store);
int mean_score(const Store &store);
int median_score(const Store &store);
int outlier_count(const Store &store);
long long growth_projection(const Client &client, int ticks);
string stats_line(const Store &store);
string state_line(const Store &store);
