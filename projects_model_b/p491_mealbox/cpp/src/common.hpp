#pragma once

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, Arg, Plan, Range, Exists, NotFound, Empty, Limit, Budget };

struct DomainError {
    Status status;
};

string status_code(Status status);

struct Totals {
    i64 meals = 0;
    i64 subtotal = 0;
};

struct Item {
    string item_id;
    string restaurant;
    i64 price = 0;
    i64 prep = 0;
    i64 slots = 0;
};

struct Subscriber {
    string uid;
    string plan;
    i64 zipcode = 0;
    i64 version = 1;
    i64 day = -1;
    i64 window = -1;
    string status = "ACTIVE";
    map<string, i64> selections;
};

struct Snapshot {
    i64 version = 0;
    i64 day = 0;
    i64 window = 0;
    map<string, i64> selections;
};

struct Score {
    i64 qty = 0;
    i64 revenue = 0;
};

struct MenuStats {
    i64 count = 0;
    i64 total = 0;
    i64 average = 0;
    i64 median = 0;
};

i64 plan_capacity(const string& plan);
i64 plan_budget(const string& plan);
i64 delivery_fee(const string& plan);
Item new_item(const string& id, const string& restaurant, i64 price, i64 prep, i64 slots);
Subscriber new_subscriber(const string& uid, const string& plan, i64 zipcode);
Totals basket_totals(const map<string, i64>& selections, const map<string, Item>& menu);

vector<string> tokenize(const string& line);
void expect_count(const vector<string>& tokens, size_t count);
string parse_code(const string& raw);
i64 parse_bounded_int(const string& raw, i64 low, i64 high);
string parse_plan(const string& raw);
i64 parse_qty(const string& raw);

class Registry {
public:
    map<string, Subscriber> users;
    map<string, Item> menu;
    void add_user(const Subscriber& user);
    Subscriber& get_user(const string& uid);
    void add_item(const Item& item);
    const Item& get_item(const string& item_id) const;
    Totals basket(const Subscriber& user) const;
    size_t subscriber_count() const;
};

class JournalLog {
public:
    map<string, vector<Snapshot>> histories;
    void capture(const Subscriber& user);
    void restore(Subscriber& user);
    size_t depth(const string& uid) const;
};

class OperationEngine {
public:
    Registry& registry;
    JournalLog& journal;
    OperationEngine(Registry& registry_ref, JournalLog& journal_ref);
    vector<string> register_user(const string& uid, const string& plan, i64 zipcode);
    vector<string> catalog(const string& item_id, const string& restaurant, i64 price, i64 prep, i64 slots);
    vector<string> select(const string& uid, const string& item_id, i64 qty);
    vector<string> cancel(const string& uid, const string& item_id);
    vector<string> schedule(const string& uid, i64 day, i64 window);
    vector<string> rollback(const string& uid);
};

vector<pair<string, Score>> rank_restaurants(const Registry& registry);
vector<pair<string, Score>> top_k(const vector<pair<string, Score>>& ranked, i64 k);
vector<Item> filter_items(const Registry& registry, i64 max_price, i64 min_prep);
vector<string> leaderboard(const Registry& registry, i64 k);

MenuStats menu_stats(vector<i64> prices);
string render_register(const Subscriber& user);
string render_item(const Item& item);
string render_basket(const string& verb, const Subscriber& user, const string& item_id, i64 qty, i64 meals, i64 subtotal);
string render_schedule(const Subscriber& user, i64 fee, i64 subtotal);
string render_rollback(const Subscriber& user, i64 meals, i64 subtotal);
vector<string> render_leaderboard(const vector<pair<string, Score>>& rows, const MenuStats& stats);

}  // namespace engine
