#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int ID_MAX_LEN = 12;
const int SPORT_MAX_LEN = 8;
const int CLOCK_MAX = 1440;
const int SKILL_LOW = 1;
const int SKILL_HIGH = 10;
const int MAX_PLAYERS = 200;
const int MAX_SESSIONS = 400;
const int HISTORY_LIMIT = 600;
const int FIND_MIN = 1;
const int FIND_MAX = 10;
const int INT_CAP = 100000000;

struct Player {
    std::string pid;
    std::string sport;
    int skill;
    int start;
    int end;
    int games;

    Player(const std::string &pid_value, const std::string &sport_value,
           int skill_value, int start_value, int end_value);
    int overlap(const Player &other) const;
    bool covers(int start_value, int end_value) const;
};

struct Session {
    int sid;
    std::string first;
    std::string second;
    int start;
    int end;

    Session(int sid_value, const std::string &first_value,
            const std::string &second_value, int start_value, int end_value);
    int duration() const;
    bool touches(const std::string &pid) const;
    bool clashes(int start_value, int end_value) const;
};

struct Store {
    std::vector<Player> players;
    std::vector<Session> sessions;
    int next_sid;

    Store();
    Player *find(const std::string &pid);
    int open_slot() const;
    Player *add_player(const std::string &pid, const std::string &sport,
                       int skill, int start, int end);
    int remove_player(const std::string &pid);
    int add_session(const std::string &first, const std::string &second,
                    int start, int end);
    int remove_session(int sid);
};

struct Entry {
    std::string kind;
    std::string pid;
    std::string other;
    std::string field;
    int old_int;
    std::string old_str;
    int old_start;
    int old_end;
    int sid;

    explicit Entry(const std::string &kind_value);
};

struct History {
    std::vector<Entry> entries;

    History();
    void push(const Entry &entry);
    std::string undo(Store &store);
};

struct WindowCheck {
    bool ok;
    int start;
    int end;
    std::string error;
};

struct Row {
    std::string pid;
    int overlap;
    int gap;
    int score;
};

std::vector<std::string> split_tokens(const std::string &line);
bool is_blank(const std::string &line);
bool is_comment(const std::string &line);
bool parse_int(const std::string &text, int &out);
bool in_range(int value, int low, int high);
bool valid_id(const std::string &text);
bool valid_sport(const std::string &text);
std::string normalize_sport(const std::string &text);

WindowCheck window_from(const std::vector<std::string> &tokens, int at);
std::string apply_add(Store &store, History &history,
                      const std::vector<std::string> &tokens);
std::string apply_update(Store &store, History &history,
                         const std::vector<std::string> &tokens);
std::string apply_delete(Store &store, History &history,
                         const std::vector<std::string> &tokens);
std::string apply_book(Store &store, History &history,
                       const std::vector<std::string> &tokens);

int overlap_of(const Player &first, const Player &second);
int skill_gap(const Player &first, const Player &second);
std::vector<Row> build_candidates(const Store &store, const Player &target);
int compatible_pair_count(const Store &store);
int players_with_games(const Store &store);

int score_of(int overlap, int gap);
bool row_before(const Row &first, const Row &second);
std::vector<Row> sort_rows(std::vector<Row> rows);
std::vector<Row> take_top(std::vector<Row> rows, int limit);

int skill_mean(const std::vector<Player> &players);
int skill_median(const std::vector<Player> &players);
std::string top_sport(const std::vector<Player> &players, int &count);
int session_minutes(const Store &store);
std::vector<std::string> stats_lines(const Store &store);
std::string find_lines(const std::vector<Row> &rows);

std::string run_find(Store &store, const std::vector<std::string> &tokens);
bool dispatch(Store &store, History &history,
              const std::vector<std::string> &tokens, std::string &reply);

#endif
