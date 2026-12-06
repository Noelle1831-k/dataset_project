#ifndef P478_APP_HPP
#define P478_APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace fh {

constexpr int MEMBER_LIMIT = 100;
constexpr int VITAL_LIMIT = 5000;
constexpr int GOAL_LIMIT = 500;
constexpr int EVENT_LIMIT = 2000;
constexpr int HISTORY_LIMIT = 1000;

struct Member {
    std::string id;
    std::string name;
    int age = 0;
};

struct Vital {
    std::string mid;
    std::string kind;
    int value = 0;
    int seq = 0;
};

struct Goal {
    std::string mid;
    std::string kind;
    int target = 0;
    int deadline = 0;
};

struct Event {
    std::string eid;
    std::string mid;
    int day = 0;
    std::string type;
    int duration = 0;
    bool done = false;
    int done_day = -1;
};

struct HistoryEntry {
    std::string type;
    std::string mid;
    std::string name;
    std::string kind;
    std::string eid;
    int age = 0;
    int old_age = 0;
    int old_target = 0;
    int old_deadline = 0;
    bool had_old = false;
    int seq = 0;
};

struct Store {
    std::unordered_map<std::string, Member> members;
    std::vector<Vital> vitals;
    std::unordered_map<std::string, Goal> goals;
    std::unordered_map<std::string, Event> events;
    std::vector<HistoryEntry> history;
    int seq = 0;
};

struct EventStats {
    int total = 0;
    int done = 0;
    int open = 0;
    Event *next = nullptr;
};

struct GoalCounts {
    int total = 0;
    int met = 0;
    int pending = 0;
    int nodata = 0;
};

struct BpCounts {
    int normal = 0;
    int elevated = 0;
    int hypertension = 0;
    int na = 0;
};

std::string trim_text(const std::string &line);
std::vector<std::string> tokenize(const std::string &line);
bool is_member_id(const std::string &text);
bool is_event_id(const std::string &text);
bool is_person_name(const std::string &text);
bool parse_int(const std::string &text, int &value);

Store new_store();
Member *find_member(Store &st, const std::string &mid);
Event *find_event(Store &st, const std::string &eid);
std::string goal_key(const std::string &mid, const std::string &kind);
Goal *find_goal(Store &st, const std::string &mid, const std::string &kind);
bool latest_vital(Store &st, const std::string &mid, const std::string &kind, int &value);
int member_count(Store &st);
int vital_count(Store &st);
int goal_count(Store &st);
int event_count(Store &st);
bool member_has_data(Store &st, const std::string &mid);
int next_sequence(Store &st);
std::vector<Member *> members_sorted(Store &st);
std::vector<Event *> all_events_sorted(Store &st);
std::vector<Event *> events_for_member(Store &st, const std::string &mid);

void push_history(Store &st, const HistoryEntry &entry);
std::string undo_last(Store &st);

bool kind_valid(const std::string &kind);
bool value_in_range(const std::string &kind, int value);
std::string member_add(Store &st, const std::vector<std::string> &args);
std::string member_set(Store &st, const std::vector<std::string> &args);
std::string member_del(Store &st, const std::vector<std::string> &args);
std::string vital_add(Store &st, const std::vector<std::string> &args);
std::string goal_set(Store &st, const std::vector<std::string> &args);
std::string event_add(Store &st, const std::vector<std::string> &args);
std::string event_complete(Store &st, const std::vector<std::string> &args);

std::map<std::string, int> latest_map(Store &st, const std::string &mid);
std::vector<Goal *> goals_for(Store &st, const std::string &mid);
EventStats event_stats(const std::vector<Event *> &events);
std::string bp_category(const std::map<std::string, int> &latest);
std::string goal_state(const std::string &kind, bool has_latest, int latest, int target);
std::vector<std::pair<std::string, int>> metric_candidates(Store &st, const std::string &kind);
GoalCounts goal_counts(Store &st);
BpCounts bp_counts(Store &st);
EventStats event_totals(Store &st);

int bmi_value(bool has_weight, int weight, bool has_height, int height);
std::vector<std::string> report_member(Store &st, const std::string &mid);
std::vector<std::string> report_all(Store &st);

std::vector<std::pair<std::string, int>> ranked_candidates(Store &st, const std::string &kind);
std::vector<std::string> top_report(Store &st, const std::string &kind, int limit);

}  // namespace fh

#endif
