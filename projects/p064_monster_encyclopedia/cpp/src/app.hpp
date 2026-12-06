#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int CAPACITY = 200;
const int MAX_HISTORY = 64;
const int MON_NAME_MAX = 31;
const int FAMILY_MAX = 15;
const int WEAK_MAX = 15;

struct Monster {
    int mid;
    std::string name;
    std::string family;
    int tier;
    int hp;
    int atk;
    int dfn;
    int reward;
    std::string weakness;
    bool defeated;
};

struct HistoryEntry {
    std::string op;
    int mid;
    std::string field;
    std::string old_value;
    int reward;
};

struct Store {
    std::vector<Monster> items;
    std::map<int, int> index;
    long long total_reward;
    int defeats;
    int version;
    std::deque<HistoryEntry> history;
};

struct MutationResult {
    bool ok;
    bool has_entry;
    std::string text;
    HistoryEntry entry;
};

struct DispatchResult {
    bool alive;
    std::vector<std::string> lines;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_uint(const std::string &token, int &out);
bool is_word(const std::string &token, int limit);
bool is_field(const std::string &name);
bool is_sort_mode(const std::string &mode);
void field_bounds(const std::string &field, int &low, int &high);
int field_word_limit(const std::string &field);
std::string to_upper(const std::string &text);

Store new_store();
int threat_score(const Monster &mon);
Monster *store_find(Store &state, int mid);
const Monster *store_find_const(const Store &state, int mid);
bool store_insert(Store &state, const Monster &mon);
bool store_remove(Store &state, int mid);
int store_count(const Store &state);
bool store_full(const Store &state);

MutationResult make_ok(const std::string &text);
MutationResult make_err(const std::string &code);
MutationResult add_monster(Store &state, const std::vector<std::string> &args);
MutationResult update_monster(Store &state, const std::vector<std::string> &args);
MutationResult defeat_monster(Store &state, const std::vector<std::string> &args);
void apply_update(Monster &mon, const std::string &field, int numeric,
                  const std::string &text);
std::string read_field(const Monster &mon, const std::string &field);

void history_init(Store &state);
void history_record(Store &state, const MutationResult &result);
MutationResult history_undo(Store &state);

MutationResult query_detail(const Store &state, const std::vector<std::string> &args);
MutationResult query_search(const Store &state, const std::vector<std::string> &args);
bool row_matches(const Monster &mon, const std::string &family, int low, int high);

bool rank_less(const Monster &left, const Monster &right, const std::string &mode);
std::vector<const Monster *> rank_order(const std::vector<const Monster *> &rows,
                                        const std::string &mode);
std::vector<const Monster *> rank_top(const std::vector<const Monster *> &rows,
                                      const std::string &mode, int limit);

MutationResult analytics_stats(const Store &state, const std::vector<std::string> &args);

DispatchResult dispatch_line(Store &state, const std::vector<std::string> &tokens);
int run_engine(std::istream &input);

#endif
