#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Player {
    std::string pid;
    int coins;
    int wood;
    int stone;
    int vp;
    Player();
};

struct UndoEntry {
    std::string kind;
    std::string pid;
    int coins;
    int wood;
    int stone;
    int vp;
};

struct Game {
    bool ready;
    std::vector<Player> players;
    std::vector<UndoEntry> history;
    long long moves;
    long long undos;
    long long sets;
    int action_counts[4];
    Game();
    void reset();
    void begin(int count);
    Player *find(const std::string &pid);
    void record(const UndoEntry &entry);
    std::size_t player_count() const;
};

struct Plan {
    std::string action;
    int amount;
    int delta;
};

typedef std::vector<std::string> (*Handler)(Game &, const std::vector<std::string> &);

int score_of(const Player &player);
const char *action_name(int index);
bool is_field(const std::string &name);
bool player_field(const Player &player, const std::string &field, int &out);
bool is_action(const std::string &name);
int action_index(const std::string &name);

std::vector<std::string> split_line(const std::string &line);
bool is_digit_text(const std::string &text);
bool parse_int(const std::string &token, int low, int high, int &out);
bool parse_pid(const std::string &token, std::string &out);
std::string upper_token(const std::string &token);
std::string lower_token(const std::string &token);
bool arity(const std::vector<std::string> &tokens, std::size_t expected);

std::vector<std::string> cmd_init(Game &game, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_set(Game &game, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_move(Game &game, const std::vector<std::string> &tokens);
int affordable(const Player &player, const std::string &action);
bool can_pay(const Player &player, const std::string &action, int amount);
void apply_action(Player &player, const std::string &action, int amount);

std::size_t history_depth(const Game &game);
bool replay_one(Game &game, UndoEntry &out);
std::vector<std::string> cmd_undo(Game &game, const std::vector<std::string> &tokens);
void stack_kind_count(const Game &game, int &set_count, int &move_count);

int numeric_key(const Player &player);
bool compare_int(int left, const std::string &op, int right);
std::vector<std::pair<std::string, int> > select_players(
    const Game &game, const std::string &field, const std::string &op, int value);
std::vector<std::string> cmd_query(Game &game, const std::vector<std::string> &tokens);

bool rank_less(const Player &left, const Player &right);
std::vector<const Player *> ranked_players(const Game &game);
std::vector<std::string> cmd_state(Game &game, const std::vector<std::string> &tokens);

int project_delta(const std::string &action, int amount);
Plan best_plan(const Player &player, int cap);
int median_value(const std::vector<int> &values);
std::vector<std::string> cmd_eval(Game &game, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_stats(Game &game, const std::vector<std::string> &tokens);

#endif
