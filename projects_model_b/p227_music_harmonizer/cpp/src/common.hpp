#ifndef HARMONIZER_COMMON_HPP
#define HARMONIZER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int kMaxNotes = 16;
constexpr int kMaxHarmony = 80;
constexpr i64 kMaxVersion = 100000;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Parsed {
    std::string command;
    std::map<std::string, std::string> args;
    std::string error;
};

struct Track {
    std::string id;
    i64 key = 0;
    std::string style;
    i64 level = 0;
    std::vector<i64> notes;
    std::vector<i64> harmony;
    i64 total_interval = 0;
    i64 span = 0;
    i64 tension = 0;
    i64 score = 0;
};

Parsed parse_line(const std::string &line);
Status parse_uint(const std::string &text, i64 low, i64 high, i64 &out);
Status parse_id(const std::string &text, std::string &out);
Status parse_notes(const std::string &text, std::vector<i64> &out);
std::string check_args(const std::map<std::string, std::string> &args,
                       std::initializer_list<std::string> allowed);

const std::vector<int> *style_pattern(const std::string &style);
std::string normalize_style(const std::string &token);
Track build_track(const std::string &id, i64 key, const std::string &style,
                  i64 level, const std::vector<i64> &notes);
void recompute_harmony(Track &track);
Track clone_track(const Track &track);

using Snapshot = std::map<std::string, Track>;

class Registry {
public:
    struct Aggregate {
        i64 tracks = 0;
        i64 notes = 0;
        i64 harmony = 0;
        i64 tension = 0;
        i64 score = 0;
        i64 total_interval = 0;
        i64 min_note = 127;
        i64 max_note = 0;
    };

    i64 count() const;
    bool exists(const std::string &id) const;
    void add(const Track &track);
    const Track *get(const std::string &id) const;
    bool remove(const std::string &id);
    std::vector<const Track *> all_tracks() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &saved);
    Aggregate aggregate() const;

private:
    std::map<std::string, Track> items_;
};

class Journal {
public:
    explicit Journal(const Registry &registry);
    i64 version() const;
    i64 record(const Registry &registry);
    bool restore(i64 version, Registry &registry);
    const Snapshot &latest() const;

private:
    std::vector<Snapshot> snapshots_;
};

struct Updates {
    std::optional<i64> key;
    std::optional<std::string> style;
    std::optional<i64> level;
    std::optional<std::vector<i64>> notes;
};

struct Outcome {
    bool ok;
    std::vector<std::string> lines;
};

Outcome failure(const std::string &code);

class Engine {
public:
    Engine();
    Outcome load(const std::string &id, i64 key, const std::string &style,
                 i64 level, const std::vector<i64> &notes);
    Outcome harmonize(const std::string &id, const std::optional<i64> &level,
                      const std::optional<std::string> &style);
    Outcome update(const std::string &id, const Updates &edits);
    Outcome remove(const std::string &id);
    Outcome rollback(i64 version);

    Registry registry;
    Journal journal;

private:
    i64 commit();
};

struct FilterOptions {
    std::optional<i64> key;
    std::optional<std::string> style;
    i64 level_min = 0;
    i64 level_max = 100;
    std::string sort_mode = "id";
    std::optional<i64> top;
};

struct FilterResult {
    Status status = Status::Ok;
    std::vector<const Track *> rows;
};

FilterResult filter_tracks(const Registry &registry, const FilterOptions &options);

std::string track_line(const Track &track);
std::string report_track(const Track &track, i64 version);
std::string report_global(const Registry &registry, i64 version);

} // namespace engine

#endif
