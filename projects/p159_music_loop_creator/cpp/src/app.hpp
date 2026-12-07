#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

struct Track {
    std::string id;
    std::string instrument;
    std::string pattern;
    int beats = 0;
    int bars = 0;
    int gain = 80;
    int active = 1;
};

struct Store {
    int tempo = 120;
    std::vector<Track> tracks;
};

enum UndoKind {
    UNDO_REMOVE = 0,
    UNDO_RESTORE = 1,
    UNDO_TEMPO = 2
};

struct UndoRecord {
    int kind = UNDO_REMOVE;
    std::string id;
    Track track;
    int tempo = 0;
};

struct History {
    std::vector<UndoRecord> records;
};

std::vector<std::string> split_line(const std::string &line);
std::string lower_copy(const std::string &text);
std::string upper_copy(const std::string &text);
bool parse_int_token(const std::string &token, int lo, int hi, int &out);
bool valid_id(const std::string &token);
bool valid_instrument(const std::string &token);
bool parse_pattern(const std::string &token, int &beats_out);
bool parse_active(const std::string &token, int &out);

Store make_store();
bool store_has(Store &store, const std::string &id);
Track *store_get(Store &store, const std::string &id);
void store_put(Store &store, const Track &track);
bool store_remove(Store &store, const std::string &id);
int store_count(Store &store);
bool store_is_full(Store &store);

bool matches(const Track &track, const std::string &instrument, int min_bars);
std::vector<Track> filter_tracks(Store &store, const std::string &instrument, int min_bars);
int count_active(const std::vector<Track> &tracks);
int total_beats(const std::vector<Track> &tracks);
std::vector<Track> lookup(Store &store, const std::vector<std::string> &ids);

void sort_tracks(std::vector<Track> &tracks, const std::string &order);
std::vector<Track> top_by_bars(std::vector<Track> tracks, int limit);
int median_of(const std::vector<int> &values);
int bar_span(const std::vector<Track> &tracks);

std::string build_stats(Store &store);
std::string histogram(const std::vector<Track> &tracks);

void push_remove(History &history, const std::string &id);
void push_restore(History &history, const Track &track);
void push_tempo(History &history, int tempo);
int undo(History &history, Store &store, int steps);

std::string do_add(Store &store, History &history, const std::vector<std::string> &args);
std::string do_set(Store &store, History &history, const std::vector<std::string> &args);
std::string do_del(Store &store, History &history, const std::vector<std::string> &args);
std::string do_tempo(Store &store, History &history, const std::vector<std::string> &args);

#endif
