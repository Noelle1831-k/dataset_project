#ifndef APP_HPP
#define APP_HPP

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const long long MAX_MS = 1000000;
const long long MAX_NUMBER = 1000000000;

enum ActionType {
    ACT_ADD = 0,
    ACT_TRIM = 1,
    ACT_DELETE = 2
};

struct Clip {
    std::string id;
    std::string source;
    long long start;
    long long end;
};

struct HistoryEntry {
    int action;
    std::string id;
    bool has_item;
    Clip item;
};

struct Store {
    std::vector<Clip> clips;
    std::vector<HistoryEntry> history;
};

struct Stats {
    long long count;
    long long total;
    long long mean;
    long long median;
    long long minimum;
    long long maximum;
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_token(const std::string &value, std::size_t max_length);
bool parse_int(const std::string &text, long long &out);
bool in_range(long long value, long long low, long long high);
std::string command_name(const std::string &token);

Clip *find_clip(Store &store, const std::string &clip_id);
bool has_clip(Store &store, const std::string &clip_id);
void put_clip(Store &store, const Clip &clip);
bool remove_clip(Store &store, const std::string &clip_id);
std::vector<Clip> clips_in_id_order(Store &store);
std::vector<long long> live_durations(Store &store);

void record_add(Store &store, const std::string &clip_id);
void record_change(Store &store, int action, const Clip &clip);
bool undo(Store &store, long long steps);

std::string add_clip(Store &store, const std::string &clip_id,
    const std::string &source, const std::string &start_text,
    const std::string &end_text);
std::string trim_clip(Store &store, const std::string &clip_id,
    const std::string &start_text, const std::string &end_text);
std::string delete_clip(Store &store, const std::string &clip_id);

std::string clip_line(const Clip &clip);
std::vector<std::string> list_clips(Store &store,
    const std::string &min_text, const std::string &max_text);

std::vector<std::string> ranked_lines(Store &store, const std::string &count_text);

Stats compute_stats(Store &store);
std::string stats_line(Store &store);

#endif
