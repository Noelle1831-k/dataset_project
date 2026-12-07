#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

struct Player {
    std::string name;
    int total = 0;
    int plays = 0;
    int best = 0;
    int last = 0;
};

enum ActionKind {
    ACTION_SCORE,
    ACTION_RULE
};

struct Action {
    ActionKind kind = ACTION_SCORE;
    int index = 0;
    int prev_total = 0;
    int prev_plays = 0;
    int prev_best = 0;
    int prev_last = 0;
    bool prev_enabled = false;
    int prev_threshold = 0;
    int prev_bonus = 0;
    int prev_turn = 0;
};

struct State {
    std::string game;
    std::vector<Player> players;
    bool initialized = false;
    bool rule_enabled = false;
    int threshold = 0;
    int bonus = 0;
    int turn = 0;
    std::vector<Action> history;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int low, int high, int &out);
bool valid_name(const std::string &token, int limit);
}

namespace store {
int find_player(const State &state, const std::string &name);
int total_score(const State &state);
void reset_state(State &state, const std::string &game,
                 const std::vector<std::string> &names);
}

namespace history {
Action score_action(int index, const Player &player, int turn);
Action rule_action(const State &state);
void push_action(State &state, const Action &action);
int undo_actions(State &state, int count);
}

namespace mutations {
std::string init_game(State &state, const std::string &game,
                      const std::vector<std::string> &names);
std::string score_player(State &state, const std::string &name, int raw);
std::string set_rule(State &state, int threshold, int bonus);
std::string clear_rule(State &state);
}

namespace ranking {
std::vector<int> ranked_indices(const State &state);
int rank_of(const State &state, int index);
int leader_index(const State &state);
std::vector<int> top_indices(const State &state, int limit);
}

namespace query {
std::string query_player(const State &state, const std::string &name);
std::vector<std::string> leaderboard_lines(const State &state, int limit);
}

namespace analytics {
int trunc_div(int numerator, int denominator);
int lower_median(std::vector<int> values);
std::string stats_line(const State &state);
}

#endif
