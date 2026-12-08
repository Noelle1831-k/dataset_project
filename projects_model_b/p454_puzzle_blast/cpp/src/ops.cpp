#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

GameState initialState(int width, int height, int colors, i64 seed) {
    GameState state;
    state.width = width;
    state.height = height;
    state.colors = colors;
    state.seed = seed;
    state.rng = seed;
    state.board.assign(height, vector<int>(width, 0));
    for (int y = 0; y < height; y += 1) {
        for (int x = 0; x < width; x += 1) {
            state.rng = nextRand(state.rng);
            state.board[y][x] = static_cast<int>((state.rng >> 8) % colors + 1);
        }
    }
    return state;
}

void refill(GameState &state) {
    for (int x = 0; x < state.width; x += 1) {
        int write = state.height - 1;
        for (int y = state.height - 1; y >= 0; y -= 1) {
            int value = state.board[y][x];
            if (value != 0) {
                state.board[write][x] = value;
                write -= 1;
            }
        }
        while (write >= 0) {
            state.rng = nextRand(state.rng);
            state.board[write][x] = static_cast<int>((state.rng >> 8) % state.colors + 1);
            write -= 1;
        }
    }
}

i64 resolve(GameState &state, int &cascades, i64 &gain) {
    i64 removed_total = 0;
    gain = 0;
    while (cascades < 64) {
        auto marked = findMatches(state);
        if (marked.empty()) break;
        cascades += 1;
        unordered_map<int, i64> colors;
        for (const auto &cell : marked) {
            int x = cell.first;
            int y = cell.second;
            int color = state.board[y][x];
            colors[color] += 1;
            state.board[y][x] = 0;
        }
        i64 count = static_cast<i64>(marked.size());
        removed_total += count;
        gain += count * 10 + (cascades - 1) * 5;
        for (const auto &entry : colors) {
            state.cleared[entry.first] += entry.second;
        }
        refill(state);
        state.total_cleared += count;
        state.max_cascade = max(state.max_cascade, cascades);
    }
    return removed_total;
}

SwapOutcome attemptSwap(GameState &state, const vector<i64> &coords, JournalLog &journal) {
    SwapOutcome outcome;
    i64 x1 = coords[0], y1 = coords[1], x2 = coords[2], y2 = coords[3];
    for (const auto &point : {make_pair(x1, y1), make_pair(x2, y2)}) {
        if (point.first < 0 || point.first >= state.width ||
            point.second < 0 || point.second >= state.height) {
            throw ProtocolError("ERR BOUNDS");
        }
    }
    if (x1 == x2 && y1 == y2) throw ProtocolError("ERR SAME_CELL");
    i64 dx = x1 > x2 ? x1 - x2 : x2 - x1;
    i64 dy = y1 > y2 ? y1 - y2 : y2 - y1;
    if (dx + dy != 1) throw ProtocolError("ERR NOT_ADJACENT");
    GameState before = cloneState(state);
    int hold = state.board[y1][x1];
    state.board[y1][x1] = state.board[y2][x2];
    state.board[y2][x2] = hold;
    if (findMatches(state).empty()) {
        state.board = before.board;
        outcome.code = "ERR NO_MATCH";
        return outcome;
    }
    journal.push(before);
    int cascades = 0;
    i64 gain = 0;
    outcome.cleared = resolve(state, cascades, gain);
    state.moves += 1;
    state.score += gain;
    state.gains.push_back(gain);
    outcome.ok = true;
    outcome.cascades = cascades;
    outcome.gain = gain;
    return outcome;
}

bool undo(GameState &state, JournalLog &journal, GameState &restored) {
    if (!journal.pop(restored)) return false;
    state = restored;
    return true;
}

}  // namespace engine
