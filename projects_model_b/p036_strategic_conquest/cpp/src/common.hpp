#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Province {
    std::string pid;
    int index = 0;
    std::string terrain;
    std::string owner;
    i64 garrison = 0;
    i64 value = 0;
};

struct Army {
    std::string aid;
    std::string owner;
    i64 strength = 0;
    std::string location;
};

struct Registry {
    bool initialized = false;
    i64 turn = 0;
    std::map<std::string, Province> provinces;
    std::map<std::string, Army> armies;

    void create_world(int count);
    Army add_army(const std::string &aid, const std::string &owner, i64 strength);
    const Province *get_province(const std::string &pid) const;
    Province *get_province(const std::string &pid);
    const Army *get_army(const std::string &aid) const;
    Army *get_army(const std::string &aid);
    void remove_army(const std::string &aid);
    std::vector<std::string> owner_names() const;
    std::tuple<i64, i64, i64> totals() const;
    Registry snapshot() const { return *this; }
    void restore(const Registry &state) { *this = state; }
};

struct JournalEntry {
    std::string label;
    Registry state;
};

struct JournalLog {
    std::deque<JournalEntry> entries;
    void clear();
    void record(const std::string &label, const Registry &registry);
    std::string rollback(Registry &registry, int steps, int &depth);
    int depth() const;
};

struct Mutation {
    Status status = Status::Ok;
    std::string error;
    i64 turn = 0;
    i64 provinces = 0;
    std::string army;
    std::string owner;
    std::string result;
    std::string target;
    std::string province_owner;
    i64 strength = 0;
    i64 garrison = 0;

    Mutation() = default;
    Mutation(Status code, const std::string &message) : status(code), error(message) {}
};

struct Request {
    std::string verb;
    std::map<std::string, std::string> fields;
    std::string error;
};

struct FilterSet {
    bool has_owner = false;
    bool has_terrain = false;
    bool has_status = false;
    bool has_min_garrison = false;
    std::string owner;
    std::string terrain;
    std::string status;
    i64 min_garrison = 0;
};

struct OwnerRank {
    std::string owner;
    i64 score = 0;
    i64 provinces = 0;
    i64 armies = 0;
    i64 strength = 0;
    i64 garrison = 0;
};

struct Summary {
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 total = 0;
};

struct OperationEngine {
    Registry &registry;
    JournalLog &journal;
    Mutation initialize(const std::string &count_raw);
    Mutation register_army(const std::string &aid, const std::string &owner, const std::string &strength_raw);
    Mutation act(const std::string &aid, const std::string &pid);
};

Request parse_request(const std::string &line);
bool parse_integer(const std::string &raw, i64 low, i64 high, i64 &value, std::string &error);
bool parse_identifier(const std::string &raw, std::string &error);
bool unknown_keys(const std::map<std::string, std::string> &fields, std::initializer_list<const char *> allowed);
bool missing_keys(const std::map<std::string, std::string> &fields, std::initializer_list<const char *> required);

Province build_province(int index);
i64 terrain_bonus(const std::string &terrain, bool defense);
std::string province_status(const Province &province);
i64 attack_power(const Army &army, const Province &province);
i64 defense_power(const Province &province);

std::vector<Province> filter_provinces(const Registry &registry, const FilterSet &filters);
std::vector<OwnerRank> collect_rankings(const Registry &registry);
std::vector<OwnerRank> apply_top(const std::vector<OwnerRank> &rankings, i64 top);

Summary summarize_scores(const std::vector<i64> &scores);
std::string render_province(const Province &province);
std::string render_rank(int position, const OwnerRank &row);
std::string report_header(const std::tuple<i64, i64, i64> &totals, std::size_t ranking_count, const Summary &summary);
}
