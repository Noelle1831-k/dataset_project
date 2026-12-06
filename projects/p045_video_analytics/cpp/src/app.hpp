#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include <map>

struct Segment {
    int sid;
    std::string action;
    std::string obj;
    int count;
    int start;
    int end;
};

struct Video {
    std::string vid;
    std::string camera;
    std::string kind;
    long long duration;
    std::vector<Segment> segs;
    long long moves;
    long long path;
    long long posx;
    long long posy;
};

struct HistoryEntry {
    std::string kind;
    std::string vid;
    bool existed;
    bool has_snapshot;
    Video snapshot;
};

struct Store {
    std::map<std::string, Video> videos;
    std::vector<HistoryEntry> history;
    int next_sid;
};

struct Stats {
    long long videos;
    long long segs;
    long long objects;
    long long mean_dur;
    long long median_dur;
    long long max_count;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool is_blank_line(const std::string &line);
bool parse_int(const std::string &tok, long long &out);
bool parse_range(const std::string &tok, long long lo, long long hi, long long &out);
bool valid_name(const std::string &tok);
std::string parse_kind(const std::string &tok);
std::string parse_scope(const std::string &tok);

// store.cpp
Video make_video(const std::string &vid, const std::string &camera, const std::string &kind, long long duration);
Segment make_segment(int sid, const std::string &action, const std::string &obj, int count, int start, int end);
Video clone_video(const Video &video);
long long total_objects(const Video &video);
int segment_count(const Video &video);
void store_insert(Store &st, const Video &video);
bool store_remove(Store &st, const std::string &vid);

// history.cpp
void record_mutation(Store &st, const std::string &kind, const std::string &vid, bool existed, const Video *snapshot);
long long apply_undo(Store &st, long long n);
long long history_size(const Store &st);
std::string peek_action(const Store &st);
long long count_actions(const Store &st, const std::string &kind);

// mutations.cpp
bool dispatch_mutation(Store &st, const std::vector<std::string> &tokens, std::string &out);

// query.cpp
bool segment_less(const Segment &left, const Segment &right);
std::vector<Segment> sort_segments(const std::vector<Segment> &segs);
std::string format_segment(const Segment &seg);
std::vector<std::string> list_lines(const Video &video);
std::string handle_list(Store &st, const std::vector<std::string> &tokens);

// ranking.cpp
bool rank_less(const Video &left, const Video &right);
std::vector<Video> order_videos(const std::vector<Video> &videos);
bool video_selected(const Video &video, const std::string &kind);
std::vector<std::string> rank_lines(const std::vector<Video> &ordered, long long k);
std::string handle_rank(Store &st, const std::vector<std::string> &tokens);

// analytics.cpp
Stats summarize(const std::vector<Video> &videos);
long long integer_mean(long long total, long long count);
long long lower_median(std::vector<long long> durations);
std::string format_stats(const Stats &stats);
std::string handle_stats(Store &st, const std::vector<std::string> &tokens);

#endif
