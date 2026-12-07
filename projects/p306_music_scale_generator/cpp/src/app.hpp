#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

constexpr int kIdMinLen = 1;
constexpr int kIdMaxLen = 12;
constexpr int kIntMaxDigits = 9;
constexpr int kPatternMaxDegrees = 12;
constexpr int kOffsetMin = 0;
constexpr int kOffsetMax = 11;
constexpr int kRootMin = 0;
constexpr int kRootMax = 11;
constexpr int kMaxHistory = 64;
constexpr int kMaxK = 64;
constexpr int kMinOctaves = 1;
constexpr int kMaxOctaves = 6;

extern const char *NOTE_NAMES[12];

struct Scale {
    std::string scale_id;
    int root;
    std::vector<int> pattern;
    int degrees() const;
    int span() const;
};

struct Store {
    std::map<std::string, Scale> items;
    int sequence = 0;
    Scale *find(const std::string &scale_id);
    bool has(const std::string &scale_id) const;
    void put(const Scale &scale);
    bool remove(const std::string &scale_id);
    int count() const;
    std::vector<Scale> all_sorted() const;
};

struct HistoryEntry {
    std::string kind;
    std::string scale_id;
    int root = 0;
    std::vector<int> pattern;
};

struct History {
    std::vector<HistoryEntry> entries;
    std::size_t limit = static_cast<std::size_t>(kMaxHistory);
    void push(const HistoryEntry &entry);
    void record_create(const std::string &scale_id);
    void record_update(const std::string &scale_id, int root, const std::vector<int> &pattern);
    void record_delete(const std::string &scale_id, int root, const std::vector<int> &pattern);
    int undo(int steps, Store &store);
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &token, long long &out);
bool valid_id(const std::string &token);
bool parse_pattern(const std::string &token, std::vector<int> &out);
std::string note_name(int midi);
std::vector<int> expand_notes(const Scale &scale, int octaves);
std::vector<Scale> filter_by_root(const std::vector<Scale> &scales, int root_filter);
int scale_score(const Scale &scale);

std::string cmd_define(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_update(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_delete(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_undo(Store &store, History &history, const std::vector<std::string> &tokens);
std::string cmd_notes(Store &store, const std::vector<std::string> &tokens);
std::string cmd_rank(Store &store, const std::vector<std::string> &tokens);
std::string cmd_stats(Store &store, const std::vector<std::string> &tokens);
std::string dispatch(Store &store, History &history, const std::vector<std::string> &tokens);

#endif
