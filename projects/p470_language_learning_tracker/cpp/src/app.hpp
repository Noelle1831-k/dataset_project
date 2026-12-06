#ifndef APP_HPP
#define APP_HPP
#include <string>
#include <vector>

struct Goal {
    int id;
    int target;
};

struct Session {
    int id;
    int gid;
    int minutes;
    int day;
};

struct Word {
    int id;
    int gid;
    int mastery;
    std::string term;
};

struct State {
    std::vector<Goal> goals;
    std::vector<Session> sessions;
    std::vector<Word> words;
};

struct Snapshot {
    State state;
    std::string action;
};

struct History {
    std::vector<Snapshot> entries;
};

struct RankRow {
    int gid;
    int progress;
    long long minutes;
};

std::vector<std::string> split_args(const std::string &line);
bool parse_int(const std::string &text, int &value);
bool in_range(int value, int low, int high);
bool valid_term(const std::string &text);
bool require_argc(const std::vector<std::string> &args, std::size_t count);

State new_state();
Goal *find_goal(State &state, int gid);
Session *find_session(State &state, int sid);
Word *find_word(State &state, int wid);
bool add_goal(State &state, int gid, int target);
bool add_session(State &state, int sid, int gid, int minutes, int day);
bool upsert_word(State &state, int wid, int gid, const std::string &term, int mastery);

std::string set_goal(State &state, History &history, int gid, int target);
std::string create_session(State &state, History &history, int sid, int gid, int minutes, int day);
std::string put_word(State &state, History &history, int wid, int gid, const std::string &term, int mastery);
std::string remove_goal(State &state, History &history, int gid);
std::string remove_session(State &state, History &history, int sid);
std::string remove_word(State &state, History &history, int wid);

void restore(State &state, const State &snapshot);
void remember(History &history, const State &state, const std::string &action);
std::size_t history_depth(const History &history);
std::string peek_action(const History &history);
bool undo(History &history, State &state, std::string &action);

int progress_bps(long long total_minutes, int target);
long long all_minutes(const State &state, int gid);
std::pair<int, int> word_average(const State &state, int gid);
std::vector<std::string> query_goal(State &state, int gid, int low, int high);
std::vector<std::string> rank_goals(State &state, int limit);

#endif
