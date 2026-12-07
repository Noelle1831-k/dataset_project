#ifndef BUILD_ESTIMATOR_APP_HPP
#define BUILD_ESTIMATOR_APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

using ll = long long;

struct Item {
    std::string id;
    ll modules;
    ll loc;
    ll complexity;
    ll team;

    Item();
    Item(const std::string &ident, ll mods, ll lines, ll level, ll people);
};

struct Store {
    std::vector<Item> items;
    ll order;
};

struct RankRow {
    std::string id;
    ll elapsed;
};

struct Action {
    std::string kind;
    std::string id;
    int field;
    ll old_value;
    bool has_snapshot;
    Item snapshot;

    Action();
};

struct History {
    std::vector<Action> actions;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_nonneg(const std::string &text, ll &value);
bool parse_positive(const std::string &text, ll &value);
bool valid_id(const std::string &text);
int field_index(const std::string &name);
bool in_range(ll value, ll low, ll high);
bool valid_field_value(int index, ll value);

Store init_store();
Item *find_item(Store &store, const std::string &id);
Item *add_item(Store &store, const std::string &id, ll modules, ll loc, ll complexity, ll team);
Item *restore_item(Store &store, const Item &snapshot);
bool remove_item(Store &store, const std::string &id);
ll field_value(const Item &item, int index);
void set_field(Item &item, int index, ll value);

std::string cmd_add(Store &store, History &history, const std::vector<std::string> &args);
std::string cmd_set(Store &store, History &history, const std::vector<std::string> &args);
std::string cmd_del(Store &store, History &history, const std::vector<std::string> &args);

History init_history();
void record_action(History &history, const std::string &kind, const std::string &id,
                   int field, ll old_value, const Item *snapshot);
std::string cmd_undo(Store &store, History &history);

int filter_by_limit(const Store &store, ll max_total, RankRow *rows, int cap);

std::string cmd_rank(const RankRow *rows, int count, ll limit);

std::string grade_for(ll elapsed);
struct Metrics {
    ll compile_ms;
    ll link_ms;
    ll test_ms;
    ll raw;
    ll elapsed;
    std::string grade;
};
Metrics metrics_for(const Item &item);
std::string cmd_est(const Store &store, const std::vector<std::string> &args);
ll median_of(const std::vector<ll> &values);
std::string cmd_stats(const Store &store, const std::vector<std::string> &args);

#endif
