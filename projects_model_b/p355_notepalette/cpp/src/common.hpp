#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Options = std::map<std::string, std::string>;
using Lines = std::vector<std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

class LexError : public std::runtime_error {
public:
    explicit LexError(const std::string& text) : std::runtime_error(text) {}
};

struct Color {
    std::string hex;
    std::string role;
    std::string note;
    i64 hue = 0;
    i64 sat = 0;
    i64 val = 0;
    i64 lum = 0;
};

struct Palette {
    std::string pid;
    std::string name;
    std::string category;
    std::string layout;
    std::vector<Color> colors;
};

struct Result {
    bool ok = false;
    std::string text;
};

struct Stats {
    i64 count = 0;
    i64 mean_sat = 0;
    i64 mean_val = 0;
    i64 contrast = 0;
    i64 balance = 0;
};

struct FilterRow {
    const Palette* palette = nullptr;
    Stats stats;
};

struct RankRow {
    const Palette* palette = nullptr;
    i64 value = 0;
};

bool tokenize_line(const std::string& line, std::string& verb, Options& opts);
i64 parse_uint(const std::string& text, i64 low = 0, i64 high = 1000000000);
std::string parse_hex(const std::string& text);
std::string parse_enum(const std::string& text, const std::vector<std::string>& allowed);
void check_keys(const Options& opts, const std::vector<std::string>& required,
                const std::vector<std::string>& optional = {});
std::string parse_word(const std::string& text, std::size_t maximum);

const std::vector<std::string>& categories();
const std::vector<std::string>& layouts();
const std::vector<std::string>& roles();
Color make_color(const std::string& token, const std::string& role, const std::string& note);
Palette make_palette(const std::string& pid, const std::string& name,
                     const std::string& category, const std::string& layout);
std::vector<Color> copy_colors(const std::vector<Color>& colors);

class Registry {
public:
    void add(const Palette& palette);
    Palette* get(const std::string& pid);
    const Palette* get(const std::string& pid) const;
    bool has(const std::string& pid) const;
    void remove(const std::string& pid);
    std::vector<Palette*> values();
    std::vector<const Palette*> values() const;
    std::vector<std::string> ids() const;
    std::size_t size() const;
    i64 total_colors() const;
private:
    std::unordered_map<std::string, Palette> palettes_;
};

class JournalLog {
public:
    void attach(const std::string& pid);
    void record(const std::string& pid, const std::vector<Color>& colors);
    i64 depth(const std::string& pid) const;
    bool rollback(const std::string& pid, i64 steps, std::vector<Color>& state);
    i64 snapshot_count(const std::string& pid) const;
    void discard(const std::string& pid);
private:
    std::unordered_map<std::string, std::deque<std::vector<Color>>> chains_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Result create(const Options& opts);
    Result add(const Options& opts);
    Result update(const Options& opts);
    Result remove(const Options& opts);
    Result reorder(const Options& opts);
    Result rollback(const Options& opts);
private:
    Registry& registry_;
    JournalLog& journal_;
};

Stats palette_stats(const Palette& palette);
Lines render_detail(const Palette& palette, const Stats& stats, const std::vector<Color>& colors);
Lines render_filter(const std::string& category, const std::string& sort_key,
                    i64 matched, const std::vector<FilterRow>& rows);
Lines render_rank(const std::string& metric, i64 total, const std::vector<RankRow>& rows);

std::vector<Color> sort_colors(const std::vector<Color>& colors);
i64 stat_value(const Palette& palette, const std::string& sort_key);
std::pair<i64, std::vector<FilterRow>> filter_palettes(
    Registry& registry, const std::string& category,
    const std::string& sort_key, i64 limit);
std::pair<i64, std::vector<RankRow>> rank_palettes(
    Registry& registry, const std::string& metric, i64 limit);
}
