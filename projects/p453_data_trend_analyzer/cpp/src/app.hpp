#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace app {

const int MAX_SERIES = 512;
const int MAX_POINTS = 4096;
const int MAX_VALUES = 512;
const int MAX_HISTORY = 10000;

enum Direction { DIR_UP = 0, DIR_DOWN = 1, DIR_FLAT = 2, DIR_ALL = 3 };

struct Series {
    int id = 0;
    std::string name;
    std::vector<int> values;
    std::size_t length() const;
    int latest() const;
};

struct Store {
    std::map<int, Series> items;
    const Series *find(int ident) const;
    Series *find(int ident);
    bool create(int ident, const std::string &name, const std::vector<int> &values);
    bool erase(int ident);
    bool take(int ident, Series &out);
    bool restore(const Series &series);
    std::size_t total_points() const;
    std::vector<const Series *> ordered() const;
};

struct SetInfo {
    int pos = 0;
    int old_value = 0;
    int old_len = 0;
};

struct Trend {
    std::size_t window = 0;
    int first = 0;
    int last = 0;
    int delta = 0;
    long long gross = 0;
    long long score = 0;
    long long vol = 0;
    Direction dir = DIR_FLAT;
};

struct Stats {
    int series = 0;
    long long points = 0;
    long long mean_len = 0;
    int median = 0;
    int up = 0;
    int down = 0;
    int flat = 0;
    int best = 0;
    long long best_score = 0;
};

struct HistoryRecord {
    std::string kind;
    int id = 0;
    int pos = 0;
    int old_value = 0;
    int old_len = 0;
    Series deleted;
};

class ParseError {
public:
    explicit ParseError(const std::string &code);
    const std::string &code() const;

private:
    std::string code_;
};

std::vector<std::string> tokenize(const std::string &line);
int parse_int(const std::string &text, int low, int high);
std::string parse_name(const std::string &text);
std::vector<int> parse_values(const std::string &csv);

std::string create_series(Store &store, int ident, const std::string &name,
                          const std::vector<int> &values);
bool set_value(Store &store, int ident, int pos, int value, SetInfo &info,
               std::string &error);
bool delete_series(Store &store, int ident, Series &removed, std::string &error);

class History {
public:
    void push_create(int ident);
    void push_set(int ident, const SetInfo &info);
    void push_delete(const Series &series);
    bool undo(Store &store, std::string &error, int &count);

private:
    std::vector<HistoryRecord> records_;
};

Direction classify_score(long long score);
int direction_from_text(const std::string &text);
bool query_accepts(long long score, Direction direction);

Trend trend_metrics(const Series &series, std::size_t window);
Stats statistics(const Store &store);

struct RankEntry {
    const Series *series = nullptr;
    Trend trend;
};

std::vector<RankEntry> rank_entries(const Store &store, Direction direction,
                                   std::size_t limit);
std::string format_row(std::size_t index, const RankEntry &entry);

}  // namespace app

#endif
