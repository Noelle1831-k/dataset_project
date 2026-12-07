#ifndef ANIMATION_COMMON_HPP
#define ANIMATION_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr int MAX_TRACKS = 32;
constexpr int MAX_KEYS = 256;
constexpr i64 MAX_DURATION = 10000;
constexpr i64 MAX_VALUE = 10000;
constexpr std::size_t JOURNAL_CAPACITY = 128;

struct LexError {
    std::string code;
    explicit LexError(const std::string &value) : code(value) {}
};

struct Keyframe {
    i64 frame;
    i64 value;
    std::string easing;
};

struct Track {
    std::string name;
    i64 fps = 0;
    i64 duration = 0;
    std::vector<Keyframe> keys;

    const Keyframe *find(i64 frame) const;
    void sort_keys();
};

struct Registry {
    std::vector<Track> tracks;

    std::size_t count() const;
    Track *find(const std::string &name);
    const Track *find(const std::string &name) const;
    bool add(const Track &track);
    bool add_key(Track *track, const Keyframe &key);
    bool remove_key(Track *track, i64 frame);
};

struct Journal {
    std::deque<Registry> snapshots;

    std::size_t capacity() const;
    std::size_t size() const;
    void record(const Registry &registry);
    bool rollback(std::size_t steps, Registry &registry);
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> execute(const std::string &command, const Args &args);

private:
    Registry &registry_;
    Journal &journal_;
    std::vector<std::string> register_track(const Args &args);
    std::vector<std::string> add_keyframe(const Args &args);
    std::vector<std::string> remove_keyframe(const Args &args);
    std::vector<std::string> undo(const Args &args);
};

std::vector<std::string> tokenize(const std::string &line);
Args decode_args(const std::vector<std::string> &tokens);
void require_keys(const Args &args, const std::set<std::string> &allowed,
                  const std::vector<std::string> &required);
i64 decode_int(const std::string &text, i64 low, i64 high);
std::string decode_name(const std::string &text);
std::string decode_enum(const std::string &text, const std::vector<std::string> &choices);
std::string to_upper(std::string text);

Track build_track(const Args &args);
Keyframe build_keyframe(const Args &args, const Track &track);

std::vector<std::string> filter_lines(const Registry &registry, const Args &args);

struct Stats {
    i64 count = 0;
    i64 min = 0;
    i64 max = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 span = 0;
    i64 score = 0;
};

bool evaluate_metrics(const Track &track, Stats &stats);
std::vector<std::string> report_lines(const Registry &registry, const Args &args);
std::vector<std::string> leaderboard_lines(const Registry &registry, const Args &args);

}  // namespace engine

#endif
