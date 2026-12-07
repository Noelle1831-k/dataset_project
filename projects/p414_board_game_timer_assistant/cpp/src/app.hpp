#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cerrno>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

struct Player {
    std::string name;
    long long remaining;
    long long used;
    int turns;
};

struct PlayerSnapshot {
    std::string name;
    long long remaining;
    long long used;
    int turns;
};

struct Snapshot {
    bool initialized;
    int count;
    long long base_ms;
    long long inc_ms;
    long long alert_ms;
    int active;
    bool paused;
    long long alerts;
    std::vector<PlayerSnapshot> players;
};

struct GameState {
    bool initialized;
    int count;
    long long base_ms;
    long long inc_ms;
    long long alert_ms;
    int active;
    bool paused;
    long long alerts;
    std::vector<Player> players;

    GameState();
    void reset(int player_count, long long base, long long increment, long long alert);
    Player &active_player();
    const Player &active_player() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &data);
};

struct HistoryEntry {
    std::string label;
    Snapshot snapshot;
};

class History {
public:
    History();
    void clear();
    int depth() const;
    void push(const std::string &label, const Snapshot &snapshot);
    bool undo(GameState &state, std::string &label);

private:
    std::vector<HistoryEntry> stack;
    int limit;
};

struct ParsedCommand {
    bool valid;
    std::string command;
    std::vector<std::string> args;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, long long &value);
bool in_range(long long value, long long low, long long high);
bool valid_player_id(long long value, int count);
bool valid_name(const std::string &text);
ParsedCommand parse_command(const std::string &line);

std::string do_init(GameState &state, History &history, const std::vector<std::string> &args);
std::string do_name(GameState &state, History &history, const std::vector<std::string> &args);
std::string do_tick(GameState &state, History &history, const std::vector<std::string> &args);
std::string do_pause(GameState &state, History &history, const std::vector<std::string> &args);
std::string do_resume(GameState &state, History &history, const std::vector<std::string> &args);
std::string do_next(GameState &state, History &history, const std::vector<std::string> &args);
std::string do_undo(GameState &state, History &history, const std::vector<std::string> &args);

const Player *player_at(const GameState &state, int player_id);
std::string format_status(const GameState &state, const History &history);

struct RankRow {
    int index;
    long long remaining;
    long long used;
    int turns;
};

std::vector<RankRow> ranked_players(const GameState &state);
std::string format_rank(const GameState &state);
int best_player(const GameState &state);

long long median_remaining(const GameState &state);
std::string format_stats(const GameState &state);

#endif
