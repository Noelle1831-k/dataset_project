#ifndef APP_HPP
#define APP_HPP

#include <iostream>
#include <string>
#include <vector>

struct Player {
    int pid;
    std::string name;
    int skill;
    int form;
    int exp;
    std::string strategy;
    int games;
    int residual;
    int actual_sum;
};

struct Store {
    int capacity;
    bool initialized;
    std::vector<Player> players;
};

struct HistoryEntry {
    std::string kind;
    int pid;
    Player snap;
    bool has_snap;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct MutationResult {
    bool ok;
    std::string code;
    Player player;
};

struct RecordResult {
    bool ok;
    std::string code;
    int games;
    int bias;
    int score;
};

struct UndoResult {
    bool ok;
    std::string kind;
    int pid;
};

struct Scored {
    Player player;
    int score;
};

struct DispatchResult {
    std::vector<std::string> lines;
    bool stop;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &text, int low, int high, int &out);
bool parse_id(const std::string &text, int &out);
bool parse_name(const std::string &text, std::string &out);
int trunc_div(int num, int den);
int clamp_int(int value, int low, int high);
int game_base(const std::string &gtype);
int strategy_bonus(const std::string &strategy);
bool is_game_type(const std::string &value);
bool is_strategy(const std::string &value);

Player make_player(int pid, const std::string &name, int skill, int form,
                   int exp, const std::string &strategy);
Store new_store();
void reset_store(Store &store, int capacity);
int find_index(const Store &store, int pid);
Player *find_player(Store &store, int pid);
bool has_player(const Store &store, int pid);
bool ensure_capacity(const Store &store);
Player snapshot_player(const Player &player);
void restore_player(Store &store, int index, const Player &snapshot);
bool remove_player(Store &store, int pid);
int total_games(const Store &store);
int total_actual(const Store &store);
int player_count(const Store &store);

bool valid_profile(int skill, int form, int exp, const std::string &strategy);
MutationResult add_player(Store &store, int pid, const std::string &name,
                          int skill, int form, int exp, const std::string &strategy);
RecordResult record_result(Store &store, int pid, const std::string &gtype,
                           int actual);
bool duplicate_selection(const std::vector<int> &ids);

History new_history();
void clear_history(History &history);
void push_add(History &history, int pid);
void push_record(History &history, int pid, const Player &snapshot);
int history_depth(const History &history);
HistoryEntry *peek_entry(History &history);
bool drop_entry(History &history);
UndoResult perform_undo(Store &store, History &history);

bool matches_skill(const Player &player, int low, int high);
void sort_by_pid(std::vector<Player> &players);
std::vector<Player> filter_by_skill(const Store &store, int low, int high);
std::vector<Player> find_players(const Store &store, int low, int high);
std::string format_player_line(const Player &player);
std::vector<std::string> render_matches(const std::vector<Player> &players);

int weighted_value(const Player &player);
int bias_of(const Player &player);
int predict_score(const Player &player, const std::string &gtype, int count);
bool rank_less(const Scored &left, const Scored &right);
std::vector<Scored> rank_players(const std::vector<Player> &players,
                                 const std::string &gtype, int count);
std::vector<std::string> render_ranking(const std::vector<Scored> &scored,
                                        const std::string &gtype);
int best_player(const Store &store, const std::string &gtype);

std::vector<int> skill_values(const Store &store);
int average_skill(const Store &store);
int median_skill(const Store &store);
int average_actual(const Store &store);
int outlier_player(const Store &store);
int predicted_total(const Store &store, const std::string &gtype);
int normalized_average(const Store &store);
std::string stats_line(const Store &store);

DispatchResult dispatch_command(const std::vector<std::string> &tokens,
                                Store &store, History &history);
int run(std::istream &stream);

#endif
