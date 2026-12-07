#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using ll = long long;

struct Scene {
    std::string sid;
    std::string domain;
    std::string title;
    int duration = 0;
    int layers = 0;
    int complexity = 0;
    std::vector<std::string> tags;
    int revision = 1;
};

struct EdgeRow {
    std::string a;
    std::string b;
    int weight = 0;
};

using SceneMap = std::map<std::string, Scene>;
using EdgeMap = std::map<std::string, int>;

struct Snapshot {
    SceneMap scenes;
    EdgeMap edges;
};

struct Store {
    SceneMap scenes;
    EdgeMap edges;
    bool has(const std::string &sid) const;
    Scene *find(const std::string &sid);
    const Scene *find(const std::string &sid) const;
    void put(const Scene &scene);
    bool remove(const std::string &sid);
    void set_edge(const std::string &a, const std::string &b, int weight);
    int degree(const std::string &sid) const;
    std::vector<std::string> ids() const;
    std::vector<EdgeRow> edge_rows() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> stack;
    void record(const Store &store);
    int depth() const;
    int undo(Store &store, int steps);
};

std::string edge_key(const std::string &a, const std::string &b);
void split_edge_key(const std::string &key, std::string &a, std::string &b);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, ll &out);
bool is_word(const std::string &token, size_t max_len);
bool is_valid_id(const std::string &token);
bool normalize_domain(const std::string &token, std::string &out);
bool split_tags(const std::string &token, std::vector<std::string> &out);
bool int_in_range(const std::string &token, ll low, ll high, ll &value,
                  std::string &err);

std::string add_scene(Store &store, History &hist,
                      const std::vector<std::string> &args);
std::string update_scene(Store &store, History &hist,
                         const std::vector<std::string> &args);
std::string delete_scene(Store &store, History &hist,
                         const std::vector<std::string> &args);
std::string link_scenes(Store &store, History &hist,
                        const std::vector<std::string> &args);
std::string undo_command(Store &store, History &hist,
                         const std::vector<std::string> &args);
std::string query_scenes(Store &store,
                         const std::vector<std::string> &args);
std::string rank_scenes(Store &store,
                        const std::vector<std::string> &args);
std::string stats_scenes(Store &store,
                         const std::vector<std::string> &args);
std::string dispatch(Store &store, History &hist,
                     const std::vector<std::string> &tokens);

#endif
