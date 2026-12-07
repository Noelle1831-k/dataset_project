#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline const std::vector<std::string> SPORTS = {
    "basketball", "cycling", "running", "soccer", "tennis"};
inline const std::vector<std::string> FIELDS = {"name", "sport", "skill", "avail"};
inline const std::vector<std::string> SORTS = {"skill", "avail", "id"};

struct Athlete {
    i64 id = 0;
    std::string name;
    std::string sport;
    i64 skill = 0;
    i64 avail = 0;
    i64 matches = 0;
    std::string status = "ACTIVE";
};

struct Registry {
    std::map<i64, Athlete> items;
    bool add(const Athlete& athlete);
    Athlete* get(i64 aid);
    const Athlete* get(i64 aid) const;
    bool remove(i64 aid);
    std::vector<Athlete> all() const;
    int count() const;
    i64 total_matches() const;
    int sports_count() const;
    std::map<i64, Athlete> snapshot() const;
    void restore(const std::map<i64, Athlete>& state);
};

struct Journal {
    std::vector<std::map<i64, Athlete>> entries;
    std::size_t capacity = 1000;
    void record(const std::map<i64, Athlete>& snapshot);
    bool rollback(Registry& registry, i64 steps);
    std::size_t size() const;
};

struct FilterSpec {
    bool has_sport = false;
    std::string sport;
    i64 skill_min = 1;
    i64 avail_min = 1;
    i64 avail_max = 40;
    std::string sort_mode = "id";
    i64 limit = 50;
};

struct MatchChoice {
    bool found = false;
    i64 partner = 0;
    i64 avail_gap = 0;
    i64 skill_gap = 0;
};

std::vector<std::string> tokenize(const std::string& line);
bool parse_int(const std::string& raw, i64 low, i64 high, i64& value);
bool parse_assignment(const std::string& token, std::string& field, std::string& value);
bool is_name(const std::string& raw);
bool is_sport(const std::string& raw);
bool parse_filter(const std::vector<std::string>& args, FilterSpec& spec);
bool decode_athlete(const std::vector<std::string>& tokens, Athlete& athlete, std::string& error);
bool apply_field(Athlete& athlete, const std::string& field, const std::string& raw, std::string& error);
bool can_match(const Athlete& left, const Athlete& right);
std::string athlete_line(const Athlete& athlete);
MatchChoice best_partner(const Registry& registry, const Athlete& subject);
std::vector<Athlete> filter_rows(const Registry& registry, const FilterSpec& spec);
std::vector<std::string> render_stats(const Registry& registry);
std::vector<std::string> execute(Registry& registry, Journal& journal,
                                 const std::vector<std::string>& tokens, bool& stop);
}
