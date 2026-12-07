#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

const int MAX_CLIPS = 1000;
const int MAX_HISTORY = 100;
const long long MAX_TIME = 1000000;
const long long MAX_GAIN = 3000;
const long long MAX_INTENSITY = 10000;
const long long MAX_OVERLAYS = 64;

struct Clip {
    std::string cid;
    long long start;
    long long duration;
    char kind;
    long long gain;
    std::string filter;
    long long intensity;
    long long overlays;
    long long end() const;
};

struct Store {
    std::vector<Clip> clips;
    int count() const;
    int find_index(const std::string &cid) const;
    Clip *find(const std::string &cid);
    const Clip *find(const std::string &cid) const;
    bool insert(const Clip &clip);
    bool remove_at(int index);
    Store clone() const;
    void replace_with(const Store &other);
};

struct Snapshot {
    std::string action;
    Store state;
};

struct History {
    std::vector<Snapshot> items;
    int size() const;
    void record(const Store &store, const std::string &action);
    bool discard_last();
    std::string undo(Store &store);
    void clear();
    std::string last_action() const;
};

struct Ranked {
    long long score;
    Clip clip;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &text, long long &value);
bool parse_bounded(const std::string &text, long long low, long long high, long long &value);
bool valid_id(const std::string &text);
bool valid_kind(const std::string &text);
bool valid_filter(const std::string &text);
long long filter_weight(const std::string &name);
long long trunc_div(long long numerator, long long denominator);

std::string add_clip(Store &store, const std::string &cid, long long start,
                     long long duration, char kind, long long gain);
std::string trim_clip(Store &store, const std::string &cid, long long duration);
std::string merge_clips(Store &store, const std::string &first_id,
                        const std::string &second_id, const std::string &new_id);
std::string effect_clip(Store &store, const std::string &cid,
                        const std::string &filter_name, long long intensity);
std::string audio_clip(Store &store, const std::string &cid, long long gain);
std::string overlay_clip(Store &store, const std::string &cid, long long count);

bool clip_intersects(const Clip &clip, long long low, long long high);
bool compare_clips(const Clip &left, const Clip &right);
std::vector<Clip> collect_range(const Store &store, long long low, long long high);
int render_query(const Store &store, long long low, long long high);
std::vector<Clip> filtered_clips(const Store &store);
int kind_count(const Store &store, char kind);

long long score_clip(const Clip &clip);
bool compare_ranked(const Ranked &left, const Ranked &right);
std::vector<Ranked> rank_items(const Store &store, long long limit);
Clip *best_clip(Store &store);
int render_rank(const Store &store, long long limit);

long long duration_median(const Store &store);
void render_stats(const Store &store);
long long render_export(const Store &store, long long low, long long high);

#endif
