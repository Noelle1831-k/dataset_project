#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

inline constexpr i64 MAX_LEVEL = 12;
inline constexpr i64 MAX_TROOPS = 50000;
inline constexpr i64 MIN_MARCH = 100;
inline constexpr i64 MAX_TERRITORY = 99;
inline constexpr i64 MAX_RESOURCE = 1000000;
inline constexpr i64 MAX_QUERY = 1000000000;

extern const std::array<std::string, 4> ASSETS;

struct EngineError {
    std::string code;
    explicit EngineError(std::string value) : code(std::move(value)) {}
};

struct Kingdom {
    std::string kid;
    std::string house;
    i64 gold = 0;
    i64 grain = 0;
    i64 troops = 0;
    std::array<i64, 4> assets{};
    std::set<int> held;
    std::string status = "active";

    i64 score() const;
    int holdings() const;
};

struct Totals {
    i64 gold = 0;
    i64 grain = 0;
    i64 troops = 0;
};

Kingdom make_kingdom(const std::string &kid, const std::string &house, i64 gold, i64 grain);
i64 develop_cost(i64 level);
std::pair<i64, i64> recruit_cost(i64 troops);
i64 march_power(i64 sent, i64 barracks, i64 wall);
i64 garrison_for(int index);
std::pair<int, std::string> parse_territory(const std::string &text);
int asset_index(const std::string &name);

class Registry {
public:
    i64 turn = 0;

    std::size_t size() const;
    bool has(const std::string &kid) const;
    void add(const Kingdom &kingdom);
    Kingdom *get(const std::string &kid);
    const Kingdom *get(const std::string &kid) const;
    bool remove(const std::string &kid);
    void restore(const std::string &kid, const Kingdom &kingdom);
    std::vector<Kingdom *> all();
    Totals totals() const;

private:
    std::unordered_map<std::string, Kingdom> by_id_;
    std::vector<std::string> order_;
};

struct JournalEntry {
    std::string kid;
    bool has_before = false;
    Kingdom before;
    std::string kind;
    i64 turn = 0;
};

class Journal {
public:
    void capture(const std::string &kid, const Kingdom *before, const std::string &kind, i64 turn);
    std::size_t size() const;
    std::pair<i64, i64> rollback(Registry &registry, i64 steps);

private:
    std::deque<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);

    std::vector<std::string> found(const std::string &kid, const std::string &house,
                                   i64 gold, i64 grain);
    std::vector<std::string> develop(const std::string &kid, const std::string &asset);
    std::vector<std::string> recruit(const std::string &kid, i64 troops);
    std::vector<std::string> march(const std::string &kid, int index,
                                   const std::string &territory, i64 sent);

private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> split_line(const std::string &line);
bool is_command_word(const std::string &token);
std::vector<std::pair<std::string, std::string>> split_pairs(const std::vector<std::string> &tokens);
std::map<std::string, std::string> pair_map(const std::vector<std::pair<std::string, std::string>> &pairs);
void require_keys(const std::map<std::string, std::string> &mapping,
                  const std::vector<std::string> &required,
                  const std::vector<std::string> &allowed);
i64 decode_int(const std::string &text, i64 low, i64 high, const std::string &code = "RANGE");
std::string decode_id(const std::string &text);
std::string decode_house(const std::string &text);
std::string decode_asset(const std::string &text);

i64 key_value(const Kingdom &kingdom, const std::string &field);
std::vector<Kingdom *> scan_range(const std::vector<Kingdom *> &kingdoms, const std::string &field,
                                  i64 low, i64 high);
std::vector<Kingdom *> rank_order(std::vector<Kingdom *> kingdoms, const std::string &field);
std::vector<std::string> leaderboard(Registry &registry, const std::string &field, i64 k,
                                     i64 low, i64 high);

i64 mean_int(const std::vector<i64> &values);
i64 median_int(const std::vector<i64> &values);
i64 percentile_floor(const std::vector<i64> &values, int pct);
i64 outlier_count(const std::vector<i64> &values);
std::string format_kingdom(const Kingdom &kingdom);
std::string format_assets(const Kingdom &kingdom);
std::string state_line(Registry &registry, Journal &journal);
std::string score_line(const std::vector<i64> &scores);
std::vector<std::string> global_report(Registry &registry, Journal &journal,
                                       const std::vector<i64> &scores);

}  // namespace engine
