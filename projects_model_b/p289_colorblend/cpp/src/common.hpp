#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Changes = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Failure {
    std::string code;
    explicit Failure(const std::string &value) : code(value) {}
};

struct Entity {
    std::string ident;
    std::string color;
    i64 opacity = 0;
    i64 position = 0;
    std::string direction;
};

std::vector<std::string> lex_split(const std::string &line);
i64 lex_int(const std::string &text, i64 low, i64 high);
std::string lex_id(const std::string &text);
std::string lex_color(const std::string &text);
std::string lex_direction(const std::string &text);
std::pair<std::string, std::string> lex_pair(const std::string &text);
std::string lex_upper(const std::string &text);

Entity dom_build(const std::string &ident, const std::string &color,
                 i64 opacity, i64 position, const std::string &direction);
i64 dom_strength(const Entity &entity);
Entity dom_with_changes(const Entity &entity, const Changes &changes);
bool dom_same(const Entity &left, const Entity &right);
i64 dom_direction_rank(const std::string &direction);

class Registry {
public:
    void add(const Entity &entity);
    const Entity &get(const std::string &ident) const;
    void replace(const Entity &entity);
    Entity remove(const std::string &ident);
    void restore(const Entity &entity);
    void drop(const std::string &ident);
    std::vector<Entity> values() const;
    std::vector<i64> opacities() const;
    std::size_t size() const;
private:
    std::unordered_map<std::string, Entity> items_;
};

struct JournalEntry {
    std::string action;
    std::string ident;
    Entity before;
    bool has_before = false;
};

class JournalLog {
public:
    void record(const std::string &action, const Entity &entity,
                const Entity *before);
    i64 rollback(Registry &registry, i64 amount);
    std::size_t remaining() const;
    std::string last_action() const;
private:
    std::deque<JournalEntry> entries_;
};

std::string ops_alert(const Entity &entity);
Changes ops_parse_changes(const std::vector<std::string> &tokens);

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry);
    std::string create(const std::vector<std::string> &tokens);
    std::string update(const std::vector<std::string> &tokens);
    std::string remove(const std::vector<std::string> &tokens);
    std::string rollback(const std::vector<std::string> &tokens);
    Registry &registry;
    JournalLog journal;
};

struct FilterQuery {
    i64 min_opacity = 0;
    i64 max_opacity = 10000;
    i64 min_position = 0;
    i64 max_position = 10000;
    bool has_direction = false;
    bool has_color = false;
    std::string direction;
    std::string color;
};

FilterQuery srch_parse_filters(const std::vector<std::string> &tokens);
bool srch_matches(const Entity &entity, const FilterQuery &query);
std::vector<Entity> srch_filter(const std::vector<Entity> &entities,
                                const std::vector<std::string> &tokens);
std::vector<Entity> srch_leaderboard(const std::vector<Entity> &entities,
                                     i64 amount);
std::string srch_ids(const std::vector<Entity> &entities);

struct MetricBundle {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

MetricBundle met_evaluate(std::vector<i64> values);
std::string met_render_aggregate(const MetricBundle &bundle);
std::string met_render_entity(const Entity &entity, const std::string &alert);

}  // namespace engine
