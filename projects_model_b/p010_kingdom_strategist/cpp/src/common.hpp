#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 kIntMin = -2000000000LL;
constexpr i64 kIntMax = 2000000000LL;

inline constexpr char kActive[] = "ACTIVE";
inline constexpr char kFallen[] = "FALLEN";

struct Args {
    std::map<std::string, std::string> values;

    bool has(const std::string& key) const;
    std::string get_or(const std::string& key, const std::string& fallback) const;
};

struct ParseResult {
    bool accepted = false;
    std::string command;
    Args args;
    std::string error;
};

ParseResult parse_line(const std::string& line);
std::optional<i64> decode_int(const std::string& raw);
std::optional<i64> positive_arg(const Args& args, const std::string& key,
                                i64 maximum = kIntMax);
std::optional<i64> nonnegative_arg(const Args& args, const std::string& key,
                                   i64 maximum = kIntMax);
bool has_all(const Args& args, const std::vector<std::string>& keys);

struct Kingdom {
    std::string kid;
    std::string name;
    std::string terrain;
    i64 farm = 1;
    i64 mine = 1;
    i64 barracks = 1;
    i64 walls = 1;
    i64 grain = 0;
    i64 gold = 0;
    i64 troops = 0;
    i64 morale = 60;
    i64 wins = 0;
    i64 losses = 0;
    std::string status = kActive;
};

using Snapshot = std::vector<Kingdom>;

struct TerrainBonus {
    i64 attack = 0;
    i64 defense = 0;
};

bool valid_word(const std::string& value);
bool is_sector(const std::string& value);
std::optional<TerrainBonus> terrain_bonus(const std::string& terrain);
std::optional<Kingdom> make_kingdom(const std::string& kid, const std::string& name,
                                    const std::string& terrain, i64 grain,
                                    i64 gold, i64 troops);
i64 kingdom_score(const Kingdom& kingdom);

class Registry {
public:
    void add(const Kingdom& kingdom);
    Status locate(const std::string& kid, Kingdom*& result);
    bool has(const std::string& kid) const;
    Snapshot snapshot() const;
    void restore(const Snapshot& records);
    std::size_t count() const;
    std::size_t active_count() const;
    std::size_t created() const;
    std::size_t mutations() const;

private:
    std::map<std::string, Kingdom> items_;
    std::vector<std::string> order_;
    std::size_t created_ = 0;
    std::size_t mutations_ = 0;
};

class Journal {
public:
    void record(const std::string& action, Snapshot snapshot);
    std::size_t count() const;
    Status undo(i64 steps, Snapshot& result);
    std::vector<std::string> labels() const;

private:
    struct Entry {
        std::string action;
        Snapshot state;
    };

    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);

    std::string found(const Args& args);
    std::string develop(const Args& args);
    std::string recruit(const Args& args);
    std::string march(const Args& args);

private:
    Registry& registry_;
    Journal& journal_;
};

enum class SortOrder { Score, Troops, Id };

std::optional<SortOrder> parse_sort(const std::string& value);
std::vector<Kingdom> active_kingdoms(const Registry& registry);
std::vector<Kingdom> sort_kingdoms(std::vector<Kingdom> rows, SortOrder order);
std::pair<std::size_t, std::vector<Kingdom>> leaderboard(const Registry& registry,
                                                        SortOrder order, i64 limit);

i64 floor_div(i64 numerator, i64 denominator);
i64 mean_score(const std::vector<Kingdom>& rows);
std::string format_status(const Kingdom& kingdom);
std::vector<std::string> format_report(const Registry& registry, SortOrder order,
                                       i64 limit);

}  // namespace engine

#endif
