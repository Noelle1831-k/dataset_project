#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Cue {
    i64 start_ms = 0;
    i64 dur_ms = 0;
    std::string text;
    i64 end_ms() const;
};

struct Video {
    std::string vid;
    i64 dur_ms = 0;
    std::string lang;
    std::vector<Cue> cues;
    i64 coverage_bp() const;
    i64 chars() const;
    i64 gaps() const;
    Cue* cue_at(i64 start_ms);
    const Cue* cue_at(i64 start_ms) const;
};

struct ParsedLine {
    std::string cmd;
    std::map<std::string, std::string> pairs;
    std::string error;
};

struct JournalEntry {
    enum class Kind { Reg, Cap, Rev, Rem };
    Kind kind = Kind::Reg;
    std::string vid;
    i64 start_ms = 0;
    std::string old_text;
    Cue cue;
};

struct OpResult {
    bool ok = false;
    std::string line;
    std::string error;
    const Video* data = nullptr;
};

struct Leaderboard {
    bool ok = false;
    std::string metric;
    std::string error;
    std::vector<const Video*> selected;
};

ParsedLine parse_pairs(const std::string& line);
bool parse_int(const std::string& text, i64 lo, i64 hi, i64& out, std::string& error);
bool valid_tag(const std::string& text, std::size_t limit = 24);
std::string require_keys(const std::map<std::string, std::string>& pairs,
                         const std::vector<std::string>& keys);
std::string only_keys(const std::map<std::string, std::string>& pairs,
                      const std::vector<std::string>& allowed);

Video make_video(const std::string& vid, i64 dur_ms, const std::string& lang);
Cue make_cue(i64 start_ms, i64 dur_ms, const std::string& text);
bool fits(const Video& video, const Cue& cue);
std::string install_cue(Video& video, const Cue& cue);
bool remove_cue(Video& video, i64 start_ms, Cue& removed);

class VideoRegistry {
public:
    Status add(const Video& video);
    Video* get(const std::string& vid);
    const Video* get(const std::string& vid) const;
    bool remove(const std::string& vid);
    std::vector<Video*> videos();
    std::vector<const Video*> const_videos() const;
    std::vector<std::string> ids() const;
    std::size_t count() const;
    i64 cue_count() const;
private:
    std::map<std::string, Video> by_id_;
    i64 mutations_ = 0;
};

class JournalLog {
public:
    void record(const JournalEntry& entry);
    std::size_t depth() const;
    const JournalEntry* peek() const;
    bool rollback(i64 steps, const std::function<std::string(const JournalEntry&)>& inverse,
                  i64& applied, std::string& error);
    void clear();
    const std::vector<JournalEntry>& entries() const;
private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(VideoRegistry& registry, JournalLog& journal);
    OpResult reg(const std::map<std::string, std::string>& pairs);
    OpResult caption(const std::map<std::string, std::string>& pairs);
    OpResult revise(const std::map<std::string, std::string>& pairs);
    OpResult remove(const std::map<std::string, std::string>& pairs);
    OpResult rollback(const std::map<std::string, std::string>& pairs);
    OpResult report(const std::map<std::string, std::string>& pairs);
private:
    std::string invert(const JournalEntry& entry);
    VideoRegistry& registry_;
    JournalLog& journal_;
};

i64 metric_value(const Video& video, const std::string& metric);
std::vector<const Video*> filter_videos(const VideoRegistry& registry,
                                        const std::string& lang, bool has_lang,
                                        i64 low, bool has_low, i64 high, bool has_high);
std::vector<const Video*> rank_videos(const std::vector<const Video*>& videos,
                                      const std::string& metric, i64 limit);
Leaderboard decode_leaderboard(const std::map<std::string, std::string>& pairs,
                               const VideoRegistry& registry);

class MetricsCalculator {
public:
    static i64 mean(const std::vector<i64>& values);
    static i64 median(const std::vector<i64>& values);
    static i64 percentile(const std::vector<i64>& values, i64 percent);
    static std::map<std::string, i64> summary(const std::vector<const Video*>& videos);
};
std::string report_line(const Video& video);
std::string rank_line(i64 position, const Video& video);
std::vector<std::string> leaderboard_lines(const std::vector<const Video*>& selected);
std::string error_line(const std::string& code);

}  // namespace engine
