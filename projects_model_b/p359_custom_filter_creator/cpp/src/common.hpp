#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 kScoreBase = 5000;
constexpr i64 kScoreMin = 0;
constexpr i64 kScoreMax = 10000;
constexpr i64 kChannelMin = 0;
constexpr i64 kChannelMax = 255;
constexpr i64 kParamMin = -100;
constexpr i64 kParamMax = 100;
constexpr i64 kJournalLimit = 200;
constexpr i64 kMaxTokens = 8;

struct Preset {
    std::string id;
    std::string name;
    std::string effect;
    i64 brightness = 0;
    i64 contrast = 0;
    i64 saturation = 0;
    i64 applies = 0;
    i64 seq = 0;
};

struct Outcome {
    std::vector<std::string> lines;
    std::string err;
    bool stop = false;
};

struct Registry {
    std::map<std::string, Preset> items;
    std::map<std::string, i64> effect_counts;
    i64 seq = 0;

    Registry();
    Status add(const Preset &preset);
    const Preset *get(const std::string &id) const;
    Preset *find_mutable(const std::string &id);
    bool has(const std::string &id) const;
    Status remove(const std::string &id);
    void retag(const Preset &preset, const std::string &old_effect);
    i64 count() const;
    bool empty() const;
    std::vector<Preset> sorted_presets() const;
    std::vector<Preset> snapshot() const;
    void restore(const std::vector<Preset> &frozen);
};

struct Journal {
    std::deque<std::vector<Preset>> entries;
    i64 total_captures = 0;

    void capture(const Registry &registry);
    i64 depth() const;
    i64 rollback(i64 steps, Registry &registry);
    void clear();
    std::string describe() const;
};

i64 idiv(i64 value, i64 divisor);
i64 clamp64(i64 value, i64 low, i64 high);
i64 score_of(const Preset &preset);
Preset build_preset(const std::string &id, const std::string &name);
i64 transform_pixel(const Preset &preset, i64 px);
bool valid_param(const std::string &key);
bool valid_effect(const std::string &effect);
bool valid_id(const std::string &token);

std::vector<std::string> tokenize(const std::string &line);
std::string split_pairs(const std::vector<std::string> &tokens, Fields &fields);
bool decode_int(const std::string &raw, i64 &out);
std::string decode_bounded(const std::string &raw, i64 low, i64 high, i64 &out);
std::string decode_word(const std::string &raw, const std::vector<std::string> &allowed, std::string &out);

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Outcome create(const Fields &fields);
    Outcome set_param(const Fields &fields);
    Outcome apply_pixel(const Fields &fields);
    Outcome remove(const Fields &fields);
    Outcome inspect(const Fields &fields);
    Outcome rollback(const Fields &fields);
    i64 applied_total() const;

private:
    Registry &registry_;
    Journal &journal_;
    i64 applied_total_ = 0;
};

Outcome select(Registry &registry, const Fields &fields);
Outcome rank_top(Registry &registry, const Fields &fields);
Outcome summarise(Registry &registry);
i64 median_of(const std::vector<i64> &values);
i64 percentile_nearest(const std::vector<i64> &ordered, i64 percent);
std::string format_match(const Preset &preset);
std::string format_error(const std::string &code);

Outcome route(const std::string &name, const std::vector<std::string> &rest, OperationEngine &engine, Registry &registry);
void run_stream(std::istream &in, std::ostream &out);

}  // namespace engine

#endif
