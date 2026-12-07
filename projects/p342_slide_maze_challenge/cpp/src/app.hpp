#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

struct Snapshot {
    std::vector<std::string> grid;
    int px;
    int py;
    std::string status;
    int moves;
    int score;
    int stars;
    int traps;
};

struct Level {
    std::string id;
    int rows;
    int cols;
    std::vector<std::string> grid;
    int px;
    int py;
    std::string status;
    int moves;
    int score;
    int stars;
    int traps;
    std::vector<Snapshot> history;
};

struct Store {
    std::vector<Level> levels;
};

std::vector<std::string> split_ws(const std::string &line);
int parse_int(const std::string &token, int low, int high);
bool valid_id(const std::string &token);
char parse_dir(const std::string &token);

Level *store_find(Store &store, const std::string &ident);
int store_add(Store &store, const std::string &ident, int rows, int cols,
              const std::vector<std::string> &cells);
bool store_delete(Store &store, const std::string &ident);
int store_count(const Store &store);

void push_history(Level &level);
bool undo_level(Level &level);
void apply_move(Level &level, char direction, int steps);

std::string state_line(const Level &level);
int count_cells(const Level &level, char wanted);

bool rank_cmp(const Level *left, const Level *right);
std::vector<Level *> ordered_levels(Store &store);
std::vector<std::string> rank_lines(Store &store, int top_k);

int trunc_div(int value, int divisor);
std::string stats_line(Store &store);

#endif
