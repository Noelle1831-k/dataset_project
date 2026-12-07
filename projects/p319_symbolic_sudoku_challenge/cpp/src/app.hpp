#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

const int SIZE = 9;
const int CELLS = 81;
const int MAX_HISTORY = 20000;

inline const std::string E_OK = "OK";
inline const std::string E_NO_INIT = "NO_INIT";
inline const std::string E_BAD_ARGS = "BAD_ARGS";
inline const std::string E_RANGE = "RANGE";
inline const std::string E_GIVEN = "GIVEN";
inline const std::string E_CONFLICT = "CONFLICT";
inline const std::string E_EMPTY = "EMPTY";
inline const std::string E_COMPLETE = "COMPLETE";
inline const std::string E_NO_SOLUTION = "NO_SOLUTION";

struct Move {
    int idx;
    int previous;
    int current;
    std::string kind;
};

struct Board {
    std::vector<int> cells;
    std::vector<char> givens;
    bool ready;
    int givens_count;
    int moves;
    int invalid;
    int hints;
    int undos;
    std::vector<Move> history;
};

struct MutationResult {
    std::string code;
    int previous;
};

struct RankedCell {
    int count;
    int idx;
    std::vector<int> values;
};

struct Hint {
    int row;
    int col;
    int symbol;
};

bool parse_integer(const std::string &token, int &out);
bool parse_bounded(const std::string &token, int low, int high, int &out);
bool parse_coord(const std::string &token, int &out);
bool parse_symbol(const std::string &token, int &out);
std::vector<std::string> tokenize(const std::string &line);
std::string command_name(const std::vector<std::string> &tokens);

Board new_board(void);
void reset_board(Board &board);
int index_of(int row, int col);
int count_conflicts(const std::vector<int> &cells);
std::string load_puzzle(Board &board, const std::string &text);
int filled_count(const Board &board);

std::vector<int> candidate_values(const std::vector<int> &cells, int idx);
bool has_conflict(const std::vector<int> &cells, int idx, int symbol);
int candidate_total(const Board &board);
std::string check_status(const Board &board);
bool is_complete(const Board &board);

void note_invalid(Board &board);
MutationResult set_cell(Board &board, int row, int col, int symbol);
MutationResult clear_cell(Board &board, int row, int col);
MutationResult place_hint(Board &board, int row, int col, int symbol);

void clear_history(Board &board);
void record_move(Board &board, int row, int col, int previous, int current,
                 const std::string &kind);
int undo_moves(Board &board, int count);

std::vector<RankedCell> ranked_empties(const std::vector<int> &cells);

bool solve_cells(const std::vector<int> &cells, std::vector<int> &solved);
bool best_hint(const Board &board, Hint &hint);

int compute_score(const Board &board);
std::string stats_line(const Board &board);

#endif
