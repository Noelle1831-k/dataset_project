#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {

struct ShapeDef {
    const char *name;
    int count;
    int x[4];
    int y[4];
};

const ShapeDef SHAPES[5] = {
    {"SQ", 4, {0, 1, 0, 1}, {0, 0, 1, 1}},
    {"LN", 3, {0, 1, 2, 0}, {0, 0, 0, 0}},
    {"L", 4, {0, 0, 0, 1}, {0, 1, 2, 2}},
    {"T", 4, {0, 1, 2, 1}, {0, 0, 0, 1}},
    {"Z", 4, {0, 1, 1, 2}, {0, 0, 1, 1}}
};

const ShapeDef *shape_def(const string &shape) {
    for (int i = 0; i < 5; ++i) {
        if (shape == SHAPES[i].name) {
            return &SHAPES[i];
        }
    }
    return &SHAPES[0];
}

}

Piece::Piece() : size(1), x(-1), y(-1), rot(0), placed(false) {
}

Action::Action() : kind(0) {
}

AppState::AppState() : initialized(false), width(0), height(0) {
}

Hint::Hint() : found(false), x(0), y(0), rot(0), count(0) {
}

void AppState::reset(int new_width, int new_height) {
    initialized = true;
    width = new_width;
    height = new_height;
    board.assign(static_cast<size_t>(width * height), 0);
    pieces.clear();
    history.clear();
}

Piece make_piece(const string &id, const string &shape, int size) {
    Piece piece;
    piece.id = id;
    piece.shape = shape;
    piece.size = size;
    return piece;
}

int cell_count(const Piece &piece) {
    return shape_def(piece.shape)->count * piece.size * piece.size;
}

vector<pair<int, int> > rotated_shape(const string &shape, int rot) {
    const ShapeDef *def = shape_def(shape);
    vector<pair<int, int> > points;
    for (int i = 0; i < def->count; ++i) {
        points.push_back(make_pair(def->x[i], def->y[i]));
    }
    for (int turn = 0; turn < rot % 4; ++turn) {
        for (size_t i = 0; i < points.size(); ++i) {
            int px = points[i].first;
            int py = points[i].second;
            points[i] = make_pair(py, -px);
        }
    }
    int min_x = points[0].first;
    int min_y = points[0].second;
    for (size_t i = 1; i < points.size(); ++i) {
        min_x = min(min_x, points[i].first);
        min_y = min(min_y, points[i].second);
    }
    for (size_t i = 0; i < points.size(); ++i) {
        points[i].first -= min_x;
        points[i].second -= min_y;
    }
    return points;
}

vector<pair<int, int> > piece_cells(const Piece &piece, int x, int y, int rot) {
    vector<pair<int, int> > base = rotated_shape(piece.shape, rot);
    vector<pair<int, int> > cells;
    for (size_t i = 0; i < base.size(); ++i) {
        for (int dy = 0; dy < piece.size; ++dy) {
            for (int dx = 0; dx < piece.size; ++dx) {
                int cx = x + base[i].first * piece.size + dx;
                int cy = y + base[i].second * piece.size + dy;
                cells.push_back(make_pair(cx, cy));
            }
        }
    }
    return cells;
}

int find_index(const AppState &state, const string &id) {
    for (size_t i = 0; i < state.pieces.size(); ++i) {
        if (state.pieces[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Piece *find_piece(AppState &state, const string &id) {
    int index = find_index(state, id);
    if (index < 0) {
        return nullptr;
    }
    return &state.pieces[static_cast<size_t>(index)];
}

unsigned char board_get(const AppState &state, int x, int y) {
    return state.board[static_cast<size_t>(y * state.width + x)];
}

void board_set(AppState &state, int x, int y, unsigned char value) {
    state.board[static_cast<size_t>(y * state.width + x)] = value;
}

int clear_piece(AppState &state, const Piece &piece) {
    if (!piece.placed) {
        return 0;
    }
    vector<pair<int, int> > cells = piece_cells(piece, piece.x, piece.y, piece.rot);
    for (size_t i = 0; i < cells.size(); ++i) {
        board_set(state, cells[i].first, cells[i].second, 0);
    }
    return static_cast<int>(cells.size());
}

int mark_piece(AppState &state, const Piece &piece) {
    vector<pair<int, int> > cells = piece_cells(piece, piece.x, piece.y, piece.rot);
    for (size_t i = 0; i < cells.size(); ++i) {
        board_set(state, cells[i].first, cells[i].second, 1);
    }
    return static_cast<int>(cells.size());
}

bool cells_fit(const AppState &state, const vector<pair<int, int> > &cells) {
    for (size_t i = 0; i < cells.size(); ++i) {
        int x = cells[i].first;
        int y = cells[i].second;
        if (x < 0 || y < 0 || x >= state.width || y >= state.height) {
            return false;
        }
        if (board_get(state, x, y) != 0) {
            return false;
        }
    }
    return true;
}

void reset_state(AppState &state, int width, int height) {
    state.reset(width, height);
}
