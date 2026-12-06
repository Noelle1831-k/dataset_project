#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int MAX_MINUTES = 1440;
const int MAX_ID_LEN = 24;
const int MAX_ENTRIES = 4096;
const int MAX_HISTORY = 4096;
const int MAX_TOP = 100;
const int MAX_OFFSET = 1000000;
const int MAX_LIMIT = 10000;

struct Entry {
    std::string entry_id;
    std::string category;
    int minutes;
};

struct Store {
    std::vector<Entry> items;
    Entry *find(const std::string &entry_id);
    bool contains(const std::string &entry_id) const;
    int count() const;
    bool put(const std::string &entry_id, const std::string &category, int minutes);
    bool remove(const std::string &entry_id);
    std::vector<Entry> entries_by_id() const;
    std::vector<std::string> categories() const;
    int total_minutes() const;
};

struct HistoryRecord {
    std::string entry_id;
    std::string prev_category;
    int prev_minutes;
    bool had_prev;
};

struct History {
    std::vector<HistoryRecord> records;
    int size() const;
    void push(const HistoryRecord &payload);
    bool pop(HistoryRecord &out);
};

struct Stats {
    int count;
    int total;
    int avg;
    int max_value;
    int min_value;
    int median;
    int cats;
};

struct CategorySummary {
    std::string category;
    int count;
    int total;
    int avg;
    int share;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, int &out);
bool parse_bounded(const std::string &text, int low, int high, int &out);
bool valid_name(const std::string &text, int limit);
bool valid_id(const std::string &text);
bool valid_category(const std::string &text);

std::string add_entry(Store &store, History &history, const std::string &entry_id,
                      const std::string &category, int minutes);
std::string update_entry(Store &store, History &history, const std::string &entry_id,
                         const std::string &category, int minutes);
std::string delete_entry(Store &store, History &history, const std::string &entry_id);
void record(History &history, const std::string &entry_id, const std::string &prev_category,
            int prev_minutes, bool had_prev);
std::string undo_last(Store &store, History &history, std::string &entry_id);

std::vector<Entry> collect_entries(const Store &store, const std::string &category,
                                   bool has_filter);
std::vector<Entry> list_entries(const Store &store, const std::string &category,
                                bool has_filter, int offset, int limit);
bool parse_filter(const std::string &text, std::string &category, bool &has_filter);

std::vector<Entry> select_top(const Store &store, int limit, const std::string &category,
                              bool has_filter);

Stats compute_stats(const Store &store);
std::string format_stats(const Stats &stats);
bool category_summary(const Store &store, const std::string &category,
                      CategorySummary &summary);
std::string format_category(const CategorySummary &summary);

#endif
