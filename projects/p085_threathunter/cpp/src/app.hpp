#ifndef THREATHUNTER_APP_HPP
#define THREATHUNTER_APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace th {

constexpr int SCORE_MIN = 0;
constexpr int SCORE_MAX = 1000;
constexpr int TS_MAX = 1000000000;
constexpr int ID_MAX = 1000000000;
constexpr int K_MAX = 100000;
constexpr int WINDOW_MAX = 1000000;
constexpr int MINCOUNT_MAX = 1000;
constexpr std::size_t HISTORY_CAP = 64;
constexpr std::size_t HOST_MAX = 32;
constexpr std::size_t DIGIT_CAP = 12;
constexpr int CATEGORY_COUNT = 6;

struct Event {
    int eid;
    std::string host;
    std::string cat;
    int score;
    int ts;
    Event();
    Event(int id, const std::string &h, const std::string &c, int s, int t);
};

struct HistEntry {
    bool restore;
    Event event;
};

struct Store {
    std::vector<Event> events;
    std::vector<HistEntry> hist;
    int revision;
};

struct Summary {
    int count;
    int total;
    int avg;
    int median;
    int maxv;
    int minv;
};

struct HuntCell {
    int best;
    int start;
};

struct HuntHit {
    int best;
    std::string host;
    int start;
};

extern const char *const CATEGORY_NAMES[CATEGORY_COUNT];
extern const int CATEGORY_WEIGHTS[CATEGORY_COUNT];

std::vector<std::string> tokenize(const std::string &line);
bool is_digit_run(const std::string &text);
bool parse_integer(const std::string &text, int low, int high, int &out);
bool valid_host(const std::string &text);
bool valid_category(const std::string &text);
int category_weight(const std::string &cat);

Store new_store();
Event *find_event(Store &store, int eid);
bool has_event(Store &store, int eid);
void insert_event(Store &store, const Event &event);
void remove_event(Store &store, int eid);
int event_count(Store &store);
std::vector<int> sorted_ids(Store &store);
std::vector<Event> values(Store &store);

void record(Store &store, bool restore, const Event &event);
std::size_t history_depth(Store &store);
bool undo(Store &store, Event &reverted);
void clear_history(Store &store);

std::vector<std::string> cmd_add(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_update(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_del(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_undo(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_find(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_rank(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_hunt(Store &store, const std::vector<std::string> &args);
std::vector<std::string> cmd_stats(Store &store, const std::vector<std::string> &args);

bool passes(const Event &event, const std::string &cat, int lo, int hi);
std::string row_text(const Event &event);
std::vector<Event> scan(Store &store, const std::string &cat, int lo, int hi);
int risk_of(const Event &event);
Summary score_summary(const std::vector<Event> &events);
HuntCell widest_window(std::vector<Event> events, int window);
std::vector<HuntHit> hunt_hits(Store &store, int window, int mincount);

std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens);
void run(const std::string &text);

}  // namespace th

#endif
