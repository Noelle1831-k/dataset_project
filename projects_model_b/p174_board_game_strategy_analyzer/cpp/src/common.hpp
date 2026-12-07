#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
namespace engine {
using i64 = long long;
struct EngineError {
    std::string code;
    explicit EngineError(std::string value) : code(std::move(value)) {}
};
using Fields = std::unordered_map<std::string, std::string>;
i64 asInt(const std::string& text);
Fields parseFields(const std::vector<std::string>& tokens);
Fields parseLine(const std::string& line, std::string& verb);
void requireFields(const Fields& fields, const std::vector<std::string>& names);
struct Strategy {
    std::string id;
    std::string name;
    std::string archetype;
    i64 games = 0;
    i64 wins = 0;
    i64 rate = 0;
};
const std::vector<std::string>& knownArchetypes();
bool isArchetype(const std::string& text);
std::string normalizeArchetype(const std::string& text);
i64 rateBps(i64 games, i64 wins);
Strategy makeStrategy(const std::string& sid, const std::string& name,
                      const std::string& archetype, i64 games, i64 wins);
std::pair<i64, i64> applyDelta(i64 games, i64 wins, i64 dg, i64 dw);
std::string publicRow(const Strategy& item);
class Registry {
public:
    const Strategy* get(const std::string& sid) const;
    void put(const Strategy& item);
    void remove(const std::string& sid);
    std::vector<Strategy> all() const;
    std::size_t count() const;
    std::vector<Strategy> snapshot() const;
    void restore(const std::vector<Strategy>& rows);
    std::pair<i64, i64> totals() const;
private:
    std::unordered_map<std::string, Strategy> items_;
};
class JournalLog {
public:
    void record(const Registry& registry);
    std::size_t depth() const;
    bool empty() const;
    i64 rollback(Registry& registry, i64 steps);
    void clear();
private:
    std::vector<std::vector<Strategy>> frames_;
};
class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::vector<std::string> add(const Fields& fields);
    std::vector<std::string> update(const Fields& fields);
    std::vector<std::string> remove(const Fields& fields);
    std::vector<std::string> rollback(const Fields& fields);
    std::vector<std::string> detail(const Fields& fields);
private:
    Registry& registry_;
    JournalLog& journal_;
};
std::vector<Strategy> ranked(const std::vector<Strategy>& items);
std::vector<Strategy> filterItems(const std::vector<Strategy>& items, const std::string& archetype);
std::size_t countItems(const std::vector<Strategy>& items);
std::vector<Strategy> topK(const std::vector<Strategy>& items, i64 k);
std::string rowText(const Strategy& item);
struct Summary {
    i64 count = 0;
    i64 games = 0;
    i64 wins = 0;
    i64 avg = 0;
    i64 median = 0;
    i64 best = 0;
    i64 worst = 0;
};
Summary evaluateMetrics(const std::vector<Strategy>& items);
i64 percentile(const std::vector<Strategy>& items, i64 numerator, i64 denominator);
std::string reportLine(const std::vector<Strategy>& items);
}
