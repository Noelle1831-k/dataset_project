#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Expense {
    std::string id;
    std::string cat;
    long long amount;
    int day;
};

struct Store {
    std::unordered_map<std::string, Expense> expenses;
    std::unordered_map<std::string, long long> budgets;
};

struct UndoRecord {
    std::string kind;
    std::string id;
    bool has_prev;
    Expense prev;
    std::string cat;
    bool has_prev_limit;
    long long prev_limit;
};

struct History {
    std::deque<UndoRecord> records;
};

struct CategoryReport {
    long long count;
    long long total;
    long long mean;
    long long max_amount;
    long long min_amount;
    int over;
};

bool token_ok(const std::string &text);
bool as_int(const std::string &text, long long &value);
std::vector<std::string> parse_line(const std::string &line);
bool in_range(long long value, long long low, long long high);

long long store_count(const Store &store);
bool store_has(const Store &store, const std::string &id);
const Expense *store_get(const Store &store, const std::string &id);
void store_insert(Store &store, const Expense &expense);
void store_remove(Store &store, const std::string &id);
void store_set_budget(Store &store, const std::string &category, long long limit);
void store_drop_budget(Store &store, const std::string &category);
bool store_budget_of(const Store &store, const std::string &category, long long &limit);
std::vector<Expense> store_category_items(const Store &store, const std::string &category);

void history_push(History &history, const UndoRecord &record);
const UndoRecord *history_peek(const History &history);
void history_pop(History &history);
long long history_depth(const History &history);
bool history_empty(const History &history);
void history_clear(History &history);

std::string add_expense(Store &store, History &history, const std::string &id,
                        const std::string &category, long long amount, int day);
std::string update_expense(Store &store, History &history, const std::string &id,
                           long long amount, const std::string &category);
std::string delete_expense(Store &store, History &history, const std::string &id);
std::string set_budget(Store &store, History &history, const std::string &category, long long limit);
std::string undo_last(Store &store, History &history);

std::vector<Expense> range_scan(const Store &store, int low, int high);
long long count_in_range(const Store &store, int low, int high);
std::vector<Expense> category_expenses(const Store &store, const std::string &category);
std::vector<std::string> ids_in_order(const Store &store);

std::vector<Expense> rank_all(const Store &store);
std::vector<Expense> top_expenses(const Store &store, long long k);
std::vector<Expense> rank_category(const Store &store, const std::string &category);

CategoryReport category_report(const Store &store, const std::string &category);
std::string format_report(const std::string &category, const CategoryReport &report);
std::string overall_stats(const Store &store);

std::vector<std::string> handle_command(Store &store, History &history,
                                        const std::vector<std::string> &tokens);

#endif
