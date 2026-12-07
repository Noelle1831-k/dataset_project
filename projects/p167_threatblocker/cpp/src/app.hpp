#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

const int CAPACITY = 64;
const int MAX_HISTORY = 32;

struct Rule {
    int rid;
    std::string name;
    int sev;
    int cat;
    int hits;
    int en;
};

struct Store {
    std::map<int, Rule> rules;
    std::vector<std::map<int, Rule> > history;
    int seq;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &text, long long &out);
bool parse_uint(const std::string &text, int &out);
bool parse_positive(const std::string &text, int &out);
bool parse_name(const std::string &text, std::string &out);
bool in_range(const std::string &text, int low, int high, int &out);
bool parse_payload(const std::string &text, std::vector<std::pair<int, int> > &out);

void store_init(Store &store);
int store_size(const Store &store);
Rule *store_get(Store &store, int rid);
std::vector<Rule> store_ordered(const Store &store);
void store_snapshot(Store &store);
int store_restore(Store &store);

std::string add_rule(Store &store, const std::vector<std::string> &args);
std::string update_rule(Store &store, const std::vector<std::string> &args);
std::string delete_rule(Store &store, const std::vector<std::string> &args);
std::string toggle_rule(Store &store, const std::vector<std::string> &args);

bool history_can_undo(const Store &store);
std::string history_undo(Store &store);
std::string history_label(const Store &store);
int history_depth(const Store &store);
int history_peek_size(const Store &store);

std::string format_rule(const Rule &rule);
std::string list_rules(const Store &store);
std::vector<Rule> match_rules(const Store &store, int cat, int hits);
std::string scan_payload(const Store &store, const std::string &payload);
std::vector<int> find_by_name(const Store &store, const std::string &needle);

int rule_risk(const Rule &rule);
int rule_weight(const Rule &rule);
bool rank_less(const Rule &left, const Rule &right);
std::vector<Rule> sort_by_risk(const Store &store);
std::string top_rules(const Store &store, int k);
int position_of(const Store &store, int rid);

long long median_hits(std::vector<int> values);
int enabled_rate_bp(int enabled, int count);
std::string stats_report(const Store &store);

std::string dispatch(Store &store, const std::string &line);
