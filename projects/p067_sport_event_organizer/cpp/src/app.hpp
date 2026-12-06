#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

const int MAX_EVENTS = 64;
const int MAX_TEAMS = 16;
const int MAX_ACTIONS = 512;

struct Event {
    int id;
    std::string sport;
    int date;
    std::string location;
    int capacity;
    int total_players;
    std::vector<int> team_ids;
    std::string referee;
    int played;
    int home_score;
    int away_score;
};

struct Store {
    std::vector<Event> events;
};

struct Action {
    std::string kind;
    int event_id;
    int team_id;
    int players;
    Event snapshot;
};

struct History {
    std::vector<Action> records;
};

std::vector<std::string> split_line(const std::string &line);
bool parse_integer(const std::string &text, long long &value);
bool valid_word(const std::string &text);
bool in_range(long long value, long long low, long long high);

void store_reset(Store &state);
int store_find_index(const Store &state, int event_id);
Event *store_get(Store &state, int event_id);
bool store_add(Store &state, int event_id, const std::string &sport, int date,
               const std::string &location, int capacity);
bool store_remove(Store &state, int event_id);
bool store_restore(Store &state, const Event &snapshot);
int store_team_index(const Event &event, int team_id);
bool store_add_team(Event &event, int team_id, int players);
bool store_remove_team(Event &event, int team_id, int players);

std::string mut_add(Store &state, int event_id, const std::string &sport, int date,
                    const std::string &location, int capacity);
std::string mut_register(Store &state, int event_id, int team_id, int players);
std::string mut_assign(Store &state, int event_id, const std::string &referee);
std::string mut_result(Store &state, int event_id, int home_score, int away_score);
std::string mut_remove(Store &state, int event_id, Event &snapshot);

void history_clear(History &journal);
void history_record_add(History &journal, int event_id);
void history_record_register(History &journal, int event_id, int team_id, int players);
void history_record_assign(History &journal, int event_id);
void history_record_result(History &journal, int event_id);
void history_record_remove(History &journal, const Event &snapshot);
bool history_undo(History &journal, Store &state);

std::string query_status(const Event &event);
std::vector<int> query_filter(const Store &state, const std::string &mode,
                              const std::string &text_arg, int date_arg);
void query_print_event(const Event &event);

void rank_indices(const Store &state, std::vector<int> &indices);
int rank_top_played(const Store &state);

void analytics_print_stats(const Store &state);

#endif
