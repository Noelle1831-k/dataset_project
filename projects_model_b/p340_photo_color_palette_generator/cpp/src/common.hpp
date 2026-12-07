#ifndef PALETTE_COMMON_HPP
#define PALETTE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty, Limit, Syntax };

struct EngineError {
    Status status;
};

[[noreturn]] void fail(Status status);
std::string status_code(Status status);

struct Command {
    std::string verb;
    std::unordered_map<std::string, std::string> args;
    bool has(const std::string &key) const;
};

struct Rgb {
    int r;
    int g;
    int b;
};

Command parse_line(const std::string &line);
i64 parse_int(const std::string &raw, i64 low, i64 high);
i64 arg_int(const Command &cmd, const std::string &key, i64 low, i64 high,
            std::optional<i64> fallback = std::nullopt);
std::string arg_text(const Command &cmd, const std::string &key);
std::string parse_hex(const std::string &raw);
bool valid_id(const std::string &value);
bool valid_name(const std::string &value);
Rgb hex_rgb(const std::string &code);

constexpr int MAX_COLORS = 128;
constexpr int MAX_PHOTOS = 128;
constexpr i64 MAX_TOTAL = 1000000000;

struct Photo {
    std::string id;
    std::string name;
    std::map<std::string, i64> colors;
    i64 total = 0;
    Photo clone() const;
    void add_samples(const std::string &code, i64 amount);
};

i64 luminance(const std::string &code);
int hue(const std::string &code);
std::string complement(const std::string &code);
bool valid_mode(const std::string &mode);

class Registry {
    std::map<std::string, Photo> photos_;
public:
    bool has(const std::string &id) const;
    Photo *get(const std::string &id);
    const Photo *get(const std::string &id) const;
    Photo &require(const std::string &id);
    void put(const Photo &photo);
    void remove(const std::string &id);
    std::vector<const Photo *> active() const;
    std::size_t size() const;
};

struct JournalEntry {
    std::string id;
    std::optional<Photo> snapshot;
};

class Journal {
    std::vector<JournalEntry> entries_;
public:
    void record(const std::string &id, const std::optional<Photo> &snapshot);
    std::size_t pending(const std::string &id) const;
    std::pair<std::size_t, std::size_t> rollback(const std::string &id,
                                                 std::size_t steps, Registry &registry);
    std::size_t depth() const;
};

struct ColorRow {
    std::string hex;
    i64 count;
    int lum;
    int hue;
};

struct FilterResult {
    std::size_t matched;
    std::vector<ColorRow> rows;
};

struct RankRow {
    std::string id;
    std::string name;
    i64 unique;
    i64 total;
    i64 score;
};

std::vector<ColorRow> top_colors(const Photo &photo, std::size_t limit);
FilterResult filter_colors(const Photo &photo, int low, int high,
                           const std::string &order, std::size_t limit);
std::vector<RankRow> leaderboard(const Registry &registry, std::size_t limit);

struct Stats {
    i64 unique;
    i64 total;
    i64 mean;
    i64 median;
    i64 low;
    i64 high;
    std::string dominant;
};

Stats photo_stats(const Photo &photo);
std::vector<std::string> render_palette(const Photo &photo,
                                        const std::vector<ColorRow> &rows,
                                        const std::string &mode);
std::vector<std::string> render_filter(const Photo &photo, std::size_t matched,
                                       const std::vector<ColorRow> &rows,
                                       const std::string &order);
std::vector<std::string> render_inspect(const Photo &photo);
std::vector<std::string> render_leaderboard(const std::vector<RankRow> &rows);

class OperationEngine {
    Registry registry_;
    Journal journal_;
public:
    std::vector<std::string> load(const Command &cmd);
    std::vector<std::string> pixel(const Command &cmd);
    std::vector<std::string> generate(const Command &cmd);
    std::vector<std::string> filter(const Command &cmd);
    std::vector<std::string> inspect(const Command &cmd);
    std::vector<std::string> rollback(const Command &cmd);
    std::vector<std::string> rank(const Command &cmd);
    std::vector<std::string> dispatch(const Command &cmd);
};

} // namespace engine

#endif
