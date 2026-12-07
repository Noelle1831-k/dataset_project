#pragma once
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <initializer_list>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Limit, Syntax };
struct LexError { Status code; };

struct Entity {
    std::string ident, name;
    i64 baseline = 0, threshold = 1, revision = 0;
    std::vector<i64> points;
    Entity();
    Entity(std::string id, std::string label, i64 base, i64 limit);
    bool add_point(i64 value);
    i64 deviation(i64 value) const;
    int anomaly_count() const;
    Entity clone() const;
    std::string status() const;
};
Entity make_entity(const std::string &ident, const std::string &name, i64 baseline, i64 threshold);

struct Registry {
    std::map<std::string, Entity> entities;
    i64 created = 0, deleted = 0, mutations = 0;
    int size() const;
    bool has(const std::string &ident) const;
    Entity *get(const std::string &ident);
    bool add(const Entity &entity);
    bool remove(const std::string &ident);
    void mark_mutation();
    std::vector<Entity> ordered() const;
    Registry clone() const;
};

struct Journal {
    std::deque<std::pair<std::string, Registry>> entries;
    int limit = 100;
    int record(const std::string &operation, const Registry &snapshot);
    bool rollback(std::string &operation, Registry &snapshot);
    int depth() const;
    std::vector<std::string> operations() const;
};

struct Lexed { std::string command; std::vector<std::string> tokens; };
struct Pairs { std::map<std::string, std::string> values; };
std::string status_text(Status status);
Lexed split_line(const std::string &line);
Pairs parse_pairs(const std::vector<std::string> &tokens);
i64 decode_int(const std::string &raw, i64 low, i64 high);
std::string decode_id(const std::string &raw);
std::string decode_name(const std::string &raw);
void require_keys(const Pairs &pairs, std::initializer_list<const char *> required);
void allow_keys(const Pairs &pairs, std::initializer_list<const char *> required,
                std::initializer_list<const char *> optional);

struct Summary { i64 n, mean, median, anomalies, maxdev, score, rate; };
Summary summarize(const Entity &entity);
std::string render_summary_line(const std::string &label, const Summary &stats);
i64 entity_score(const Entity &entity);
std::string render_analysis(const Entity &entity);
std::string render_item(const Entity &entity);

struct Query { std::string filter, sort, order; int limit; };
Query parse_query(const Pairs &pairs);
std::vector<Entity> select_entities(const Registry &registry, const Query &query);
std::vector<std::string> list_entities(const Registry &registry, const Pairs &pairs);
std::vector<Entity> filter_rows(const Registry &registry, const Query &query);
i64 sort_primary(const Entity &entity, const std::string &key);

struct Engine {
    Registry registry;
    Journal journal;
    void snapshot(const std::string &operation);
    std::vector<std::string> execute(const std::string &command, const Pairs &pairs);
};
}
