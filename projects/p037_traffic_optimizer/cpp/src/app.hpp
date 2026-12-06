#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <queue>
#include <algorithm>
#include <climits>

const int MAX_ROADS = 4096;
const int MAX_NODE = 1000;
const int INF_HOPS = 1000000000;

struct Road {
    int road_id;
    int src;
    int dst;
    int distance;
    int speed;
    int congestion;
    int accidents;
    bool active;
};

struct Store {
    std::vector<Road> roads;
    std::unordered_map<int, int> by_id;

    int find(int road_id) const;
    int find_any(int road_id) const;
    int add(const Road &road);
    void deactivate(int index);
    void activate(int index);
    std::vector<int> outgoing(int node) const;
    int active_count() const;
};

struct HistoryEntry {
    int action;
    int road_index;
    int congestion;
    int accidents;
};

struct History {
    std::vector<HistoryEntry> entries;
    void record_add(int road_index);
    void record_update(int road_index, int congestion, int accidents);
    void record_delete(int road_index);
    std::string undo(Store &store);
    int size() const;
};

struct Route {
    long long cost;
    long long distance;
    long long time;
    int hops;
    std::string path;
    std::vector<int> roads;
    bool found;
};

bool parse_line(const std::string &line, std::string &command, std::vector<std::string> &args);
bool parse_int_token(const std::string &token, long long &value);
bool parse_ints(const std::vector<std::string> &args, std::vector<long long> &values);
bool in_range(long long value, long long low, long long high);
bool valid_mode(const std::string &mode);
bool argument_count(const std::vector<std::string> &args, std::size_t expected);

std::string cmd_add(Store &store, History &history, const std::vector<std::string> &args);
std::string cmd_update(Store &store, History &history, const std::vector<std::string> &args);
std::string cmd_del(Store &store, History &history, const std::vector<std::string> &args);
std::string apply_undo(Store &store, History &history);

std::string cmd_list(Store &store, const std::vector<std::string> &args);
long long edge_time(const Road &road);
long long edge_cost(const Road &road, const std::string &mode);
Route best_route(Store &store, int start, int finish, const std::string &mode);
std::string cmd_route(Store &store, const std::vector<std::string> &args);
std::string cmd_alt(Store &store, const std::vector<std::string> &args);
std::string cmd_stats(Store &store, const std::vector<std::string> &args);
std::string dispatch(Store &store, History &history, const std::string &command,
                     const std::vector<std::string> &args);

#endif
