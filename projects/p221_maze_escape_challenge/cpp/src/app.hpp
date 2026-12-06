#ifndef MAZE_APP_HPP
#define MAZE_APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

const int LEVEL_COUNT = 5;
const int HISTORY_CAPACITY = 2048;
const int MAX_RANK = 100;

struct Run {
    int run_id;
    int level;
    int ticks;
    int moves;
    Run();
    Run(int id, int lvl, int tick_count, int move_count);
};

struct Maze {
    int level;
    int rows;
    int cols;
    std::vector<std::string> grid;
    std::pair<int, int> start;
    std::pair<int, int> exit_cell;
    explicit Maze(int lvl = 1);
    void carve();
};

struct Snapshot {
    int level;
    int row;
    int col;
    int ticks;
    int moves;
    bool completed;
    bool active;
    std::size_t runs;
};

struct Game {
    std::vector<Maze> levels;
    int level;
    int row;
    int col;
    int ticks;
    int moves;
    bool completed;
    bool active;
    std::vector<Run> runs;
    std::vector<Snapshot> history;
    Game();
    const Maze *maze() const;
    char cell_char(int query_row, int query_col) const;
};

std::vector<std::string> split_line(const std::string &line);
bool parse_integer(const std::string &token, long long &value);
bool parse_command(const std::vector<std::string> &tokens, std::string &name,
                   std::vector<std::string> &args, std::string &error);
bool parse_level(const std::string &token, int &level);
bool parse_direction(const std::string &token, std::string &direction);
bool parse_positive(const std::string &token, int maximum, int &value);

Snapshot make_snapshot(const Game &game);
void restore_snapshot(Game &game, const Snapshot &saved);
void history_push(Game &game);
int history_depth(const Game &game);
bool history_undo(Game &game);
void history_clear(Game &game);

std::string start_level(Game &game, const std::string &token);
std::string move_player(Game &game, const std::string &token);

std::string state_line(const Game &game);
std::vector<std::string> map_region(Game &game, const std::vector<std::string> &args);

std::vector<Run> ordered_runs(const std::vector<Run> &runs);
std::vector<std::string> rank_lines(const Game &game, const std::string &token);

std::string stats_line(const Game &game);

#endif
