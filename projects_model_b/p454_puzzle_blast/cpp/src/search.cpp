#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

string filterColor(const GameState &state, int color) {
    if (!validColor(color, state.colors)) throw ProtocolError("ERR BOUNDS");
    Registry reg(state);
    i64 count = reg.countColor(color);
    return "FILTER color=" + to_string(color) + " count=" + to_string(count) +
           " pct=" + to_string(reg.basisPoints(count)) +
           " cleared=" + to_string(reg.clearedCount(color));
}

string lookupCell(const GameState &state, i64 x, i64 y) {
    if (x < 0 || x >= state.width || y < 0 || y >= state.height) {
        throw ProtocolError("ERR BOUNDS");
    }
    return "CELL x=" + to_string(x) + " y=" + to_string(y) +
           " color=" + to_string(state.board[static_cast<int>(y)][static_cast<int>(x)]);
}

vector<string> rankColors(const GameState &state, int limit) {
    if (limit < 1 || limit > state.colors) throw ProtocolError("ERR BOUNDS");
    vector<pair<int, i64>> ordered;
    for (int color = 1; color <= state.colors; color += 1) {
        auto found = state.cleared.find(color);
        i64 amount = found == state.cleared.end() ? 0 : found->second;
        ordered.push_back({color, amount});
    }
    sort(ordered.begin(), ordered.end(), [](const auto &left, const auto &right) {
        if (left.second != right.second) return left.second > right.second;
        return left.first < right.first;
    });
    vector<string> lines;
    lines.push_back("RANK k=" + to_string(limit));
    for (int index = 0; index < limit; index += 1) {
        const auto &entry = ordered[static_cast<size_t>(index)];
        lines.push_back("RANKROW pos=" + to_string(index + 1) +
                        " color=" + to_string(entry.first) +
                        " cleared=" + to_string(entry.second));
    }
    return lines;
}

}  // namespace engine
