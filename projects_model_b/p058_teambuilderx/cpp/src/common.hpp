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
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Athlete {
    std::string ident;
    std::string sport;
    std::string role;
    i64 rating = 0;
    i64 salary = 0;
    i64 sessions = 0;
    i64 train(i64 delta);
};

struct Snapshot {
    i64 budget = 0;
    std::vector<Athlete> players;
};

struct Registry {
    i64 budget = 100000;
    std::map<std::string, Athlete> players;
    bool has(const std::string &ident) const;
    Athlete *get(const std::string &ident);
    bool add(const Athlete &athlete);
    bool remove(const std::string &ident);
    std::vector<Athlete> all() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
    int size() const;
};

class Journal {
private:
    std::deque<Snapshot> snapshots_;
public:
    void record(const Registry &registry);
    int depth() const;
    bool rollback(Registry &registry, i64 count, std::string &error);
};

struct Summary {
    i64 count = 0;
    i64 salary = 0;
    i64 sessions = 0;
    i64 average = 0;
    i64 median = 0;
    i64 maximum = 0;
};

struct Engine {
    Registry registry;
    Journal journal;
    bool sign(const std::vector<std::string> &args, std::string &out, std::string &error);
    bool train(const std::vector<std::string> &args, std::string &out, std::string &error);
    bool trade(const std::vector<std::string> &args, std::string &out, std::string &error);
    bool match(const std::vector<std::string> &args, std::string &out, std::string &error);
    bool rollback(const std::vector<std::string> &args, std::string &out, std::string &error);
    bool report(const std::vector<std::string> &args, std::string &out, std::string &error);
    bool dispatch(const std::string &command, const std::vector<std::string> &args,
                  std::string &out, std::string &error);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, i64 low, i64 high, i64 &value, std::string &error);
bool parse_word(const std::string &text, std::size_t low, std::size_t high,
                std::string &word, std::string &error);
bool require_sport(const std::string &text, std::string &error);
bool require_role(const std::string &text, std::string &error);
bool build_athlete(const std::vector<std::string> &tokens, Athlete &athlete, std::string &error);
std::vector<Athlete> filter_sport(const std::vector<Athlete> &players, const std::string &sport);
std::vector<Athlete> rank_top(const std::vector<Athlete> &players, std::size_t limit);
std::vector<std::string> top_ids(const std::vector<Athlete> &players, std::size_t limit);
Summary summarize(const std::vector<Athlete> &players);
std::string render_report(const std::vector<Athlete> &players,
                          const std::vector<std::string> &ranked,
                          i64 budget, const std::string &scope);

}  // namespace engine
