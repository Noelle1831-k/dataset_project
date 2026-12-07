#pragma once
#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Road {
    std::string id;
    int a;
    int b;
    int distance;
    int traffic;
    int quality;
};

struct Store {
    std::map<std::string, Road> roads;
    Road *get(const std::string &id);
    void put(const Road &road);
    bool remove(const std::string &id);
    int count() const;
    std::vector<Road> all() const;
    std::vector<Road> sorted_roads() const;
    std::vector<int> node_ids() const;
    std::map<int, std::vector<std::pair<int, Road>>> adjacency() const;
};

struct ParseError {
    std::string code;
};

struct RouteArgs {
    int src;
    int dst;
};

struct RankArgs {
    int limit;
    int min_quality;
    int max_traffic;
};

struct RankRow {
    int position;
    Road road;
    int road_score;
};

struct Stats {
    int roads;
    int nodes;
    long long total;
    long long average;
    int minimum;
    int maximum;
    int incidents;
    int components;
};

struct PathState {
    long long cost;
    int hops;
    std::vector<int> path;
};

struct PathResult {
    bool ok;
    std::string error;
    long long cost;
    int hops;
    std::vector<int> path;
};

struct HistoryEntry {
    std::string action;
    Road road;
};

long long parse_integer(const std::string &token);
int bounded(const std::string &token, int low, int high);
std::string parse_road_id(const std::string &token);
Road parse_add(const std::vector<std::string> &args);
Road parse_update(const std::vector<std::string> &args);
std::string parse_delete(const std::vector<std::string> &args);
RouteArgs parse_route(const std::vector<std::string> &args);
RankArgs parse_rank(const std::vector<std::string> &args);

std::string add_road(Store &store, std::vector<HistoryEntry> &history, const Road &road);
std::string update_road(Store &store, std::vector<HistoryEntry> &history, const Road &update);
std::string delete_road(Store &store, std::vector<HistoryEntry> &history, const std::string &id);

bool record_action(std::vector<HistoryEntry> &history, const std::string &action, const Road &road);
bool undo(Store &store, std::vector<HistoryEntry> &history, std::string &action, std::string &id);

long long edge_cost(const Road &road);
bool matches_filters(const Road &road, int min_quality, int max_traffic);
bool is_incident(const Road &road);
PathResult shortest_path(const Store &store, int src, int dst);

int road_score(const Road &road);
std::vector<RankRow> rank_roads(const Store &store, int limit, int min_quality, int max_traffic);

Stats network_stats(const Store &store);
