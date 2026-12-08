#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <initializer_list>
#include <inttypes.h>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 TIER_MIN = 1;
constexpr i64 TIER_MAX = 9;
constexpr i64 PATTERN_MAX = 5;
constexpr i64 HUE_MAX = 359;
constexpr std::size_t REGISTRY_CAPACITY = 256;
constexpr std::size_t JOURNAL_DEPTH = 64;
constexpr std::size_t MAX_LINE = 4096;

class ProtocolError : public std::exception {
public:
    explicit ProtocolError(const std::string &code) : code_(code) {}
    const char *what() const noexcept override { return code_.c_str(); }
    std::string code() const { return code_; }
private:
    std::string code_;
};

struct Fields {
    std::map<std::string, std::string> values;
    bool has(const std::string &key) const;
    std::string get(const std::string &key) const;
};

struct ParsedLine {
    std::string verb;
    Fields fields;
};

ParsedLine parse_line(const std::string &raw);
i64 to_int(const std::string &value);
i64 demand_int(const Fields &fields, const std::string &key, i64 low, i64 high);
bool opt_int(const Fields &fields, const std::string &key, i64 low, i64 high, i64 *out);
std::string demand_text(const Fields &fields, const std::string &key);
bool opt_text(const Fields &fields, const std::string &key, std::string *out);
bool token_ok(const std::string &value);
void require_keys(const Fields &fields, const std::vector<std::string> &allowed);

struct SpeciesInfo {
    i64 base_hue;
    std::string favored;
};

struct Creature {
    std::string cid;
    std::string name;
    std::string species;
    i64 head = 1;
    i64 body = 1;
    i64 wings = 1;
    i64 tail = 1;
    i64 pattern = 0;
    i64 hue = 0;
    i64 gen = 1;
};

const std::map<std::string, SpeciesInfo> &species_table();
bool species_known(const std::string &name);
bool part_known(const std::string &part);
i64 part_tier(const Creature &creature, const std::string &part);
void raise_tier(Creature &creature, const std::string &part);
Creature clone_creature(const Creature &creature);
i64 symmetry_bp(const Creature &creature);
i64 hue_bp(const Creature &creature);
i64 power(const Creature &creature);
i64 rarity(const Creature &creature);
i64 score_of(const Creature &creature);
std::string describe(const Creature &creature);

struct Snapshot {
    std::vector<std::string> ids;
    std::map<std::string, Creature> records;
};

class Registry {
public:
    explicit Registry(std::size_t capacity = REGISTRY_CAPACITY);
    bool has(const std::string &cid) const;
    Creature *find(const std::string &cid);
    const Creature *peek(const std::string &cid) const;
    bool full() const;
    std::size_t size() const;
    void add(const Creature &creature);
    bool remove(const std::string &cid);
    std::vector<Creature> all() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    std::vector<std::pair<std::string, i64>> species_counts() const;
private:
    std::size_t capacity_;
    std::map<std::string, Creature> items_;
    std::vector<std::string> order_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t max_depth = JOURNAL_DEPTH);
    void record(const Snapshot &state);
    std::size_t depth() const;
    std::vector<Snapshot> undo(i64 steps, i64 *undone);
    void clear();
private:
    std::size_t max_depth_;
    std::vector<Snapshot> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> create(const Fields &fields);
    std::vector<std::string> evolve(const Fields &fields);
    std::vector<std::string> remove(const Fields &fields);
    std::vector<std::string> rollback(const Fields &fields);
    Registry &registry();
private:
    Registry &registry_;
    JournalLog &journal_;
};

struct FilterOptions {
    std::string cid;
    std::string species;
    bool has_min = false;
    i64 min_score = 0;
    bool has_max = false;
    i64 max_score = 0;
    std::string sort_key = "score";
    bool descending = true;
    i64 limit = 0;
};

bool sort_key_known(const std::string &key);
std::vector<const Creature *> select(const std::vector<Creature> &population,
                                     const FilterOptions &options);
std::vector<const Creature *> leaderboard(const std::vector<Creature> &population, i64 k);
std::vector<std::string> render_filter(const std::vector<const Creature *> &rows);
std::vector<std::string> render_leaderboard(const std::vector<const Creature *> &rows);

struct Stats {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 min = 0;
    i64 max = 0;
    i64 outliers = 0;
};

struct ScoreCalculator {
    i64 operator()(const Creature &creature) const;
};

Stats evaluate_metrics(const std::vector<Creature> &population);
std::vector<std::pair<std::string, i64>> count_species(const std::vector<Creature> &population);
std::string render_stats(const Stats &stats,
                         const std::vector<std::pair<std::string, i64>> &species);

int run_cli(std::istream &input, std::ostream &output);

}  // namespace engine
