#pragma once

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 DURATION_MIN = 1000;
constexpr i64 DURATION_MAX = 3600000;
constexpr i64 SCORE_MIN = 0;
constexpr i64 SCORE_MAX = 10000;
constexpr i64 SEGMENT_MIN_MS = 100;
constexpr int MAX_SEGMENTS = 1000;
constexpr i64 MAX_ABS = 1000000000;

struct Segment {
    std::string sid;
    i64 start = 0;
    i64 end = 0;
    i64 score = 0;

    i64 length() const { return end - start; }
};

struct Video {
    std::string id;
    i64 duration = 0;
    std::map<std::string, Segment> segments;

    int count() const { return static_cast<int>(segments.size()); }
    i64 total_score() const;
};

struct Registry {
    std::map<std::string, Video> videos;

    void add_video(const Video &video);
    Video *get_video(const std::string &video_id);
    const Video *get_video(const std::string &video_id) const;
    int video_count() const;
    i64 segment_count() const;
    Registry clone() const;
};

struct Journal {
    std::vector<Registry> snapshots;

    void record(const Registry &registry);
    int depth() const;
    bool rollback(int steps, Registry &restored);
};

struct ParseResult {
    bool ok = false;
    i64 value = 0;
    std::string error;
};

struct Reel {
    std::vector<Segment> selected;
    i64 used = 0;
};

struct RankRow {
    const Video *video = nullptr;
    i64 total = 0;
    int count = 0;
};

struct Rollup {
    i64 total = 0;
    int count = 0;
    i64 average = 0;
};

std::vector<std::string> tokenize(const std::string &line);
ParseResult parse_integer(const std::string &token);
bool valid_id(const std::string &token);
bool exact_arity(const std::vector<std::string> &tokens, std::size_t expected);
bool arity_between(const std::vector<std::string> &tokens, std::size_t low, std::size_t high);
bool decode_required(const std::vector<std::string> &tokens, std::size_t first,
                     std::vector<i64> &values, std::string &error);

Video make_video(const std::string &video_id, i64 duration);
Segment make_segment(const std::string &sid, i64 start, i64 end, i64 score);
bool valid_duration(i64 duration);
bool valid_score(i64 score);
bool valid_interval(i64 start, i64 end, i64 duration);
Segment *find_segment(Video &video, const std::string &sid);

bool intervals_conflict(const Segment &left, const Segment &right);
Reel select_reel(const Video &video, i64 budget);
std::vector<RankRow> rank_videos(const Registry &registry, int top_k, i64 min_total,
                                 int min_segments);

i64 mean_score(i64 total, int count);
Rollup video_rollup(const Video &video);
std::string format_registered(const Video &video);
std::string format_added(const Video &video, const Segment &segment);
std::string format_updated(const Video &video, const Segment &segment);
std::string format_removed(const Video &video, const std::string &sid);
std::string format_rollback(int steps, const Registry &registry);
std::string format_reel(const Video &video, const Reel &reel);
std::vector<std::string> format_leaderboard(const std::vector<RankRow> &rows);

class OperationEngine {
public:
    OperationEngine() = default;
    std::vector<std::string> dispatch(const std::vector<std::string> &tokens);

private:
    Registry registry_;
    Journal journal_;
    std::vector<std::string> register_video(const std::vector<std::string> &tokens);
    std::vector<std::string> add_segment(const std::vector<std::string> &tokens);
    std::vector<std::string> update_segment(const std::vector<std::string> &tokens);
    std::vector<std::string> remove_segment(const std::vector<std::string> &tokens);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);
    std::vector<std::string> report(const std::vector<std::string> &tokens);
    std::vector<std::string> leaderboard(const std::vector<std::string> &tokens);
};

}  // namespace engine
