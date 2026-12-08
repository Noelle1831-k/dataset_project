#ifndef SECURITYWATCHER_COMMON_HPP
#define SECURITYWATCHER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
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

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr int kHighRisk = 75;
constexpr int kMaxId = 20;
constexpr int kMaxName = 28;

struct Entity {
    std::string ident;
    std::string name;
    std::string kind;
    int risk = 0;
    std::string status = "active";
    int seq = 0;
};

struct IntResult {
    i64 value = 0;
    std::string code;

    bool ok() const { return code.empty(); }
};

struct TextResult {
    std::string value;
    std::string code;

    bool ok() const { return code.empty(); }
};

struct LexResult {
    std::vector<std::string> tokens;
    std::string code;
};

struct FieldSet {
    std::map<std::string, std::string> values;

    bool has(const std::string &key) const {
        return values.find(key) != values.end();
    }

    const std::string &get(const std::string &key) const {
        return values.at(key);
    }

    std::size_t size() const {
        return values.size();
    }
};

struct FieldResult {
    FieldSet fields;
    std::string code;
};

struct EntityResult {
    Entity entity;
    std::string code;

    bool ok() const { return code.empty(); }
};

struct Result {
    bool ok = false;
    std::string line;
};

struct FilterSpec {
    bool has_status = false;
    std::string status;
    bool has_kind = false;
    std::string kind;
    int min_risk = 0;
    int max_risk = 100;
    std::string sort = "risk";
    std::string order = "desc";
    bool has_limit = false;
    int limit = 0;
};

struct FilterResult {
    FilterSpec spec;
    std::string code;
};

struct Summary {
    i64 total = 0;
    i64 active = 0;
    i64 quarantined = 0;
    i64 removed = 0;
    i64 alerts = 0;
    i64 avg_bp = 0;
    i64 median_bp = 0;
    i64 p90 = 0;
    i64 health = 0;
};

LexResult lex_split_line(const std::string &line);
FieldResult lex_parse_fields(const std::vector<std::string> &tokens,
                            std::initializer_list<const char *> allowed);
IntResult lex_parse_integer(const std::string &text, i64 low, i64 high);
TextResult lex_parse_choice(const std::string &text,
                            std::initializer_list<const char *> choices);

bool dom_valid_token(const std::string &text, std::size_t limit);
EntityResult dom_make_entity(const std::string &ident, const std::string &name,
                             const std::string &kind, int risk, int seq);
Entity dom_clone(const Entity &entity);
bool dom_is_alert(const Entity &entity);

class Registry {
public:
    Registry();
    int take_seq();
    bool add(const Entity &entity);
    void put(const Entity &entity);
    bool remove(const std::string &ident);
    const Entity *get(const std::string &ident) const;
    std::vector<Entity> all_entities() const;
    std::size_t count_status(const std::string &status) const;

private:
    std::unordered_map<std::string, Entity> by_id_;
    std::vector<std::string> order_;
    int next_seq_ = 1;
};

class JournalLog {
public:
    void record_register(const std::string &ident);
    void record_mutation(const Entity &entity);
    std::size_t size() const;
    std::pair<int, std::string> replay(Registry &registry, int count);

private:
    struct Record {
        std::string ident;
        bool had_before = false;
        Entity before;
    };
    std::vector<Record> records_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Result register_entity(const FieldSet &fields);
    Result update(const FieldSet &fields);
    Result quarantine(const FieldSet &fields);
    Result rollback(const FieldSet &fields);

private:
    Registry &registry_;
    JournalLog &journal_;
};

FilterResult parse_filters(const FieldSet &fields);
std::vector<Entity> select_entities(const std::vector<Entity> &entities,
                                    const FilterSpec &spec);
std::vector<std::string> render_rows(const std::vector<Entity> &entities);

Summary evaluate_metrics(const std::vector<Entity> &entities);
std::string format_report(const Summary &summary);

}  // namespace engine

#endif
