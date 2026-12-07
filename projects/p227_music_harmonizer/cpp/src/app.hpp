#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace app {

struct Event {
    int pitch;
    int duration;
    int src;
    Event(int pitch_value, int duration_value, int source_value);
};

struct Track {
    std::string id;
    int root;
    int mode;
    int tempo;
    int level;
    std::vector<Event> notes;
    std::vector<Event> harmony;
    int score;

    Track(const std::string &track_id, int root_value, int mode_value,
          int tempo_value, int level_value);
    int note_count() const;
    int harmony_count() const;
    void clear_harmony();
    Track clone() const;
    std::string note_summary() const;
    std::string harmony_summary() const;
};

struct Store {
    std::vector<Track> tracks;

    int count() const;
    Track *find(const std::string &track_id);
    void append(const Track &track);
    bool remove(const Track &track);
    Store clone() const;
    void restore(const Store &snapshot);
    int total_notes() const;
    int total_harmony() const;
};

struct History {
    int limit;
    std::vector<Store> stack;

    explicit History(int limit_value = 32);
    int depth() const;
    void push(const Store &store);
    void drop_last();
    int undo(Store &store);
};

bool commit_or_rollback(History &history, const std::string &error);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int &value);
bool valid_id(const std::string &text);
bool parse_root(const std::string &text, int &value);
bool parse_mode(const std::string &text, int &value);
bool parse_style(const std::string &text, int &value);
bool parse_field(const std::string &text, int &value);
std::string root_name(int root);
std::string mode_name(int mode);
std::string style_name(int style);
std::string field_name(int field);
bool in_scale(int pitch, int root, int mode);

int interval_for(int mode, int style);
int longest_run(const std::vector<Event> &notes);
std::string add_track(Store &store, const std::string &track_id, int root,
                      int mode, int tempo, int level);
std::string add_note(Store &store, const std::string &track_id, int pitch,
                     int duration);
std::string update_track(Store &store, const std::string &track_id, int field,
                         int value);
std::string delete_track(Store &store, const std::string &track_id);

struct HarmonyResult {
    std::string error;
    int count;
    int coverage;
    int score;
    HarmonyResult();
};

HarmonyResult harmonize_track(Store &store, const std::string &track_id,
                              int style);
std::string normalized_set(int field, int value);

std::string track_line(const Track &track);
std::vector<std::string> all_tracks(Store &store);
std::vector<std::string> filter_tracks(Store &store, int minimum);
bool show_track(Store &store, const std::string &track_id,
                std::vector<std::string> &lines);

bool precedes(const Track &left, const Track &right);
bool compare_tracks(const Track &left, const Track &right);
std::vector<const Track *> ranked_tracks(Store &store);
std::vector<const Track *> top_tracks(Store &store, int limit);
std::vector<std::string> ranking_lines(Store &store, int limit);

int mean_value(const std::vector<int> &values);
int median_value(std::vector<int> values);

struct Aggregate {
    int tracks;
    int notes;
    int harmony;
    int avg_tempo;
    int median_tempo;
    int avg_level;
    int max_score;
    int min_score;
};

Aggregate aggregate(const Store &store);
std::string stats_line(const Store &store);

}  // namespace app

#endif
