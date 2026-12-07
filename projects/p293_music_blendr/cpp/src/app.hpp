#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Track {
    std::string id;
    int bpm;
    int pitch;
    int gain;
    int dur;
};

struct RankEntry {
    std::string id;
    int score;
};

struct HistoryRecord {
    std::string kind;
    Track track;
    std::string field;
    int old_value;
};

class Store {
 public:
    explicit Store(int cap = 200);
    int size() const;
    bool has(const std::string &id) const;
    const Track *get(const std::string &id) const;
    Track *find(const std::string &id);
    bool put(const Track &track);
    bool remove(const std::string &id, Track &out);
    std::vector<std::string> ids() const;
    int capacity;
    std::map<std::string, Track> items;
};

class History {
 public:
    explicit History(int cap = 64);
    int size() const;
    void record_add(const Track &track);
    void record_remove(const Track &track);
    void record_set(const Track &track, const std::string &field, int old_value);
    bool pop(HistoryRecord &out);
    int limit;
    std::vector<HistoryRecord> records;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &text, int &out);
bool valid_id(const std::string &text);
bool valid_field(const std::string &field);
bool field_bounds(const std::string &field, int &low, int &high);
bool in_range(int value, int low, int high);

std::string load_track(Store &store, const std::vector<std::string> &args, Track &out);
std::string set_track(Store &store, const std::vector<std::string> &args,
                      std::string &id, std::string &field, int &value);
std::string delete_track(Store &store, const std::vector<std::string> &args, Track &out);
std::string blend_tracks(Store &store, const std::vector<std::string> &args, Track &out);

void invert(Store &store, const HistoryRecord &record);
std::string undo(Store &store, History &history, int steps, int &done);
bool parse_steps(const std::vector<std::string> &args, int &steps);

std::string parse_range(const std::vector<std::string> &args, int &lo, int &hi);
std::vector<Track> scan(const Store &store, int lo, int hi);
std::vector<std::string> render_list(const std::vector<Track> &tracks);

int score_of(const Track &track);
bool parse_k(const std::vector<std::string> &args, int &k);
std::vector<RankEntry> ordered(const Store &store);
std::vector<RankEntry> top_k(const Store &store, int k);
std::vector<std::string> render_rank(const std::vector<RankEntry> &entries);

std::string stats_line(const Store &store);
