#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

inline const string ERR_SYNTAX = "ERR SYNTAX";
inline const string ERR_ARG = "ERR ARG";
inline const string ERR_NOINIT = "ERR NOINIT";
inline const string ERR_NOTFOUND = "ERR NOTFOUND";
inline const string ERR_CAPACITY = "ERR CAPACITY";
inline const string ERR_NO_UNDO = "ERR NO_UNDO";

inline constexpr int MAX_ITEM_NAME = 24;
inline constexpr int MIN_CAPACITY = 1;
inline constexpr int MAX_CAPACITY = 100000;
inline constexpr int MAX_DEPTH = 200;
inline constexpr int ADD_KIND = 1;
inline constexpr int UPDATE_KIND = 2;
inline constexpr int DEL_KIND = 3;

struct Item {
    int item_id;
    string name;
    int sets;
    int reps;
    int load;

    Item();
    Item(int id, const string &label, int s, int r, int l);
    int volume() const;
    int tonnage() const;
    int cost() const;
    string render() const;
};

struct Store {
    bool ready;
    string athlete;
    string sport;
    int capacity;
    int next_id;
    vector<Item> items;

    Store();
    void reset(const string &who, const string &what, int cap);
    int index_of(int item_id) const;
    void insert_item(const Item &item);
    Item remove_at(int pos);
    int used_cost() const;
};

struct Action {
    int kind;
    int item_id;
    string name;
    int sets;
    int reps;
    int load;

    Action();
    Action(int k, int id, const string &label, int s, int r, int l);
};

struct History {
    vector<Action> entries;

    void clear();
    void record(int kind, int id, const string &label, int s, int r, int l);
    string undo(Store &store);
};

vector<string> tokenize(const string &line);
bool parse_int(const string &token, int &out);
bool parse_bounded(const string &token, int low, int high, int &out);
bool parse_id(const string &token, int &out);
bool parse_name(const string &token, int limit, string &out);
bool arity(const vector<string> &tokens, size_t expected);

int item_cost(int sets, int reps, int load);
string add_item(Store &store, History &history, const string &name, int sets, int reps, int load);
string update_item(Store &store, History &history, int id, int sets, int reps, int load);
string delete_item(Store &store, History &history, int id);

vector<Item> collect_matches(const Store &store, int min_cost);
vector<string> render_list(const Store &store, int min_cost);

bool rank_less(const Item &a, const Item &b);
vector<Item> ordered_items(const Store &store);
vector<string> render_top(const Store &store, int limit);

int total_volume(const Store &store);
int total_tonnage(const Store &store);
int max_tonnage(const Store &store);
int median_tonnage(const Store &store);
string render_stats(const Store &store);
string render_state(const Store &store);

vector<string> dispatch(Store &store, History &history, const vector<string> &tokens);

#endif
