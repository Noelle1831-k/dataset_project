#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

struct Action {
    char kind;
    int x;
    int y;
    char direction;
    int moves;
    int won;
};

struct State {
    bool active;
    int width;
    int height;
    int start_x;
    int start_y;
    int goal_x;
    int goal_y;
    int pos_x;
    int pos_y;
    std::vector<std::vector<bool>> walls;
    std::vector<std::vector<char>> arrows;
    int arrow_count;
    int wall_count;
    int moves;
    bool won;
    std::vector<Action> history;
    int commands;
    int valid;
    int errors;
    int levels;
    int places;
    int rotates;
    int steps;
    int undos;
    int wins;

    State();
    void reset(int w, int h, int sx, int sy, int gx, int gy,
               const std::vector<std::pair<int, int>> &wall_pairs);
    bool in_bounds(int x, int y) const;
    bool wall_at(int x, int y) const;
    char arrow_at(int x, int y) const;
    void set_arrow(int x, int y, char direction);
    bool is_goal(int x, int y) const;
    bool coord_inside(int x, int y) const;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &token, long long &value);
char parse_dir(const std::string &token);
bool in_bounds(int width, int height, int x, int y);
char rotate_dir(char direction);

std::string do_init(State &state, const std::vector<std::string> &args);
std::string do_place(State &state, const std::vector<std::string> &args);
std::string do_rotate(State &state, const std::vector<std::string> &args);
std::string do_step(State &state, const std::vector<std::string> &args);

void history_push(State &state, const Action &action);
void history_clear(State &state);
char history_undo(State &state);

void arrow_target(int x, int y, char direction, int &nx, int &ny);
void trace_chain(const State &state, int &reachable, int &path_length);

std::vector<std::tuple<char, int, int>> ranked_moves(const State &state, int x, int y);
int optimal_distance(const State &state);

int score_state(const State &state, int optimal);
std::string eval_line(const State &state);
std::string stats_line(const State &state);

std::string undo_line(State &state);
std::string dispatch(State &state, const std::string &command,
                     const std::vector<std::string> &args, bool &stop);

#endif
