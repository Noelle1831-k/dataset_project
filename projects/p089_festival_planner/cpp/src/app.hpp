#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using ll = long long;

static const int SLOT_COUNT = 12;
static const int MAX_DRAW = 5000;
static const ll MIN_FEE = 1;
static const ll MAX_FEE = 100000;
static const ll MAX_PRICE = 100000;
static const ll MAX_BUDGET = 1000000000LL;
static const ll INT32_MAX_VALUE = 2147483647LL;
static const ll CAPACITY = 20000;
static const int HISTORY_LIMIT = 128;

struct OptionalInt {
    bool ok;
    ll value;
};

struct Booking {
    std::string id;
    std::string genre;
    ll fee;
    ll draw;
    ll slot;
    ll value() const;
};

struct Snapshot {
    ll day;
    ll budget;
    ll price;
    ll reputation;
    ll tickets;
    ll revenue;
    ll spent;
    std::vector<Booking> bookings;
};

struct Festival {
    bool initialized;
    ll budget;
    ll price_cents;
    ll reputation;
    ll day;
    ll tickets;
    ll revenue_cents;
    ll spent;
    std::vector<Booking> bookings;
    Festival();
    void reset(ll start_budget);
    int find(const std::string &ident) const;
    int slot_owner(ll slot) const;
    int count() const;
    ll draw_sum() const;
    std::map<std::string, int> genre_summary() const;
    std::vector<Booking> sorted_by_slot(bool filtered, const std::string &genre) const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> frames;
    void clear();
    void record(const Snapshot &snap);
    int depth() const;
    std::string undo(Festival &state);
    ll last_day() const;
};

struct DayMetrics {
    ll day;
    int weather;
    ll tickets;
    ll revenue;
    ll delta;
};

extern const char *WEATHER_NAMES[5];
extern const ll WEATHER_BP[5];

std::vector<std::string> tokenize(const std::string &line);
OptionalInt parse_int(const std::string &text);
bool valid_id(const std::string &text);
bool valid_genre(const std::string &text);
std::string upper_text(const std::string &text);

std::string book(Festival &state, History &hist, const std::string &ident,
                 const std::string &genre, const OptionalInt &fee,
                 const OptionalInt &draw, const OptionalInt &slot);
std::string cancel(Festival &state, History &hist, const std::string &ident);
std::string set_price(Festival &state, History &hist, const OptionalInt &cents);
ll demand_bp(ll price);
DayMetrics simulate_day(Festival &state);
std::vector<std::string> step(Festival &state, History &hist, const OptionalInt &days);

std::vector<std::string> list_lines(Festival &state, bool filtered, const std::string &genre);
std::string state_line(Festival &state);
std::vector<ll> free_slots(Festival &state);
std::vector<Booking> genre_filter(Festival &state, const std::string &genre);

std::vector<Booking> ranked(const Festival &state);
std::vector<std::string> top_lines(Festival &state, ll k);
int compare_pair(const Booking &left, const Booking &right);
std::map<ll, int> value_buckets(const Festival &state);

ll integer_mean(const std::vector<ll> &values);
ll median_value(const std::vector<ll> &values);
std::string top_genre(const std::map<std::string, int> &counts);
std::string format_day(const DayMetrics &metrics);
std::vector<std::string> stats_lines(Festival &state);
std::string mode_state(Festival &state);

#endif
