#ifndef SQUADRON_COMMON_HPP
#define SQUADRON_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, Syntax, BadArg, NotFound, Duplicate, Fuel, Ammo, Down, Rollback, Unknown };

struct Unit {
    std::string ident;
    std::string role;
    std::string status;
    i64 hp = 0;
    i64 fuel = 0;
    i64 ammo = 0;
    i64 score = 0;
    i64 sorties = 0;
};

struct Snapshot {
    std::unordered_map<std::string, Unit> units;
    i64 operations = 0;
    i64 sorties = 0;
    i64 rollbacks = 0;
};

struct Filter {
    std::optional<std::string> role;
    std::optional<std::string> status;
    std::optional<i64> min_score;
};

class Repository {
public:
    std::unordered_map<std::string, Unit> units;
    i64 operations = 0;
    i64 sorties = 0;
    i64 rollbacks = 0;
    bool add(const Unit& unit);
    Unit *find(const std::string& ident);
    std::vector<const Unit *> ordered() const;
    std::map<std::string, i64> counts() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& state);
};

class Journal {
public:
    explicit Journal(std::size_t limit = 32);
    void record(const Repository& repo, const std::string& label);
    bool rollback(Repository& repo, i64 steps);
    std::size_t depth() const;
private:
    std::size_t limit_;
    std::vector<Snapshot> snapshots_;
    std::vector<std::string> history_;
};

struct FilterParse {
    Filter filter;
    std::vector<std::string> tokens;
};

std::vector<std::string> splitLine(const std::string& line);
bool parseInteger(const std::string& token, i64 low, i64 high, i64& out);
bool parseIdent(const std::string& token, std::string& out);
bool parseRole(const std::string& token, std::string& out);
bool parseStatus(const std::string& token, std::string& out);
bool parseFilter(const std::vector<std::string>& tokens, Filter& out);

bool buildUnit(const std::string& ident, const std::string& role, i64 hp, i64 fuel, i64 ammo, Unit& out);
void refreshStatus(Unit& unit);
i64 engageEffect(Unit& unit, i64 threat);
void supplyEffect(Unit& unit, i64 fuel, i64 ammo);

class OperationEngine {
public:
    OperationEngine(Repository& repo, Journal& journal);
    Status deploy(const std::vector<std::string>& args, std::vector<std::string>& lines);
    Status engage(const std::vector<std::string>& args, std::vector<std::string>& lines);
    Status supply(const std::vector<std::string>& args, std::vector<std::string>& lines);
private:
    Repository& repo_;
    Journal& journal_;
};

std::vector<std::string> filterLines(const std::vector<const Unit *>& units, const Filter& filter);
std::vector<std::string> leaderboardLines(const std::vector<const Unit *>& units, i64 limit);
std::string renderUnit(const Unit& unit);

struct Summary {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
};

Summary summarize(const std::vector<i64>& values);
std::vector<std::string> reportLines(const Repository& repo);
}
#endif
