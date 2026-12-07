#include "app.hpp"

#include <algorithm>
#include <string>

using namespace std;

int board_covered(const AppState &state) {
    int covered = 0;
    for (size_t i = 0; i < state.board.size(); ++i) {
        if (state.board[i] != 0) {
            covered += 1;
        }
    }
    return covered;
}

int median_cells(const vector<Piece> &pieces) {
    if (pieces.empty()) {
        return 0;
    }
    vector<int> counts;
    for (size_t i = 0; i < pieces.size(); ++i) {
        counts.push_back(cell_count(pieces[i]));
    }
    sort(counts.begin(), counts.end());
    size_t middle = (counts.size() - 1) / 2;
    return counts[middle];
}

string stats_line(const AppState &state) {
    int pieces = static_cast<int>(state.pieces.size());
    int placed = 0;
    int total_cells = 0;
    vector<Piece> placed_list;
    for (size_t i = 0; i < state.pieces.size(); ++i) {
        if (state.pieces[i].placed) {
            placed += 1;
            total_cells += cell_count(state.pieces[i]);
            placed_list.push_back(state.pieces[i]);
        }
    }
    int covered = board_covered(state);
    int area = state.width * state.height;
    int free_cells = area - covered;
    int fill_bp = covered * 10000 / area;
    int mean_x100 = 0;
    if (placed > 0) {
        mean_x100 = total_cells * 100 / placed;
    }
    int median = median_cells(placed_list);
    return "STATS pieces=" + to_string(pieces) + " placed=" + to_string(placed) +
           " covered=" + to_string(covered) + " free=" + to_string(free_cells) +
           " fill_bp=" + to_string(fill_bp) + " mean_cells_x100=" +
           to_string(mean_x100) + " median_cells=" + to_string(median);
}
