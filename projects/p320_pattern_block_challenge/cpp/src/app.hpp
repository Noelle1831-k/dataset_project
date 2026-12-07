#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

const int MAX_DIM = 40;
const int MAX_PIECES = 512;
const int INT_LIMIT = 1000000000;

enum ActionKind {
    ACTION_ADD = 1,
    ACTION_PLACE = 2,
    ACTION_REMOVE = 3
};

struct Piece {
    std::string id;
    std::string shape;
    int size;
    int x;
    int y;
    int rot;
    bool placed;
    Piece();
};

struct Action {
    int kind;
    Piece before;
    Action();
};

struct AppState {
    bool initialized;
    int width;
    int height;
    std::vector<unsigned char> board;
    std::vector<Piece> pieces;
    std::vector<Action> history;
    AppState();
    void reset(int new_width, int new_height);
};

struct Hint {
    bool found;
    Piece piece;
    int x;
    int y;
    int rot;
    int count;
    Hint();
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &value);
bool valid_id(const std::string &token);
bool valid_shape(const std::string &token);
std::string command_error(const std::string &code);

Piece make_piece(const std::string &id, const std::string &shape, int size);
int cell_count(const Piece &piece);
std::vector<std::pair<int, int> > rotated_shape(const std::string &shape, int rot);
std::vector<std::pair<int, int> > piece_cells(const Piece &piece, int x, int y, int rot);
int find_index(const AppState &state, const std::string &id);
Piece *find_piece(AppState &state, const std::string &id);
unsigned char board_get(const AppState &state, int x, int y);
void board_set(AppState &state, int x, int y, unsigned char value);
int clear_piece(AppState &state, const Piece &piece);
int mark_piece(AppState &state, const Piece &piece);
bool cells_fit(const AppState &state, const std::vector<std::pair<int, int> > &cells);
void reset_state(AppState &state, int width, int height);

std::string handle_add(AppState &state, const std::string &id, const std::string &shape, int size);
std::string handle_place(AppState &state, const std::string &id, int x, int y, int rot);
std::string handle_remove(AppState &state, const std::string &id);

void record_action(AppState &state, int kind, const Piece &before);
bool undo_one(AppState &state);
int undo_many(AppState &state, int count);

std::vector<std::string> query_board(const AppState &state);
std::vector<std::string> query_piece(const AppState &state, const std::string &id);
std::vector<std::string> query_free(const AppState &state);
std::vector<std::string> query_top(const AppState &state, int limit);
std::vector<std::string> query_hint(const AppState &state);

std::vector<Piece> top_placed(const AppState &state);
Hint find_hint(const AppState &state);

int board_covered(const AppState &state);
int median_cells(const std::vector<Piece> &pieces);
std::string stats_line(const AppState &state);
