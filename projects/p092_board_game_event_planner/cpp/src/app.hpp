#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

struct Event {
    std::string id;
    std::string title;
    int date;
    int capacity;
    int minutes;
};

struct Player {
    std::string id;
    std::string name;
    int tier;
};

struct Game {
    std::string id;
    std::string title;
    int minp;
    int maxp;
    int minutes;
    int complexity;
};

struct Session {
    std::string eid;
    std::string gid;
};

struct Attendee {
    std::string eid;
    std::string pid;
    int pref;
};

struct State {
    std::map<std::string, Event> events;
    std::map<std::string, Player> players;
    std::map<std::string, Game> games;
    std::map<std::string, Session> sessions;
    std::vector<Attendee> attendees;
};

struct Outcome {
    bool ok;
    std::vector<std::string> lines;
};

struct HistoryEntry {
    std::string label;
    State snap;
};

struct History {
    std::vector<HistoryEntry> entries;
};

const int MAX_EVENTS = 64;
const int MAX_PLAYERS = 128;
const int MAX_GAMES = 128;
const int MAX_SESSIONS = 64;
const int MAX_ATTENDEES = 512;
const int MAX_HISTORY = 64;
const int MAX_K = 10;

State init_state();
State snapshot_state(const State &state);

std::vector<std::string> tokenize(const std::string &line);
int parse_int(const std::string &text, int low, int high, bool &valid);
bool is_name(const std::string &text);
bool date_parts_ok(int value);
bool arity(const std::vector<std::string> &tokens, std::size_t want);
Outcome make_ok(const std::vector<std::string> &lines);
Outcome make_err(const std::string &code);

Event *find_event(State &state, const std::string &eid);
Player *find_player(State &state, const std::string &pid);
Game *find_game(State &state, const std::string &gid);
Session *find_session(State &state, const std::string &eid);
Attendee *find_attendee(State &state, const std::string &eid, const std::string &pid);
void add_attendee(State &state, const std::string &eid, const std::string &pid, int pref);
bool remove_attendee(State &state, const std::string &eid, const std::string &pid);
int party_size(State &state, const std::string &eid);

Outcome cmd_event(State &state, const std::vector<std::string> &tokens);
Outcome cmd_player(State &state, const std::vector<std::string> &tokens);
Outcome cmd_game(State &state, const std::vector<std::string> &tokens);
Outcome cmd_join(State &state, const std::vector<std::string> &tokens);
Outcome cmd_leave(State &state, const std::vector<std::string> &tokens);
Outcome cmd_assign(State &state, const std::vector<std::string> &tokens);

int history_depth(const History &hist);
void history_record(History &hist, const std::string &label, const State &snap);
bool history_undo(History &hist, State &state, std::vector<std::string> &lines);

Outcome cmd_query(State &state, const std::vector<std::string> &tokens);
std::pair<std::string, int> top_event(State &state);

int avg_tier_milli(State &state, const std::string &eid);
int score_game(const Event &event, const Game &game, int party, int avg_milli);
Outcome cmd_recommend(State &state, const std::vector<std::string> &tokens);

std::string tier_spread(State &state, const std::string &eid);
Outcome cmd_stats(State &state, const History &hist);

#endif
