#ifndef FORMATTER_COMMON_HPP
#define FORMATTER_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Params = std::unordered_map<std::string, std::string>;
constexpr i64 INT_LIMIT = 1000000000LL;
constexpr std::size_t MAX_SNAPSHOTS = 128;
constexpr std::size_t MAX_COLUMNS = 8;

struct ProtocolError {
    std::string code;
    explicit ProtocolError(std::string value) : code(std::move(value)) {}
};
[[noreturn]] inline void fail(const std::string &code) { throw ProtocolError(code); }

struct Snapshot {
    std::vector<std::vector<i64>> rows;
    i64 version = 1;
    std::string operation;
};

struct Dataset {
    std::string id;
    std::string name;
    std::vector<std::string> columns;
    std::vector<std::vector<i64>> rows;
    i64 version = 1;
    std::deque<Snapshot> history;
};

struct ParsedLine {
    std::string command;
    Params params;
};

ParsedLine tokenize(const std::string &line);
void requireKeys(const Params &params, std::initializer_list<const char *> required,
                 std::initializer_list<const char *> optional = {});
i64 decodeInt(const std::string &text);
std::vector<std::string> decodeList(const std::string &text, std::size_t limit = 8);
std::vector<i64> decodeRow(const std::string &text, std::size_t width);
bool validIdentity(const std::string &text);
bool validColumn(const std::string &text);

Dataset buildDataset(const std::string &id, const std::string &name,
                     const std::vector<std::string> &columns);
void addRow(Dataset &dataset, const std::vector<i64> &values);
void replaceRows(Dataset &dataset, const std::vector<std::vector<i64>> &rows);
std::vector<std::vector<i64>> copyRows(const std::vector<std::vector<i64>> &rows);

class Registry {
public:
    Dataset &add(Dataset dataset);
    Dataset &get(const std::string &id);
    std::vector<Dataset *> values();
    std::size_t size() const;
private:
    std::unordered_map<std::string, Dataset> items_;
    std::vector<std::string> order_;
};

void journalRecord(Dataset &dataset, const std::string &operation);
i64 journalRollback(Dataset &dataset, i64 steps);

std::vector<std::vector<i64>> filterRows(const std::vector<std::vector<i64>> &rows,
                                         std::size_t column, i64 low, i64 high);
std::vector<std::vector<i64>> dedupeRows(const std::vector<std::vector<i64>> &rows);
std::vector<std::vector<i64>> sortRows(const std::vector<std::vector<i64>> &rows,
                                       std::size_t column);
std::vector<std::vector<i64>> reverseRows(const std::vector<std::vector<i64>> &rows);
std::size_t uniqueCount(const std::vector<std::vector<i64>> &rows);
i64 tableValue(const Dataset &dataset, const std::string &metric);
struct Ranked { std::string id; i64 value; };
std::vector<Ranked> rankTables(const std::vector<Dataset *> &datasets,
                               const std::string &metric, i64 top);

i64 floorDiv(i64 numerator, i64 denominator);
i64 medianOf(std::vector<i64> values);
struct ColumnStats { i64 total; i64 low; i64 high; i64 middle; };
ColumnStats calculateColumn(const std::vector<i64> &values);
std::vector<std::string> renderReport(const Dataset &dataset);

class OperationEngine {
public:
    std::vector<std::string> define(const Params &params);
    std::vector<std::string> append(const Params &params);
    std::vector<std::string> filter(const Params &params);
    std::vector<std::string> format(const Params &params);
    std::vector<std::string> rollback(const Params &params);
    std::vector<std::string> report(const Params &params);
    std::vector<std::string> leaderboard(const Params &params);
private:
    std::size_t columnIndex(const Dataset &dataset, const std::string &text);
    Registry registry_;
};
} // namespace engine
#endif
