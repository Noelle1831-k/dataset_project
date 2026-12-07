#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <exception>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

class ParseError : public std::exception {
public:
    std::string code;
    explicit ParseError(const std::string &value) : code(value) {}
    const char *what() const noexcept override { return code.c_str(); }
};

struct Piece {
    int id;
    char kind;
    int size;
    int rot;
    bool placed;
    int x;
    int y;
    Piece();
    Piece(int id_value, char kind_value, int size_value, int rot_value,
          bool placed_value, int x_value, int y_value);
    Piece clone() const;
};

struct Snapshot {
    std::string action;
    std::map<int, Piece> pieces;
    Snapshot(const std::string &action_value,
             const std::map<int, Piece> &pieces_value);
};

struct Game {
    bool initialized;
    int width;
    int height;
    std::vector<std::vector<bool> > target;
    std::map<int, Piece> pieces;
    std::vector<Snapshot> undo_stack;
    Game();
    void reset(int width_value, int height_value, const std::string &mask);
};

struct InitArgs {
    int width;
    int height;
    std::string mask;
};

struct AddArgs {
    int id;
    char kind;
    int size;
};

struct PlaceArgs {
    int id;
    int x;
    int y;
};

struct CoverageCounts {
    int target;
    int covered;
    int off;
    int placed;
    int area;
};

struct RankEntry {
    int id;
    int score;
    int hit;
    int off;
};

struct Stats {
    int target;
    int covered;
    int off;
    int area;
    int placed;
    int completion_bps;
    int score;
};

std::vector<std::string> tokenize(const std::string &line);
void exact_count(const std::vector<std::string> &args, std::size_t count);
int parse_int(const std::string &token, int low, int high);
InitArgs parse_init(const std::vector<std::string> &args);
AddArgs parse_add(const std::vector<std::string> &args);
PlaceArgs parse_place(const std::vector<std::string> &args);
int parse_rotate(const std::vector<std::string> &args);
int parse_remove(const std::vector<std::string> &args);
int parse_undo(const std::vector<std::string> &args);
void parse_empty(const std::vector<std::string> &args);

std::vector<std::pair<int, int> > shape_cells(char kind, int size, int rot);
std::vector<std::pair<int, int> > piece_cells(const Piece &piece);
bool in_board(const Game &game, int x, int y);
std::map<int, int> occupied_map(const Game &game, int ignore_id);
std::vector<Piece> sorted_pieces(const Game &game);
std::string validate_placement(const Game &game, const Piece &piece,
                               int x, int y, int rot);
int target_hit_count(const Game &game,
                     const std::vector<std::pair<int, int> > &cells);
std::map<int, Piece> clone_piece_map(const std::map<int, Piece> &pieces);

void record_snapshot(Game &game, const std::string &action);
int history_size(const Game &game);
std::string last_action(const Game &game);
std::string undo_count(Game &game, int count);
void clear_history(Game &game);

std::string add_piece(Game &game, int id, char kind, int size);
std::string place_piece(Game &game, int id, int x, int y);
std::string rotate_piece(Game &game, int id);
std::string remove_piece(Game &game, int id);
int placed_count(const Game &game);

std::vector<const Piece *> filtered_pieces(const Game &game, char kind,
                                           int placed_filter);
int piece_hits(const Game &game, const Piece &piece);
int target_total(const Game &game);
CoverageCounts coverage_counts(const Game &game);
std::vector<std::string> board_rows(const Game &game);
std::string format_piece(const Game &game, const Piece &piece);
std::vector<std::string> state_lines(const Game &game);

RankEntry contribution(const Game &game, const Piece &piece);
std::vector<RankEntry> rank_pieces(const Game &game, std::size_t limit);
const RankEntry *winner(const Game &game, RankEntry &storage);

Stats compute_stats(const Game &game);
std::vector<std::string> stats_lines(const Game &game);
std::string completion_label(const Game &game);

std::vector<std::string> execute(Game &game, const std::string &raw_line);

#endif
