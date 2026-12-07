#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MIN_DIM = 1;
constexpr i64 MAX_DIM = 4096;
constexpr i64 MAX_BASE = 1000;
constexpr i64 MAX_SAMPLE = 1000;
constexpr i64 MAX_SAMPLES = 64;
constexpr i64 MAX_STRENGTH = 100;
constexpr i64 DEFAULT_STRENGTH = 60;
constexpr i64 JOURNAL_LIMIT = 16;
constexpr i64 SHARP_AT = 700;
constexpr i64 CLEAR_AT = 400;
constexpr i64 SOFT_AT = 200;
constexpr i64 MAX_FILTER_BOUND = 2000;
constexpr i64 MAX_LIMIT = 1000;

struct Decoded {
    std::string command;
    std::map<std::string, std::string> args;
    std::string error;
};

struct Asset {
    std::string ident;
    i64 width = 0;
    i64 height = 0;
    i64 base = 0;
    i64 intensity = DEFAULT_STRENGTH;
    std::vector<i64> samples;
};

struct Stats {
    i64 n = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 contrast = 0;
    i64 score = 0;
    std::string verdict;
};

struct Row {
    i64 value = 0;
    std::string ident;
    Stats stats;
};

struct Reply {
    bool ok = true;
    std::vector<std::string> lines;
    bool stop = false;
};

std::vector<std::string> split_words(const std::string &line);
bool parse_integer(const std::string &text, i64 &out);
bool decode_id(const std::string &text, std::string &out);
Decoded decode_line(const std::string &line);

i64 clamp_value(i64 value, i64 low, i64 high);
i64 div_trunc(i64 numerator, i64 denominator);
std::string verdict_of(i64 score);

class Registry {
public:
    Asset *create(const std::string &ident, i64 width, i64 height,
                  i64 base, i64 intensity);
    Asset *find(const std::string &ident);
    std::vector<Asset> items() const;
    std::size_t count() const;
    i64 sample_total() const;

private:
    std::map<std::string, Asset> store_;
    std::vector<std::string> order_;
};

class Journal {
public:
    Journal();
    std::size_t record(const std::string &ident, const std::vector<i64> &samples);
    std::size_t depth(const std::string &ident) const;
    bool undo(const std::string &ident, i64 steps, std::vector<i64> &out);
    bool forget(const std::string &ident);

private:
    std::map<std::string, std::deque<std::vector<i64>>> frames_;
    std::size_t limit_;
};

Stats evaluate(const std::vector<i64> &samples, i64 base, i64 intensity);
std::string render_metrics(const std::string &ident, const Stats &stats);
std::string render_row(const Asset &asset, const Stats &stats);
std::string render_asset(const Asset &asset, i64 score,
                         const std::string &verdict_name, std::size_t history);

std::vector<Row> collect_rows(Registry &registry, const std::string &key,
                              i64 low, i64 high);
void order_rows(std::vector<Row> &rows, const std::string &direction);
std::vector<Row> top_k(const std::vector<Row> &rows, i64 limit);
std::vector<std::string> render_rows(Registry &registry,
                                     const std::vector<Row> &rows);

class Engine {
public:
    Engine(Registry &registry, Journal &journal);
    Reply handle(const std::string &command,
                 const std::map<std::string, std::string> &args);

private:
    Reply fail(const std::string &code) const;
    Reply pass(std::vector<std::string> lines) const;
    bool keys_ok(const std::map<std::string, std::string> &args,
                 std::initializer_list<const char *> allowed) const;
    std::string number_arg(const std::map<std::string, std::string> &args,
                           const std::string &key, bool required,
                           i64 fallback, i64 &out) const;
    Asset *target(const std::map<std::string, std::string> &args,
                  std::string &error);
    std::vector<i64> sharpen(const std::vector<i64> &samples, i64 strength) const;

    Reply handle_register(const std::map<std::string, std::string> &args);
    Reply handle_feed(const std::map<std::string, std::string> &args);
    Reply handle_enhance(const std::map<std::string, std::string> &args);
    Reply handle_metrics(const std::map<std::string, std::string> &args);
    Reply handle_filter(const std::map<std::string, std::string> &args);
    Reply handle_rollback(const std::map<std::string, std::string> &args);
    Reply handle_inspect(const std::map<std::string, std::string> &args);

    Registry &registry_;
    Journal &journal_;
};

}  // namespace engine

#endif
