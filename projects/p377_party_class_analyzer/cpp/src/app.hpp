#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct ClassItem {
    std::string cid;
    std::string name;
    std::string role;
    int atk;
    int dfn;
    int util;
    int cost;
};

struct HistoryRec {
    std::string kind;
    std::string cid;
    int index;
    int atk;
    int dfn;
    int util;
    int cost;
};

struct Store {
    int cap;
    std::vector<ClassItem> classes;
    std::vector<std::string> party;
    Store();
    void reset(int new_cap);
};

std::vector<std::string> split_ws(const std::string &line);
bool parse_int_arg(const std::string &token, int *out);
bool valid_token(const std::string &token, std::size_t limit);
std::string canonical_role(const std::string &token);
int role_bonus(const std::string &role);

ClassItem *store_find(Store &store, const std::string &cid);
int store_party_index(Store &store, const std::string &cid);
bool store_add_class(Store &store, const ClassItem &item);
bool store_insert_party(Store &store, const std::string &cid, int index);

void mutation_add(Store &store, const std::vector<std::string> &args);
void mutation_update(Store &store, std::vector<HistoryRec> &history, const std::vector<std::string> &args);
void mutation_pick(Store &store, std::vector<HistoryRec> &history, const std::vector<std::string> &args);
void mutation_drop(Store &store, std::vector<HistoryRec> &history, const std::vector<std::string> &args);

void history_push_pick(std::vector<HistoryRec> &history, const std::string &cid);
void history_push_drop(std::vector<HistoryRec> &history, const std::string &cid, int index);
void history_push_update(std::vector<HistoryRec> &history, const ClassItem &item);
void history_undo(Store &store, std::vector<HistoryRec> &history);

int class_score(const ClassItem &item);
std::vector<ClassItem *> sorted_classes(Store &store);
void ranking_top(Store &store, int k);

std::vector<ClassItem *> select_by_role(const std::vector<ClassItem *> &items, const std::string &role);
std::string format_class(const ClassItem &item);
void query_role(Store &store, const std::string &role);

const char *verdict_for(int score);
void analytics_eval(Store &store);
void analytics_stats(Store &store);

void run_stream(Store &store, std::vector<HistoryRec> &history, std::istream &source);

#endif
