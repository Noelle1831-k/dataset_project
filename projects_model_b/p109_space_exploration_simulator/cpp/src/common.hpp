#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, Syntax, Range, Exists, Capacity, History };
enum class PlanetKind { Rocky, Gas, Ice };
enum class Field { Resource, Danger, Civ, Fleet, Tech, Score };
enum class Compare { Lt, Le, Gt, Ge, Eq };

struct Planet {
    std::string pid;
    PlanetKind kind;
    int resource;
    int danger;
    int civ;
    int fleet;
    int tech;
};

struct ParsedInt {
    bool ok;
    int value;
    Status error;
};

namespace lex {
std::vector<std::string> tokenize(const std::string &line);
ParsedInt parse_int(const std::string &token, int low, int high);
bool parse_id(const std::string &token);
bool parse_kind(const std::string &token, PlanetKind &kind);
bool parse_field(const std::string &token, Field &field);
bool parse_op(const std::string &token, Compare &op);
}

namespace dom {
Planet make_planet(const std::string &pid, PlanetKind kind, int resource, int danger, int civ);
i64 score_of(const Planet &planet);
std::string status_of(const Planet &planet);
int field_value(const Planet &planet, Field field);
std::pair<int, int> field_bounds(Field field);
bool assign_field(Planet &planet, Field field, int value);
bool upgrade_proposal(const Planet &planet, Field field, int amount, int &proposed);
}

class Registry {
public:
    explicit Registry(std::size_t capacity = 200);
    bool add(const Planet &planet);
    bool remove(const std::string &pid);
    Planet *find(const std::string &pid);
    const Planet *find(const std::string &pid) const;
    std::size_t count() const;
    std::map<std::string, Planet> snapshot() const;
    void restore(const std::map<std::string, Planet> &snapshot);
    std::vector<const Planet *> sorted_planets() const;
    std::map<std::string, int> status_counts() const;
private:
    std::size_t capacity_;
    std::map<std::string, Planet> planets_;
};

class Journal {
public:
    explicit Journal(const Registry &registry);
    void record(const Registry &registry);
    int rollback(int steps, Registry &registry);
    std::size_t depth() const;
private:
    std::vector<std::map<std::string, Planet>> snapshots_;
};

class Operations {
public:
    Operations(Registry &registry, Journal &journal);
    std::string register_colony(const std::vector<std::string> &tokens);
    std::string upgrade(const std::vector<std::string> &tokens);
    std::string remove(const std::vector<std::string> &tokens);
    std::string rollback(const std::vector<std::string> &tokens);
private:
    Registry &registry_;
    Journal &journal_;
};

namespace srch {
std::vector<const Planet *> filter(const Registry &registry, Field field,
                                   Compare op, int value);
std::vector<const Planet *> leaderboard(const Registry &registry, Field field, int limit);
std::pair<int, int> metric_span(const Registry &registry, Field field);
}

namespace met {
int mean_value(const std::vector<int> &values);
int median_value(const std::vector<int> &values);
int nearest_rank(const std::vector<int> &values, int percent);
std::pair<std::string, int> outlier(const Registry &registry);
std::vector<std::string> report_lines(const Registry &registry);
}
}
#endif
