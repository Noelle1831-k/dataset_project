#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <string>
#include <vector>
#include <map>

struct Item {
    std::string id;
    int duration_ms;
    int quality;
    int cuts;
    int cut_ms;
    int transition_ms;
    int boost;
    int edits;
};

struct Store {
    std::map<std::string, Item> items;
    std::size_t capacity;
    Store();
};

struct Snapshot {
    std::string op;
    std::string id;
    bool has_previous;
    Item previous;
};

struct History {
    std::vector<Snapshot> stack;
};

struct Stats {
    int count;
    int edited;
    int sum;
    int avg;
    int median;
    int min_score;
    int max_score;
    std::string top;
};

std::vector<std::string> split_line(const std::string &line);
bool parse_int(const std::string &token, int low, int high, int &out);
bool valid_id(const std::string &token);
bool arity(const std::vector<std::string> &tokens, std::size_t expected);
std::string command_of(const std::vector<std::string> &tokens);

Item make_item(const std::string &id, int duration_ms, int quality, int cuts);
bool store_insert(Store &store, const Item &item);
bool store_contains(const Store &store, const std::string &id);
Item *store_find(Store &store, const std::string &id);
bool store_replace(Store &store, const Item &item);
bool store_remove(Store &store, const std::string &id);
int clamp_int(int value, int low, int high);

void history_push(History &history, const std::string &op, const std::string &id,
                  const Item *previous);
bool history_pop(History &history, Snapshot &out);

int score_of(const Item &item);
std::vector<Item> ranked_clips(const Store &store, int wanted);

std::string add_clip(Store &store, History &history, const std::string &id,
                     int duration_ms, int quality, int cuts);
std::string edit_clip(Store &store, History &history, const std::string &id,
                      int cut_ms, int transition_ms, int boost);
std::string delete_clip(Store &store, History &history, const std::string &id);
std::string undo_clip(Store &store, History &history);

std::vector<Item> list_clips(const Store &store, int min_score);
std::string clip_row(const Item &item);
std::vector<std::string> format_listing(const std::vector<Item> &matches);

Stats build_stats(const Store &store);
std::string format_stats(const Stats &stats);

std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                  Store &store, History &history);
int run();
