#ifndef THUMBNAIL_COMMON_HPP
#define THUMBNAIL_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, NotFound, Empty, Exists, Limit };

struct Entity {
    std::string ident;
    int width = 0;
    int height = 0;
    std::string title;
    std::string style;
    std::string filter_name;
    std::string state;
    int revision = 1;
    int renders = 0;
    int score = 0;
    i64 checksum = 0;
};

struct Result {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

constexpr int DIM_MIN = 64;
constexpr int DIM_MAX = 4096;
constexpr int MAX_ENTITIES = 256;
constexpr i64 HASH_MOD = 1000000007;

struct Tokenized {
    bool ok = false;
    std::vector<std::string> tokens;
};

struct KeyValue {
    bool ok = false;
    std::string key;
    std::string value;
};

Tokenized split_line(const std::string &line);
bool parse_int(const std::string &token, i64 &out);
bool in_range(i64 value, i64 low, i64 high);
KeyValue parse_key_value(const std::string &token);
bool valid_identifier(const std::string &token);
bool valid_title(const std::string &token);
std::string status_code(Status status);

Entity build_entity(const std::string &ident, int width, int height,
                    const std::string &title, const std::string &style,
                    const std::string &filter_name);
i64 score_for(int width, int height, const std::string &title,
              const std::string &style, const std::string &filter_name);
i64 checksum_for(const Entity &entity);
void apply_render(Entity &entity);

class Registry {
public:
    int count() const;
    int ready_count() const;
    Entity *find(const std::string &ident);
    const Entity *find(const std::string &ident) const;
    bool has(const std::string &ident) const;
    bool add(const Entity &entity);
    bool remove(const std::string &ident);
    std::vector<Entity> ordered() const;
    std::vector<Entity> snapshot() const;
    void restore(const std::vector<Entity> &snapshot);

private:
    std::unordered_map<std::string, Entity> items_;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry);
    Result create(const std::vector<std::string> &tokens) const;
    Result update(const std::vector<std::string> &tokens) const;
    Result remove(const std::vector<std::string> &tokens) const;
    Result render(const std::vector<std::string> &tokens) const;

private:
    Registry &registry_;
};

class JournalLog {
public:
    struct RollbackResult {
        Status status = Status::Ok;
        int remaining = 0;
    };

    explicit JournalLog(const std::vector<Entity> &initial_snapshot);
    int history() const;
    void record(const std::string &label, const std::vector<Entity> &snapshot);
    RollbackResult rollback(Registry &registry, int steps);
    const std::string &last_label() const;

private:
    struct Record {
        std::string label;
        std::vector<Entity> snapshot;
    };
    std::vector<Record> records_;
};

Result filter_projects(const Registry &registry,
                       const std::vector<std::string> &tokens);
Result leaderboard(const Registry &registry,
                   const std::vector<std::string> &tokens);

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry &registry);
    std::string project_line(const std::string &ident) const;
    std::string summary_line() const;

private:
    const Registry &registry_;
};

} // namespace engine

#endif
