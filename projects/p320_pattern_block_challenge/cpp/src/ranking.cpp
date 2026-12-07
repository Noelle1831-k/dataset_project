#include "app.hpp"

#include <algorithm>

using namespace std;

vector<Piece> top_placed(const AppState &state) {
    vector<Piece> placed;
    for (size_t i = 0; i < state.pieces.size(); ++i) {
        if (state.pieces[i].placed) {
            placed.push_back(state.pieces[i]);
        }
    }
    sort(placed.begin(), placed.end(), [](const Piece &left, const Piece &right) {
        int left_count = cell_count(left);
        int right_count = cell_count(right);
        if (left_count != right_count) {
            return left_count > right_count;
        }
        return left.id < right.id;
    });
    return placed;
}

namespace {

bool better_hint(const Hint &best, int count, const Piece &piece,
                 int x, int y, int rot) {
    if (!best.found) {
        return true;
    }
    if (count != best.count) {
        return count > best.count;
    }
    if (piece.id != best.piece.id) {
        return piece.id < best.piece.id;
    }
    if (x != best.x) {
        return x < best.x;
    }
    if (y != best.y) {
        return y < best.y;
    }
    return rot < best.rot;
}

}

Hint find_hint(const AppState &state) {
    Hint best;
    int free_cells = 0;
    for (size_t i = 0; i < state.board.size(); ++i) {
        if (state.board[i] == 0) {
            free_cells += 1;
        }
    }
    for (size_t index = 0; index < state.pieces.size(); ++index) {
        const Piece &piece = state.pieces[index];
        if (piece.placed) {
            continue;
        }
        int count = cell_count(piece);
        if (count > free_cells) {
            continue;
        }
        if (best.found) {
            if (count < best.count) {
                continue;
            }
            if (count == best.count && piece.id > best.piece.id) {
                continue;
            }
        }
        for (int x = 0; x < state.width; ++x) {
            for (int y = 0; y < state.height; ++y) {
                for (int rot = 0; rot < 4; ++rot) {
                    vector<pair<int, int> > cells = piece_cells(piece, x, y, rot);
                    if (!cells_fit(state, cells)) {
                        continue;
                    }
                    if (better_hint(best, count, piece, x, y, rot)) {
                        best.found = true;
                        best.piece = piece;
                        best.x = x;
                        best.y = y;
                        best.rot = rot;
                        best.count = count;
                    }
                }
            }
        }
    }
    return best;
}
