#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

constexpr long long SCORE_MAX = 100000;
constexpr long long SENT_ABS_MAX = 100;
constexpr long long VIEWS_MAX = 100000000;
constexpr long long VIEW_DELTA_MAX = 1000000;
constexpr long long TOP_K_MAX = 100;
constexpr std::size_t ID_MAX = 16;
constexpr std::size_t TOPIC_MAX = 24;

extern const char *CATEGORIES[8];

struct Item {
    std::string id;
    std::string topic;
    std::string cat;
    long long score = 0;
    long long sent = 0;
    long long views = 0;
    long long seq = 0;
};

struct Store {
    std::map<std::string, Item> items;
    long long seq = 0;
};

struct Frame {
    std::string kind;
    std::string id;
    Item before;
    bool has_before = false;
};

struct History {
    std::vector<Frame> frames;
};

enum class IntCheck { Ok, Bad, Range };

bool tokenize(const std::string &line, std::vector<std::string> &out);
IntCheck classify_int(const std::string &tok, long long lo, long long hi, long long *out);
bool valid_id(const std::string &tok);
bool valid_topic(const std::string &tok);
bool valid_category(const std::string &tok);
long long trunc_div(long long num, long long den);

Store new_store();
Item make_item(const std::string &aid, const std::string &topic, const std::string &cat,
               long long score, long long sent, long long views);
Item *store_get(Store &store, const std::string &aid);
bool store_has(Store &store, const std::string &aid);
Item *store_put(Store &store, Item item);
Item *store_remove(Store &store, const std::string &aid);
Item *store_restore(Store &store, const Item &item);
std::vector<Item *> all_items(Store &store);
long long store_size(Store &store);
long long total_views(Store &store);

std::string do_add(Store &store, History &hist, const std::vector<std::string> &args);
std::string do_update(Store &store, History &hist, const std::vector<std::string> &args);
std::string do_view(Store &store, History &hist, const std::vector<std::string> &args);
std::string do_delete(Store &store, History &hist, const std::vector<std::string> &args);

void hist_push(History &hist, const Frame &frame);
long long hist_depth(History &hist);
bool hist_empty(History &hist);
bool hist_pop(History &hist, Frame *out);
std::string apply_inverse(Store &store, const Frame &frame);
std::string undo_cmd(Store &store, History &hist);

int compare_score_rows(const Item *left, const Item *right);
void sort_rows(std::vector<Item *> &rows);
std::vector<Item *> score_order(Store &store);
std::vector<Item *> range_scan(Store &store, long long lo, long long hi);
std::vector<Item *> by_category(Store &store, const std::string &cat);
long long match_count(const std::vector<Item *> &rows);
std::vector<long long> dense_rank(const std::vector<Item *> &rows, long long (*key_fn)(const Item *));

long long trend_of(const Item *item);
int compare_trend(const Item *left, const Item *right);
std::vector<Item *> rank_rows(Store &store);
std::vector<Item *> top_rows(Store &store, long long k);
IntCheck parse_topk(const std::string &tok, long long *out);

std::string category_report(Store &store, const std::string &cat);
long long median_score(Store &store);
long long distinct_categories(Store &store);
std::string global_report(Store &store);

std::string handle_range(Store &store, const std::vector<std::string> &args);
std::string handle_topn(Store &store, const std::vector<std::string> &args);
std::string handle_cat(Store &store, const std::vector<std::string> &args);
std::string handle_command(Store &store, History &hist, const std::vector<std::string> &tokens);
int run_stream();
