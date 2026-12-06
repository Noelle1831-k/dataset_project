#ifndef TEAMBUILDERX_APP_HPP
#define TEAMBUILDERX_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

const int MAX_TEAMS = 256;
const int MAX_PLAYERS = 2048;
const int MAX_ROSTER = 12;
const int MAX_HISTORY = 1024;
const std::size_t MAX_ID_LEN = 31;
const std::size_t MAX_NAME_LEN = 47;
const std::size_t MAX_SPORT_LEN = 23;

struct Team {
    std::string id;
    std::string name;
    std::string sport;
    long long budget = 0;
    int wins = 0;
    int draws = 0;
    int losses = 0;
    int gf = 0;
    int ga = 0;
    int player_count = 0;
};

struct Player {
    std::string id;
    std::string name;
    std::string team_id;
    std::string position;
    long long salary = 0;
    int rating = 0;
    int training = 0;
    int apps = 0;
    bool active = true;
};

struct State {
    std::vector<Team> teams;
    std::vector<Player> players;
};

struct Action {
    int kind = 0;
    std::string team_a_id;
    std::string team_b_id;
    std::string player_id;
    Team team_a;
    Team team_b;
    Player player;
};

struct History {
    std::vector<Action> actions;
};

struct RankRow {
    int position = 0;
    const Team *team = nullptr;
    int points = 0;
    long long power = 0;
};

struct TeamStats {
    int players = 0;
    long long payroll = 0;
    int average = 0;
    int median = 0;
    int maximum = 0;
    long long goals_for = 0;
    long long goals_against = 0;
    int win_bp = 0;
    long long power = 0;
    int points = 0;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &token, long long &value);
bool valid_token(const std::string &value, std::size_t limit);
bool valid_id(const std::string &value);
bool valid_name(const std::string &value);
bool valid_sport(const std::string &value);
bool valid_position(const std::string &value);
int position_bonus(const std::string &value);

State create_state();
Team *find_team(State &state, const std::string &team_id);
Player *find_player(State &state, const std::string &player_id);
Player *find_player_any(State &state, const std::string &player_id);
std::vector<Player *> active_roster(State &state, const Team &team);
long long team_power(State &state, const Team &team);
int team_points(const Team &team);
Team new_team(const std::string &id, const std::string &name,
              const std::string &sport, long long budget);
Player new_player(const std::string &id, const std::string &name,
                  const std::string &team_id, const std::string &position,
                  long long salary, int rating);
bool remove_team(State &state, const std::string &team_id);

std::string cmd_init(State &state, History &history,
                     const std::vector<std::string> &args);
std::string cmd_sign(State &state, History &history,
                     const std::vector<std::string> &args);
std::string cmd_train(State &state, History &history,
                      const std::vector<std::string> &args);
std::string cmd_release(State &state, History &history,
                        const std::vector<std::string> &args);
std::string cmd_match(State &state, History &history,
                      const std::vector<std::string> &args);

History create_history();
void record_action(History &history, const Action &action);
void restore_team(State &state, const Team &snapshot);
void restore_player(State &state, const Player &snapshot, bool active);
bool undo_one(State &state, History &history);
std::string cmd_undo(State &state, History &history,
                     const std::string &raw_steps);

std::vector<RankRow> ranking_rows(State &state, const std::string &sport,
                                  int limit);

TeamStats team_stats(State &state, const Team &team);

std::string cmd_query(State &state, const std::vector<std::string> &args);
std::string team_line(State &state, const Team &team);
std::string player_line(const Player &player);

#endif
