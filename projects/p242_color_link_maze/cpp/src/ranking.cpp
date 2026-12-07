#include "app.hpp"

std::vector<int> rank_colors(const Store &store, int top_k) {
    std::vector<std::pair<int, int> > board;
    for (int color = 1; color <= MAX_COLOR; color += 1) {
        int count = static_cast<int>(store.color_cells(color).size());
        if (count > 0) {
            board.push_back(std::make_pair(count, color));
        }
    }
    for (std::size_t i = 1; i < board.size(); i += 1) {
        std::pair<int, int> key = board[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0) {
            std::pair<int, int> other = board[j];
            bool better = other.first < key.first;
            bool tie = other.first == key.first && other.second > key.second;
            if (better || tie) {
                board[j + 1] = other;
                j -= 1;
            } else {
                break;
            }
        }
        board[j + 1] = key;
    }
    int limit = top_k;
    if (limit > static_cast<int>(board.size())) {
        limit = static_cast<int>(board.size());
    }
    std::vector<int> out;
    for (int i = 0; i < limit; i += 1) {
        out.push_back(board[i].second);
    }
    return out;
}

std::string format_top(const Store &store, int top_k) {
    std::vector<int> picked = rank_colors(store, top_k);
    if (picked.empty()) {
        return "-";
    }
    std::string text;
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        if (i > 0) {
            text += ",";
        }
        text += std::to_string(picked[i]);
    }
    return text;
}
