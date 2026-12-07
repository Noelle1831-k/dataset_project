#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_TEXT = 60;
const int MAX_NAME = 16;
const int MAX_DURATION = 7200000;
const int MIN_SIZE = 8;
const int MAX_SIZE = 96;
const int INT_LIMIT = 1000000000;
const int MAX_VIDEOS = 64;
const int MAX_SEGS = 400;
const int MAX_HISTORY = 32;

const int KIND_VIDEO = 0;
const int KIND_CAP = 1;
const int KIND_DROP = 2;
const int KIND_STYLE = 3;

struct Segment {
    int sid;
    std::string vid;
    int start;
    int end;
    std::string text;
};

struct Video {
    std::string vid;
    std::string title;
    int duration;
    std::string font;
    int size;
    std::string color;
    std::vector<Segment> segs;
};

struct HistoryEntry {
    int kind;
    std::string vid;
    int sid;
    Segment seg;
    std::string font;
    int size;
    std::string color;
    bool has_seg;
};

struct Store {
    std::map<std::string, Video> videos;
    std::vector<std::string> order;
    int next_sid;
    std::vector<HistoryEntry> history;
    int seg_count;
};

std::string trim_line(const std::string &text);
bool is_blank(const std::string &line);
std::vector<std::string> split_tokens(const std::string &line);
std::vector<std::string> split_head(const std::string &line, int count);
bool parse_int(const std::string &token, int &out);
bool parse_name(const std::string &token, std::string &out);
bool parse_style_token(const std::string &token, std::string &out);
bool parse_range(const std::string &a, const std::string &b, int limit,
                 int &start, int &end);
bool parse_duration(const std::string &token, int &out);
bool clean_text(const std::string &raw, std::string &out);

Store new_store();
Video *get_video(Store &st, const std::string &vid);
Segment *get_segment(Store &st, int sid);
bool insert_segment(Store &st, const Segment &seg);
bool remove_segment(Store &st, int sid, Segment &out);
bool add_video(Store &st, const Video &video);
bool drop_video(Store &st, const std::string &vid);
std::vector<Segment> sorted_segments(const Video &video);

void push_video(Store &st, const std::string &vid);
void push_cap(Store &st, int sid);
void push_drop(Store &st, const Segment &seg);
void push_style(Store &st, const std::string &vid, const std::string &font,
                int size, const std::string &color);
std::vector<std::string> handle_undo(Store &st);

std::vector<std::string> handle_video(Store &st, const std::string &rest);
std::vector<std::string> handle_cap(Store &st, const std::string &rest);
std::vector<std::string> handle_drop(Store &st, const std::string &rest);
std::vector<std::string> handle_style(Store &st, const std::string &rest);

bool ordered_segments(Store &st, const std::string &vid,
                      std::vector<Segment> &out);
std::vector<std::string> handle_list(Store &st, const std::string &rest);
std::vector<std::string> handle_find(Store &st, const std::string &rest);

int word_count(const std::string &text);
int segment_score(const Segment &seg);
std::vector<std::string> handle_rank(Store &st, const std::string &rest);

std::string timestamp(int ms, bool comma);
int median_of(std::vector<int> values);
int overlap_pairs(const std::vector<Segment> &segments);
std::vector<std::string> handle_stats(Store &st, const std::string &rest);
std::vector<std::string> handle_export(Store &st, const std::string &rest);

#endif
