#pragma once

#include <algorithm>
#include <cerrno>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using KeyMap = std::map<std::string, std::string>;

inline constexpr int kMaxTracks = 256;
inline constexpr int kMaxCuesPerTrack = 64;
inline constexpr int kMaxTotalCues = 6000;
inline constexpr int kMinSize = 4;
inline constexpr int kMaxSize = 144;
inline constexpr int kMinConf = 0;
inline constexpr int kMaxConf = 10000;
inline constexpr i64 kMaxDurationMs = 100000000;

enum class Status {
    Ok = 0, BadArg, NotFound, Empty, Syntax, Unknown, Duplicate, Limit, Range, State
};

inline const char *status_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOTFOUND";
        case Status::Empty: return "EMPTY";
        case Status::Syntax: return "SYNTAX";
        case Status::Unknown: return "UNKNOWN";
        case Status::Duplicate: return "DUP";
        case Status::Limit: return "LIMIT";
        case Status::Range: return "RANGE";
        case Status::State: return "STATE";
        default: return "STATE";
    }
}

struct AppError {
    Status status;
    explicit AppError(Status value) : status(value) {}
};

struct Cue {
    i64 start_ms = 0;
    i64 end_ms = 0;
    std::string text;
    int size = 0;
    std::string color;
    int confidence = 0;
    i64 duration() const;
};

struct Track {
    std::string track_id;
    std::string lang;
    i64 duration_ms = 0;
    int order = 0;
    std::map<i64, Cue> cues;
    int cue_count() const;
    int average_conf() const;
    i64 total_duration() const;
};

struct ParsedLine {
    std::string name;
    KeyMap pairs;
};

struct JournalEntry {
    enum class Kind { Register, Caption, Update, Remove };
    Kind kind = Kind::Register;
    std::string track_id;
    Cue cue;
    Cue previous;
};

struct FilterSpec {
    std::optional<std::string> track_id;
    std::optional<std::string> lang;
    std::optional<std::string> color;
    int min_conf = kMinConf;
    int max_conf = kMaxConf;
    i64 min_duration = 0;
    std::string sort_key = "conf";
    std::string order = "desc";
    int limit = 1000;
};

struct CueRef {
    const Track *track;
    const Cue *cue;
};

struct Aggregate {
    i64 count = 0;
    i64 total = 0;
    i64 avg = 0;
    i64 median = 0;
    int p95 = 0;
    int outliers = 0;
    int minimum = 0;
    int maximum = 0;
};

class Registry {
public:
    Track &find(const std::string &track_id);
    Track &add_track(const std::string &track_id, const std::string &lang, i64 duration_ms);
    Track &add_cue(const std::string &track_id, const Cue &cue);
    void put_cue(Track &track, const Cue &cue);
    Cue remove_cue(const std::string &track_id, i64 start_ms);
    void restore_cue(const std::string &track_id, const Cue &cue);
    void remove_track(const std::string &track_id);
    std::vector<Track *> all_tracks();
    std::vector<CueRef> all_cues() const;
    std::size_t track_count() const;
    i64 total_cues() const;
private:
    std::map<std::string, Track> tracks_;
    int sequence_ = 0;
    i64 total_cues_ = 0;
};

class Journal {
public:
    void record(JournalEntry::Kind kind, const std::string &track_id,
                const Cue &cue = Cue(), const Cue &previous = Cue());
    std::size_t size() const;
    std::vector<JournalEntry> rewind(int steps);
private:
    std::deque<JournalEntry> entries_;
};

ParsedLine parse_line(const std::string &raw);
bool has_key(const KeyMap &pairs, const std::string &key);
i64 decode_int(const std::string &value, i64 low, i64 high);
std::string decode_id(const std::string &value);
std::string decode_lang(const std::string &value);
std::string decode_text(const std::string &value);
std::string decode_choice(const std::string &value, const std::vector<std::string> &choices);

Track make_track(const std::string &track_id, const std::string &lang, i64 duration_ms, int order);
Cue make_cue(i64 start_ms, i64 end_ms, const std::string &text, int size,
             const std::string &color, int confidence);

std::pair<int, std::vector<CueRef>> select_cues(const Registry &registry, const FilterSpec &spec);
std::vector<Track *> rank_tracks(Registry &registry, int top);
i64 duration_total(const std::vector<CueRef> &rows);

Aggregate aggregate(const std::vector<int> &confidences);
std::string cue_line(const Track &track, const Cue &cue);
std::string summary_line(std::size_t tracks, std::size_t cues, i64 total_duration,
                         const Aggregate &agg);
std::string track_line(const Track &track, const Aggregate &agg);
std::string rank_line(int position, const Track &track);

class Engine {
public:
    std::vector<std::string> register_track(const KeyMap &pairs);
    std::vector<std::string> caption(const KeyMap &pairs);
    std::vector<std::string> update(const KeyMap &pairs);
    std::vector<std::string> remove(const KeyMap &pairs);
    std::vector<std::string> rollback(const KeyMap &pairs);
    std::vector<std::string> filter(const KeyMap &pairs);
    std::vector<std::string> report(const KeyMap &pairs);
private:
    Registry registry_;
    Journal journal_;
};

}  // namespace engine
