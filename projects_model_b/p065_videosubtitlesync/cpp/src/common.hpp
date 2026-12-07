#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <deque>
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

struct Pair {
    std::string key;
    std::string value;
};

struct ParseResult {
    bool ok = true;
    bool blank = false;
    std::string command;
    std::vector<Pair> pairs;
    std::string error;
};

struct IntResult {
    bool ok = false;
    i64 value = 0;
    std::string error;
};

struct TextResult {
    bool ok = false;
    std::string value;
    std::string error;
};

struct Track {
    std::string id;
    std::string lang;
    i64 cues = 0;
    i64 offset = 0;
    i64 confidence = 0;
};

struct CommandResult {
    bool ok = false;
    std::string error;
    std::vector<std::string> lines;
};

struct Snapshot {
    std::map<std::string, Track> tracks;
    i64 created = 0;
    i64 removed = 0;
};

ParseResult tokenize_line(const std::string &line);
IntResult decode_int(const std::string &text, i64 low, i64 high);
TextResult decode_id(const std::string &text);
TextResult decode_lang(const std::string &text);

i64 compute_score(const Track &track);
std::string classify_status(const Track &track);
Track clone_track(const Track &track);
bool track_invariant(const Track &track);

CommandResult make_ok(std::vector<std::string> lines);
CommandResult make_error(const std::string &code);

class Registry {
public:
    void add(const Track &track);
    void put(const Track &track);
    bool exists(const std::string &id) const;
    Track *get(const std::string &id);
    bool remove(const std::string &id);
    i64 count() const;
    std::vector<Track> tracks_sorted() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &saved);
    i64 created_count() const;
    i64 removed_count() const;

private:
    std::map<std::string, Track> items_;
    i64 created_ = 0;
    i64 removed_ = 0;
};

class JournalLog {
public:
    i64 depth() const;
    void record(const Registry &registry);
    bool can_rollback(i64 steps) const;
    i64 rollback(Registry &registry, i64 steps);
    Snapshot latest() const;

private:
    std::deque<Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    CommandResult execute(const std::string &command, const std::vector<Pair> &pairs);

private:
    CommandResult register_track(const std::vector<Pair> &pairs);
    CommandResult update_track(const std::vector<Pair> &pairs);
    CommandResult remove_track(const std::vector<Pair> &pairs);
    CommandResult rollback(const std::vector<Pair> &pairs);
    std::string apply_field(Track &track, const std::string &key, const std::string &raw);
    Registry &registry_;
    JournalLog &journal_;
};

CommandResult filter_tracks(const Registry &registry, const std::vector<Pair> &pairs);
CommandResult leaderboard(const Registry &registry, const std::vector<Pair> &pairs);

std::vector<i64> all_scores(const Registry &registry);
i64 percentile90(const std::vector<i64> &scores);
std::string format_track(const Track &track);
std::string format_report(const Registry &registry, const JournalLog &journal);
std::vector<std::string> report_lines(const Registry &registry, const JournalLog &journal);
} // namespace engine
