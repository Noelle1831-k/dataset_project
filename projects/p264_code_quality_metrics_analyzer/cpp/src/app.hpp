#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

const int MAX_ID_LEN = 16;
const int MAX_NAME_LEN = 24;
const int MAX_MODULES = 256;
const int HISTORY_LIMIT = 256;
const int SCORE_SPAN = 10000;

struct Item {
    std::string ident;
    std::string name;
    int loc;
    int cx;
    int dup;
    int cov;
    int style;

    Item() : ident(), name(), loc(0), cx(0), dup(0), cov(0), style(0) {}
};

struct Store {
    std::map<std::string, Item> items;
};

struct HistoryEntry {
    std::string action;
    std::string ident;
    std::string field;
    Item snapshot;
    int old_value;
    bool has_snapshot;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct Mutator {
    Store *store;
    History *history;

    Mutator() : store(NULL), history(NULL) {}
};

struct Summary {
    int count;
    int total;
    int mean;
    int median;
    int low;
    int high;
};

std::vector<std::string> split_fields(const std::string &line);
bool is_blank(const std::string &line);
std::string upper_copy(const std::string &token);
bool parse_int_token(const std::string &token, int &out);
bool parse_bounded(const std::string &token, int low, int high, int &out);
bool valid_token(const std::string &token, std::size_t max_len);
bool valid_ident(const std::string &token);
std::string normalize_field(const std::string &token);
bool field_value(const std::string &field, const std::string &token, int &out);
bool numeric_field(const std::string &field);

int complexity_points(int cx);
int duplication_points(int dup);
int coverage_points(int cov);
int style_points(int style);
int calc_score(const Item &item);
std::string grade_of(int score);
std::vector<std::string> flags_of(const Item &item);
std::string flags_text(const Item &item);
int metric_value(const Item &item, const std::string &field);
Summary summarize(const std::vector<const Item *> &items, const std::string &field);
std::string format_stats(const std::string &field, const std::vector<const Item *> &items);
std::string format_report(const std::vector<const Item *> &items);

std::vector<const Item *> store_all(const Store &store);
bool store_has(const Store &store, const std::string &ident);
bool store_full(const Store &store);
const Item *store_get(const Store &store, const std::string &ident);
Item *store_get_mut(Store &store, const std::string &ident);
bool store_insert(Store &store, const Item &item);
bool store_erase(Store &store, const std::string &ident, Item &out);

void history_record_add(History &history, const std::string &ident);
void history_record_update(History &history, const std::string &ident, const std::string &field, int old_value);
void history_record_delete(History &history, const Item &item);
bool history_undo(History &history, Store &store, std::string &action, std::string &ident);

std::string do_add(Mutator &mutator, const std::vector<std::string> &args);
std::string do_update(Mutator &mutator, const std::vector<std::string> &args);
std::string do_delete(Mutator &mutator, const std::vector<std::string> &args);
std::string do_undo(Mutator &mutator, const std::vector<std::string> &args);

std::string format_mod(const Item &item);
std::vector<const Item *> filter_by_score(const std::vector<const Item *> &items, int min_score);
std::vector<const Item *> scan_range(const std::vector<const Item *> &items, const std::string &field, int low, int high);

std::vector<const Item *> rank_items(const std::vector<const Item *> &items, int limit);
std::string rank_line(int position, const Item &item);
std::vector<std::pair<std::string, int> > recommendations(const Item &item);

#endif
