#ifndef SKILL_TREE_COMMON_HPP
#define SKILL_TREE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    Range,
    State,
    Duplicate,
    NotFound,
    Prereq,
    Budget,
    Rank,
    Dependent,
    Rollback,
    Command
};

struct Node {
    std::string id;
    int tier = 0;
    i64 cost = 0;
    int max_rank = 0;
    std::string prereq;
    int ranks = 0;
};

struct GameState {
    bool initialized = false;
    i64 budget = 0;
    std::vector<Node> nodes;
};

class Registry {
public:
    void clear();
    bool add(const Node &node);
    const Node *find(const std::string &id) const;
    Node *find(const std::string &id);
    const std::vector<Node> &nodes() const;
    std::vector<Node> ordered() const;
    i64 total_spent() const;
    std::map<std::string, i64> status_counts() const;
    std::vector<Node> dump() const;
    void load(const std::vector<Node> &rows);

private:
    std::vector<Node> nodes_;
    std::unordered_map<std::string, std::size_t> index_;
};

class Engine {
public:
    void init(i64 budget);
    bool is_ready() const;
    i64 budget() const;
    i64 remaining() const;
    Status register_node(const std::string &id, int tier, i64 cost,
                         int max_rank, const std::string &prereq);
    Status learn(const std::string &id, int ranks);
    Status unlearn(const std::string &id, int ranks);
    std::string node_status(const Node &node) const;
    i64 missing_ranks(const Node &node) const;
    GameState snapshot() const;
    void restore(const GameState &state);
    const Registry &registry() const;
    Registry &registry();

private:
    Registry registry_;
    bool initialized_ = false;
    i64 budget_ = 0;
};

class Journal {
public:
    void reset(const Engine &engine);
    void record(const Engine &engine);
    bool has_baseline() const;
    Status rollback(Engine &engine, i64 steps);

private:
    std::deque<GameState> snapshots_;
};

struct ReportValues {
    i64 nodes = 0;
    i64 maxed = 0;
    i64 learned = 0;
    i64 locked = 0;
    i64 available = 0;
    i64 budget = 0;
    i64 spent = 0;
    i64 left = 0;
    i64 completion_bp = 0;
    i64 avg_tier_bp = 0;
    i64 median_cost = 0;
    i64 p90_cost = 0;
    i64 outliers = 0;
};

std::vector<std::string> lex_split(const std::string &line);
Status lex_parse_int(const std::string &token, i64 low, i64 high, i64 &value);
Status lex_parse_id(const std::string &token, std::string &value);
Status lex_parse_state(const std::string &token, std::string &value);
bool lex_decode_pair(const std::string &token, const std::string &key,
                     std::string &value);
std::string status_text(Status status);

i64 dom_score(const Node &node);
std::string dom_status(const Node &node, const Node *prereq);
i64 dom_need_ranks(const Node &node, const Node *prereq);
bool dom_prereq_ready(const Node &node, const Node *prereq);

std::vector<Node> srch_filter(const Engine &engine, int tier, bool tier_all,
                              const std::string &state);
std::vector<Node> srch_top(const Engine &engine, i64 limit);

ReportValues met_calculate(const Engine &engine);
std::string met_render_node(const Node &node, const std::string &status,
                            i64 missing);
std::string met_render_report(const ReportValues &values);

}  // namespace engine

#endif
