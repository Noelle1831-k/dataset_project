#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Sample {
    long long ms;
    int bpm;
};

struct Track {
    std::string tid;
    long long base;
    std::vector<Sample> samples;
};

struct Store {
    std::map<std::string, Track> tracks;
};

struct Record {
    std::string op;
    std::string id;
    long long ms;
    long long bpm;
};

struct History {
    std::vector<Record> records;
    std::size_t limit;
    History() : limit(200) {}
};

struct Outcome {
    bool ok;
    std::string code;
    std::string text;
    Record inverse;
};

struct Row {
    std::string tid;
    long long delta;
    long long avg;
    int count;
};

struct Stats {
    long long n;
    long long base;
    long long lo;
    long long hi;
    long long avg;
    long long median;
    long long spread;
    long long delta;
    long long dev;
    long long peak_ms;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, long long &out);
bool valid_track_id(const std::string &tid);
bool parse_bpm(const std::string &token, long long low, long long high, int &out);
bool parse_ms(const std::string &token, long long &out);
bool parse_k(const std::string &token, int &out);
std::string command_of(const std::vector<std::string> &tokens);

long long last_ms(const Track &track);
int index_of(const Track &track, long long ms);
void add_sample(Track &track, long long ms, int bpm);
bool insert_sample(Track &track, long long ms, int bpm);
bool set_sample(Track &track, long long ms, int bpm);
bool del_sample(Track &track, long long ms);
std::vector<int> bpm_values(const Track &track);
bool store_exists(const Store &store, const std::string &tid);
Track *store_get(Store &store, const std::string &tid);
bool store_create(Store &store, const std::string &tid, long long base);
bool store_drop(Store &store, const std::string &tid);
void store_restore(Store &store, const Track &track);
std::vector<std::string> store_ids(const Store &store);

Outcome do_load(Store &store, const std::vector<std::string> &args);
Outcome do_sample(Store &store, const std::vector<std::string> &args);
Outcome do_set(Store &store, const std::vector<std::string> &args);
Outcome do_del(Store &store, const std::vector<std::string> &args);

bool history_push(History &history, const Record &record);
bool history_empty(const History &history);
Record history_pop(History &history);
std::string history_label(const Record &record);
bool history_apply(Store &store, const Record &record);

std::vector<Sample> scan_samples(const Track &track, long long low, long long high);
std::string format_range(const std::string &tid, const std::vector<Sample> &pairs);
long long total_span(const std::vector<Sample> &pairs);

long long delta_total(const std::vector<int> &values);
long long deviation_total(const std::vector<int> &values, long long base);
long long peak_sample(const std::vector<Sample> &samples);
Stats compute_stats(const Track &track);
std::string format_stats(const Track &track);

std::vector<Row> rank_tracks(Store &store, int k);
std::string format_rank(Store &store, int k);

std::string run_line(Store &store, History &history, const std::vector<std::string> &tokens);
int run(std::istream &input);

#endif
