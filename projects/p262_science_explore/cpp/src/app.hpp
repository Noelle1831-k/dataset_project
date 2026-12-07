#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Item {
    std::string id;
    int field;
    int cost;
    int quality;
    int runs;
    int last;
};

struct Action {
    std::string kind;
    std::string id;
    int cost;
    int quality;
    int runs;
    int last;
    int field;
};

struct Store {
    std::vector<Item> items;
    std::vector<Action> history;
};

std::vector<std::string> split_line(const std::string &line);
int field_index(const std::string &text);
std::string field_name(int code);
bool valid_id(const std::string &text);
bool parse_bounded(const std::string &text, int low, int high, int &out);

Item *find_item(Store &store, const std::string &ident);
bool add_item(Store &store, const Item &item);
bool remove_item(Store &store, const std::string &ident);

void record_action(Store &store, const std::string &kind, const std::string &ident,
                   int cost = 0, int quality = 0, int runs = 0,
                   int last = 0, int field = -1);
std::string undo_last(Store &store);

std::vector<std::string> cmd_add(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_update(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_delete(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_run(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_query(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_rank(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_stats(Store &store, const std::vector<std::string> &args);
std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens);

#endif
