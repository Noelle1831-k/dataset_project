#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <ios>
#include <cstring>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>

struct Item {
    std::string id;
    std::string name;
    int loc = 0;
    int branches = 0;
    int loops = 0;
    int depth = 0;
    int dupes = 0;
};

struct Store {
    std::map<std::string, Item> data;
    int capacity;
};

enum ParseStatus { PARSE_OK, PARSE_BAD_ARGS, PARSE_RANGE };

struct ParseResult {
    ParseStatus status;
    int value;
};

struct Action {
    std::string kind;
    std::string id;
    Item item;
    std::string field;
    int old_value;
    bool has_item;
};

struct History {
    std::vector<Action> entries;
};

/* parser.cpp */
bool tokenize_line(const std::string &line, std::vector<std::string> &tokens);
bool valid_id(const std::string &token);
bool valid_name(const std::string &token);
ParseResult parse_int_arg(const std::string &token, int low, int high);
std::string parse_status_name(ParseStatus status);
bool need_args(const std::vector<std::string> &tokens, std::size_t count);

/* store.cpp */
void store_init(Store *store);
bool store_has(const Store *store, const std::string &ident);
Item *store_get(Store *store, const std::string &ident);
bool store_put(Store *store, const Item &item);
bool store_remove(Store *store, const std::string &ident);
int store_size(const Store *store);
std::vector<std::string> store_ids(const Store *store);
Item make_item(const std::string &ident, const std::string &name, int loc,
               int branches, int loops, int depth, int dupes);

/* mutations.cpp */
int cyclomatic(const Item &item);
int penalty_of(const Item &item);
int score_of(const Item &item);
std::string grade_of(int score);
std::string hints_of(const Item &item);
std::vector<std::string> cmd_add(Store *store, History *hist,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmd_update(Store *store, History *hist,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> cmd_delete(Store *store, History *hist,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> cmd_compute(Store *store,
                                     const std::vector<std::string> &tokens);

/* history.cpp */
void history_init(History *hist);
void history_push(History *hist, const Action &action);
bool history_pop(History *hist, Action *out);
int history_size(const History *hist);
std::string undo_last(Store *store, History *hist);

/* query.cpp */
bool query_matches(const Item &item, int min_score, int max_depth);
std::vector<Item> query_select(Store *store, int min_score, int max_depth);
std::vector<std::string> cmd_query(Store *store,
                                   const std::vector<std::string> &tokens);

/* ranking.cpp */
bool comes_before(const Item &left, const Item &right);
std::vector<Item> rank_all(const std::vector<Item> &items);
std::vector<Item> top_k(Store *store, int k);
std::vector<std::string> cmd_top(Store *store,
                                 const std::vector<std::string> &tokens);

/* analytics.cpp */
int mean_of(const std::vector<int> &values);
int median_of(const std::vector<int> &values);
std::vector<int> grade_counts(const std::vector<Item> &items);
std::vector<std::string> cmd_stats(Store *store,
                                   const std::vector<std::string> &tokens);

/* main.cpp */
std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                  Store *store, History *hist);

#endif
