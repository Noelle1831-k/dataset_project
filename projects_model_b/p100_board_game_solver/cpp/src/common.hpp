#ifndef BOARD_SOLVER_COMMON_HPP
#define BOARD_SOLVER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Range };

struct World {
    i64 rows = 5;
    i64 cols = 5;
    i64 budget = 100;
    i64 limit = 10;
    i64 goal_r = 0;
    i64 goal_c = 0;
    i64 energy = 100;
    i64 tick = 0;
    std::string claimed_by;
    std::string claimed_team;
    bool ready = false;
};

struct Unit {
    std::string uid;
    std::string team;
    i64 r = 0;
    i64 c = 0;
    i64 power = 0;
    i64 cost = 0;
    i64 moves = 0;
    i64 claimed = 0;
};

struct Snapshot {
    World world;
    std::vector<Unit> units;
};

struct Result {
    std::string err;
    std::vector<std::string> lines;
};

struct ParsedLine {
    bool blank = false;
    std::string command;
    std::map<std::string, std::string> args;
    std::string error;
};

ParsedLine lex_parse_line(const std::string& line);
i64 lex_parse_int(const std::string& text, i64 low, i64 high, bool& ok);
bool lex_parse_word(const std::string& text, std::string& out, std::size_t max_len = 8);
bool lex_parse_team(const std::string& text, std::string& out);
bool lex_has(const std::map<std::string, std::string>& args, const std::string& key);
std::string lex_value(const std::map<std::string, std::string>& args,
                      const std::string& key, const std::string& fallback);
std::string lex_require(const std::map<std::string, std::string>& args,
                        const std::vector<std::string>& required);
std::string lex_reject(const std::map<std::string, std::string>& args,
                       const std::vector<std::string>& allowed);
std::string lex_upper(std::string text);

World make_world();
bool in_bounds(const World& world, i64 r, i64 c);
i64 unit_score(const Unit& unit, const World& world);
Status dom_validate_unit(const Unit& unit);

class Registry {
public:
    void clear();
    bool add(const Unit& unit);
    Unit* get(const std::string& uid);
    const Unit* get(const std::string& uid) const;
    std::vector<Unit> ordered() const;
    bool occupied(i64 r, i64 c, const std::string& ignore = "") const;
    std::vector<Unit> snapshot() const;
    void restore(const std::vector<Unit>& rows);
    std::size_t size() const;
    std::size_t team_count(const std::string& team) const;

private:
    std::unordered_map<std::string, Unit> units_;
};

class Journal {
public:
    void reset(const Snapshot& snapshot);
    void record(const Snapshot& snapshot);
    std::size_t available() const;
    std::string undo(std::size_t steps, Snapshot& out);

private:
    std::vector<Snapshot> snapshots_;
    std::size_t cursor_ = 0;
};

class OperationEngine {
public:
    OperationEngine();
    const World& world() const;
    World& world();
    const Registry& registry() const;
    Registry& registry();
    Snapshot snapshot() const;
    void restore(const Snapshot& snap);
    Result initialize(const std::map<std::string, std::string>& args);
    Result add_unit(const std::map<std::string, std::string>& args);
    Result move_unit(const std::map<std::string, std::string>& args);
    Result undo(const std::map<std::string, std::string>& args);
    i64 score_of(const Unit& unit) const;

private:
    World world_;
    Registry registry_;
    Journal journal_;
};

Result search_filter(OperationEngine& engine, const std::map<std::string, std::string>& args);
Result search_rank(OperationEngine& engine, const std::map<std::string, std::string>& args);
i64 metrics_median(std::vector<i64> values);
Result metrics_report(OperationEngine& engine, const std::map<std::string, std::string>& args);
Result metrics_unit_report(OperationEngine& engine, const std::map<std::string, std::string>& args);

}  // namespace engine

#endif
