#ifndef QUICKSTUDY_APP_HPP
#define QUICKSTUDY_APP_HPP

#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

constexpr int MAX_ITEMS = 200;

struct Item {
    std::string id;
    std::string title;
    std::string category;
    int minutes = 0;
    int rating = 0;
};

struct Store {
    std::vector<Item> items;
};

struct Snapshot {
    std::string op;
    std::string item_id;
    std::vector<Item> items;
};

struct History {
    std::vector<Snapshot> stack;
};

extern Store g_store;
extern History g_history;

std::string qs_trim(const std::string &text);
std::vector<std::string> split_fields(const std::string &text);
bool parse_integer(const std::string &text, int &value);
bool valid_token(const std::string &text, int limit);
bool valid_id(const std::string &text);
bool valid_category(const std::string &text);
int parse_range(const std::string &text, int low, int high, bool &ok);
void command_split(const std::string &line, std::string &command, std::string &payload);

void store_reset();
int store_size();
int store_find_index(const std::string &item_id);
Item *store_get(const std::string &item_id);
bool store_insert(const Item &record);
bool store_remove_at(int index);
void store_replace_all(const std::vector<Item> &records);
std::vector<Item> store_clone_items();

void history_clear();
int history_record(const std::string &operation, const std::string &item_id);
int history_depth();
std::vector<std::string> history_undo();

std::vector<std::string> do_add(const std::string &payload);
std::vector<std::string> do_update(const std::string &payload);
std::vector<std::string> do_delete(const std::string &payload);

bool query_matches(const Item &record, const std::string &needle);
std::vector<std::string> query_search(const std::string &payload);

int ranking_score(const Item &record);
std::vector<Item> ranking_ranked_records();
std::vector<std::string> ranking_top(const std::string &payload);
bool ranking_plan_compare(const Item &left, const Item &right);
std::vector<std::string> ranking_plan(const std::string &payload);

std::vector<std::string> analytics_stats();

#endif
