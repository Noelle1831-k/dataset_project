#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

i64 nextRand(i64 rng) {
    return (rng * 1103515245LL + 12345LL) & 0x7fffffffLL;
}

i64 levelFor(i64 score) {
    return score / 500 + 1;
}

GameState cloneState(const GameState &state) {
    GameState copy = state;
    copy.board.clear();
    for (const auto &row : state.board) copy.board.push_back(row);
    return copy;
}

set<pair<int, int>> findMatches(const GameState &state) {
    set<pair<int, int>> marked;
    for (int y = 0; y < state.height; y += 1) {
        int start = 0;
        while (start < state.width) {
            int color = state.board[y][start];
            int end = start + 1;
            while (end < state.width && state.board[y][end] == color) end += 1;
            if (end - start >= 3) {
                for (int x = start; x < end; x += 1) marked.insert({x, y});
            }
            start = end;
        }
    }
    for (int x = 0; x < state.width; x += 1) {
        int start = 0;
        while (start < state.height) {
            int color = state.board[start][x];
            int end = start + 1;
            while (end < state.height && state.board[end][x] == color) end += 1;
            if (end - start >= 3) {
                for (int y = start; y < end; y += 1) marked.insert({x, y});
            }
            start = end;
        }
    }
    return marked;
}

bool validColor(int value, int colors) {
    return value >= 1 && value <= colors;
}

}  // namespace engine
