#ifndef TREND_COMMON_HPP
#define TREND_COMMON_HPP

#include <algorithm>
#include <cstdint>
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
using Args = std::map<std::string, std::string>;

constexpr int MAX_SERIES = 64;
constexpr int MAX_POINTS = 48;
constexpr int MAX_ID = 12;
constexpr int MAX_LABEL = 16;
constexpr i64 VALUE_MIN = -1000000;
constexpr i64 VALUE_MAX = 1000000;
constexpr int HORIZON_MAX = 12;
constexpr int TOP_MAX = 64;

enum class Status { Ok = 0, BadArg, NotFound, Empty, Range, Limit, Dup, BadId, Syntax };
const char *status_code(Status status);

struct Series {
    std::string id;
    std::string label;
    std::vector<i64> values;
};

struct ParsedLine {
    std::string command;
    Args args;
};

struct ParseResult {
    Status status = Status::Ok;
    ParsedLine line;
};

struct CommandResult {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

struct Registry {
    std::unordered_map<std::string, Series> items;
    const Series *find(const std::string &id) const;
    Series *find_mutable(const std::string &id);
    Status add(const Series &series);
    bool remove(const std::string &id);
    std::vector<const Series *> ordered() const;
    std::size_t size() const;
    i64 total_points() const;
};

enum class JournalKind { Register, Ingest, Revise };

struct JournalEntry {
    JournalKind kind;
    std::string id;
    int point;
    i64 old_value;
};

class Journal {
  public:
    void record_register(const std::string &id);
    void record_ingest(const std::string &id);
    void record_revise(const std::string &id, int point, i64 old_value);
    std::size_t size() const;
    std::size_t undo(Registry &registry, std::size_t steps);

  private:
    std::vector<JournalEntry> entries_;
};

ParseResult parse_line(const std::string &raw);
Status require_args(const Args &args,
                    std::initializer_list<const char *> allowed,
                    std::initializer_list<const char *> required);
Status parse_integer(const std::string &text, i64 low, i64 high, i64 &value);
Status parse_value(const std::string &text, i64 &value);
Status parse_horizon(const std::string &text, int &value);
Status parse_top(const std::string &text, int &value);
Status parse_steps(const std::string &text, int &value);

bool valid_token(const std::string &text, std::size_t maximum);
bool valid_id(const std::string &text);
bool make_series(const std::string &id, const std::string &label, Series &out);
bool append_value(Series &series, i64 value);

i64 trunc_div(i64 total, i64 count);
i64 series_mean(const Series &series);
i64 series_median(const Series &series);
i64 series_latest(const Series &series);
i64 series_trend(const Series &series);
std::string format_row(const Series &series);
CommandResult forecast_lines(const Registry &registry, const Args &args);
CommandResult filter_series(const Registry &registry, const Args &args);

class OperationEngine {
  public:
    OperationEngine(Registry &registry, Journal &journal);
    CommandResult register_series(const Args &args);
    CommandResult ingest(const Args &args);
    CommandResult revise(const Args &args);
    CommandResult rollback(const Args &args);

  private:
    Registry &registry_;
    Journal &journal_;
};

}  // namespace engine

#endif
