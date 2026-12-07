#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using ll = long long;

constexpr ll MAX_AMOUNT = 100000000LL;
constexpr ll MAX_ID = 1000000LL;
constexpr ll MAX_DAY = 365LL;
constexpr ll MAX_TOP = 100LL;
constexpr size_t MAX_CAT = 12;

struct Expense {
    int eid;
    std::string cat;
    ll amount;
    int day;
};

struct Action {
    std::string kind;
    int eid;
    ll old_amount;
    Expense rec;
    std::string cat;
    bool had;
    ll prev;
};

struct Store {
    std::map<int, Expense> items;
    std::map<std::string, ll> budgets;
    std::set<std::string> categories;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool all_digits(const std::string &text);
bool parse_uint(const std::string &text, ll limit, ll &out);
bool valid_cat(const std::string &text);
const char *num_error(const std::string &text, ll limit, ll low, ll &out);

/* store.cpp */
bool store_has(const Store &store, int eid);
Expense *store_get(Store &store, int eid);
void store_put(Store &store, const Expense &exp);
bool store_drop(Store &store, int eid, Expense &dropped);
void store_refresh_category(Store &store, const std::string &cat);
ll store_category_total(const Store &store, const std::string &cat, ll &seen);
std::vector<Expense> store_all(const Store &store);
std::vector<std::string> store_known_categories(const Store &store);

/* mutations.cpp */
std::vector<std::string> add_expense(Store &store, std::vector<Action> &hist, const std::vector<std::string> &tokens);
std::vector<std::string> update_expense(Store &store, std::vector<Action> &hist, const std::vector<std::string> &tokens);
std::vector<std::string> delete_expense(Store &store, std::vector<Action> &hist, const std::vector<std::string> &tokens);
std::vector<std::string> set_budget(Store &store, std::vector<Action> &hist, const std::vector<std::string> &tokens);

/* history.cpp */
void record_add(std::vector<Action> &hist, int eid);
void record_update(std::vector<Action> &hist, int eid, ll old_amount);
void record_delete(std::vector<Action> &hist, const Expense &exp);
void record_budget(std::vector<Action> &hist, const std::string &cat, bool had, ll prev);
std::vector<std::string> undo(Store &store, std::vector<Action> &hist);

/* query.cpp */
std::vector<std::string> list_category(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> top_expenses(Store &store, const std::vector<std::string> &tokens);

/* ranking.cpp */
bool expense_before(const Expense &left, const Expense &right);
std::vector<Expense> by_amount_then_id(std::vector<Expense> items);
std::vector<ll> rank_amounts(const std::vector<ll> &values);
std::vector<Expense> top_k(std::vector<Expense> items, size_t k);

/* analytics.cpp */
std::vector<std::string> report(Store &store);
std::vector<std::string> stats(Store &store);

/* main.cpp */
std::vector<std::string> dispatch(Store &store, std::vector<Action> &hist, const std::vector<std::string> &tokens);
int run_loop(std::istream &in, std::ostream &out);

#endif
