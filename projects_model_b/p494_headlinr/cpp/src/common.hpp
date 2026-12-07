#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using FieldMap = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Exists, Empty };

struct Article {
    std::string id;
    std::string topic;
    std::string source;
    i64 quality = 0;
    i64 length = 0;
    i64 seq = 0;
};

struct RegistryState {
    std::unordered_map<std::string, Article> items;
    i64 next_seq = 1;
};

struct Snapshot {
    RegistryState registry;
    std::map<std::string, i64> preferences;
};

struct Registry {
    std::unordered_map<std::string, Article> items;
    i64 next_seq = 1;
    Article* get(const std::string& id);
    bool add(const Article& article);
    bool remove(const std::string& id);
    std::vector<Article> values() const;
    RegistryState snapshot() const;
    void restore(const RegistryState& state);
    std::size_t count() const;
};

struct Journal {
    std::vector<Snapshot> entries;
    void capture(const Registry& registry, const std::map<std::string, i64>& prefs);
    int rollback(int count, Registry& registry, std::map<std::string, i64>& prefs);
};

struct Parsed {
    std::string command;
    FieldMap fields;
    Status status = Status::Ok;
};

struct FeedRow {
    Article article;
    i64 score = 0;
};

struct Metrics {
    i64 articles = 0;
    i64 topics = 0;
    i64 sources = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 words = 0;
    std::string top = "-";
};

struct Operations {
    Registry* registry = nullptr;
    Journal* journal = nullptr;
    std::map<std::string, i64> preferences;
    std::vector<std::string> publish(const FieldMap& fields);
    std::vector<std::string> revise(const FieldMap& fields);
    std::vector<std::string> retract(const FieldMap& fields);
    std::vector<std::string> set_preference(const FieldMap& fields);
};

std::string trim_copy(const std::string& text);
std::vector<std::string> split_ws(const std::string& line);
std::string upper_copy(const std::string& text);
bool is_slug(const std::string& value);
bool parse_i64(const std::string& value, i64 low, i64 high, i64& output);
Parsed parse_line(const std::string& line);

bool valid_article(const Article& article);
i64 article_score(const Article& article, i64 preference);

std::vector<FeedRow> build_feed(Registry& registry, const std::map<std::string, i64>& prefs,
                                const std::string& topic, const std::string& source, int limit);
std::vector<std::string> render_feed(Registry& registry, const std::map<std::string, i64>& prefs,
                                     const std::string& topic, const std::string& source, int limit);
Metrics compute_metrics(Registry& registry);
std::vector<std::string> render_report(Registry& registry, const std::map<std::string, i64>& prefs);
}
