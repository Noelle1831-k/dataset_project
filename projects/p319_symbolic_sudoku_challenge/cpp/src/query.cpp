#include "app.hpp"

#include <set>

using namespace std;

static vector<vector<int>> build_peers(void) {
    vector<vector<int>> peers;
    for (int idx = 0; idx < CELLS; idx += 1) {
        int row = idx / SIZE;
        int col = idx % SIZE;
        set<int> found;
        for (int other = 0; other < SIZE; other += 1) {
            found.insert(row * SIZE + other);
            found.insert(other * SIZE + col);
        }
        int box_row = (row / 3) * 3;
        int box_col = (col / 3) * 3;
        for (int dr = 0; dr < 3; dr += 1) {
            for (int dc = 0; dc < 3; dc += 1) {
                found.insert((box_row + dr) * SIZE + box_col + dc);
            }
        }
        found.erase(idx);
        vector<int> one;
        for (int other : found) {
            one.push_back(other);
        }
        peers.push_back(one);
    }
    return peers;
}

static const vector<vector<int>> PEERS = build_peers();

vector<int> candidate_values(const vector<int> &cells, int idx) {
    vector<int> values;
    for (int symbol = 1; symbol <= 9; symbol += 1) {
        bool legal = true;
        for (int other : PEERS[idx]) {
            if (cells[other] == symbol) {
                legal = false;
                break;
            }
        }
        if (legal) {
            values.push_back(symbol);
        }
    }
    return values;
}

bool has_conflict(const vector<int> &cells, int idx, int symbol) {
    for (int other : PEERS[idx]) {
        if (cells[other] == symbol) {
            return true;
        }
    }
    return false;
}

int candidate_total(const Board &board) {
    int total = 0;
    for (int idx = 0; idx < CELLS; idx += 1) {
        if (board.cells[idx] == 0) {
            total += static_cast<int>(candidate_values(board.cells, idx).size());
        }
    }
    return total;
}

string check_status(const Board &board) {
    int conflicts = count_conflicts(board.cells);
    int empties = CELLS - filled_count(board);
    if (conflicts > 0) {
        return "CHECK invalid empties=" + to_string(empties) +
               " conflicts=" + to_string(conflicts);
    }
    if (empties == 0) {
        return "CHECK ok complete";
    }
    return "CHECK incomplete empties=" + to_string(empties) + " conflicts=0";
}

bool is_complete(const Board &board) {
    return filled_count(board) == CELLS && count_conflicts(board.cells) == 0;
}
