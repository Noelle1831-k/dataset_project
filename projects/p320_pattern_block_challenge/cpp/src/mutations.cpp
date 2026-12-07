#include "app.hpp"

#include <string>

using namespace std;

string handle_add(AppState &state, const string &id, const string &shape, int size) {
    if (!state.initialized) {
        return command_error("STATE");
    }
    if (!valid_id(id)) {
        return command_error("ID");
    }
    if (!valid_shape(shape)) {
        return command_error("SHAPE");
    }
    if (size < 1 || size > 5) {
        return command_error("RANGE");
    }
    if (find_index(state, id) >= 0) {
        return command_error("EXISTS");
    }
    if (static_cast<int>(state.pieces.size()) >= MAX_PIECES) {
        return command_error("CAP");
    }
    Piece piece = make_piece(id, shape, size);
    record_action(state, ACTION_ADD, piece);
    state.pieces.push_back(piece);
    return "OK ADD " + id;
}

string handle_place(AppState &state, const string &id, int x, int y, int rot) {
    if (!state.initialized) {
        return command_error("STATE");
    }
    Piece *piece = find_piece(state, id);
    if (piece == nullptr) {
        return command_error("NOT_FOUND");
    }
    if (rot < 0 || rot > 3) {
        return command_error("RANGE");
    }
    Piece before = *piece;
    int old_x = piece->x;
    int old_y = piece->y;
    int old_rot = piece->rot;
    bool old_placed = piece->placed;
    if (old_placed) {
        clear_piece(state, *piece);
    }
    vector<pair<int, int> > cells = piece_cells(*piece, x, y, rot);
    bool inside = true;
    for (size_t i = 0; i < cells.size(); ++i) {
        if (cells[i].first < 0 || cells[i].second < 0 ||
            cells[i].first >= state.width || cells[i].second >= state.height) {
            inside = false;
            break;
        }
    }
    if (!inside) {
        piece->x = old_x;
        piece->y = old_y;
        piece->rot = old_rot;
        piece->placed = old_placed;
        if (old_placed) {
            mark_piece(state, *piece);
        }
        return command_error("BOUNDS");
    }
    if (!cells_fit(state, cells)) {
        piece->x = old_x;
        piece->y = old_y;
        piece->rot = old_rot;
        piece->placed = old_placed;
        if (old_placed) {
            mark_piece(state, *piece);
        }
        return command_error("OVERLAP");
    }
    piece->x = x;
    piece->y = y;
    piece->rot = rot;
    piece->placed = true;
    record_action(state, ACTION_PLACE, before);
    mark_piece(state, *piece);
    return "OK PLACE " + id + " " + to_string(x) + " " + to_string(y) + " " +
           to_string(rot) + " " + to_string(cells.size());
}

string handle_remove(AppState &state, const string &id) {
    if (!state.initialized) {
        return command_error("STATE");
    }
    int index = find_index(state, id);
    if (index < 0) {
        return command_error("NOT_FOUND");
    }
    Piece before = state.pieces[static_cast<size_t>(index)];
    clear_piece(state, before);
    record_action(state, ACTION_REMOVE, before);
    state.pieces.erase(state.pieces.begin() + index);
    return "OK REMOVE " + id;
}
