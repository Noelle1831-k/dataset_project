#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, Syntax, BadArg, Range, Duplicate, Full, NotFound, Empty };

struct Entity {
    std::string id;
    std::string topic;
    std::string category;
    i64 sentiment = 0;
    i64 reach = 0;
    i64 engagement = 0;
};

struct FilterQuery {
    bool has_id = false;
    bool has_category = false;
    bool has_min_reach = false;
    bool has_max_reach = false;
    bool has_min_score = false;
    bool has_max_score = false;
    bool has_sentiment = false;
    std::string id;
    std::string category;
    std::string sort = "score";
    std::string order = "desc";
    i64 min_reach = 0;
    i64 max_reach = 0;
    i64 min_score = 0;
    i64 max_score = 0;
    i64 sentiment = 0;
    i64 limit = 500;
};

struct Summary {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
    std::string top = "-";
};

std::vector<std::string> lex_line(const std::string &line);
Status parse_pairs(const std::vector<std::string> &tokens,
                   const std::set<std::string> &allowed,
                   std::map<std::string, std::string> &pairs);
Status parse_int(const std::string &text, i64 low, i64 high, i64 &value);
Status parse_category(const std::string &text, std::string &category);
std::string error_line(Status status);

bool valid_word(const std::string &text, std::size_t limit, const std::string &extra);
i64 trend_score(const Entity &entity);
Status make_trend(const std::map<std::string, std::string> &pairs, Entity &entity);
Status change_trend(const Entity &current,
                    const std::map<std::string, std::string> &pairs,
                    Entity &revised);

class Registry {
public:
    Status add(const Entity &entity);
    void put(const Entity &entity);
    void discard(const std::string &id);
    bool remove(const std::string &id, Entity &out);
    const Entity *find(const std::string &id) const;
    std::size_t count() const;
    std::vector<Entity> values() const;

private:
    std::unordered_map<std::string, Entity> items_;
};

class Journal {
public:
    void record_add(const std::string &id);
    void record_before(const Entity &entity);
    std::size_t size() const;
    i64 rollback(Registry &registry, i64 steps);

private:
    struct Entry {
        bool add_mode = true;
        std::string id;
        Entity before;
    };
    std::vector<Entry> entries_;
};

void reg_init(Registry &registry);
Status reg_add(Registry &registry, const Entity &entity);
void reg_put(Registry &registry, const Entity &entity);
void reg_discard(Registry &registry, const std::string &id);
bool reg_remove(Registry &registry, const std::string &id, Entity &out);
const Entity *reg_find(const Registry &registry, const std::string &id);
std::size_t reg_count(const Registry &registry);
std::vector<Entity> reg_values(const Registry &registry);

void jrn_init(Journal &journal);
void jrn_record_add(Journal &journal, const std::string &id);
void jrn_record_before(Journal &journal, const Entity &entity);
std::size_t jrn_size(const Journal &journal);
i64 jrn_rollback(Registry &registry, Journal &journal, i64 steps);

Status decode_filter(const std::vector<std::string> &tokens, FilterQuery &query);
std::vector<Entity> select_records(const std::vector<Entity> &items,
                                   const FilterQuery &query);
std::vector<std::string> run_filter(const std::vector<Entity> &items,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> leaderboard(const std::vector<Entity> &items,
                                     const std::vector<std::string> &tokens);

Summary summarize(const std::vector<Entity> &items);
std::vector<std::string> run_report(const std::vector<Entity> &items);

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> track(const std::vector<std::string> &tokens);
    std::vector<std::string> update(const std::vector<std::string> &tokens);
    std::vector<std::string> remove(const std::vector<std::string> &tokens);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);

private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> ops_track(OperationEngine &engine,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> ops_update(OperationEngine &engine,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> ops_remove(OperationEngine &engine,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> ops_rollback(OperationEngine &engine,
                                      const std::vector<std::string> &tokens);
}  // namespace engine
