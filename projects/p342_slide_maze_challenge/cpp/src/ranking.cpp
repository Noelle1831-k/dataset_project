#include "app.hpp"

#include <algorithm>

bool rank_cmp(const Level *left, const Level *right) {
    int leftSolved = left->status == "SOLVED" ? 0 : 1;
    int rightSolved = right->status == "SOLVED" ? 0 : 1;
    if (leftSolved != rightSolved) {
        return leftSolved < rightSolved;
    }
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->moves != right->moves) {
        return left->moves < right->moves;
    }
    return left->id < right->id;
}

std::vector<Level *> ordered_levels(Store &store) {
    std::vector<Level *> ordered;
    for (Level &level : store.levels) {
        ordered.push_back(&level);
    }
    std::sort(ordered.begin(), ordered.end(), rank_cmp);
    return ordered;
}

std::vector<std::string> rank_lines(Store &store, int top_k) {
    std::vector<std::string> lines;
    if (top_k <= 0) {
        return lines;
    }
    std::vector<Level *> ordered = ordered_levels(store);
    int count = std::min(top_k, static_cast<int>(ordered.size()));
    for (int index = 0; index < count; index += 1) {
        Level *level = ordered[index];
        std::string row = "RANK " + std::to_string(index + 1);
        row += " " + level->id + " " + level->status;
        row += " " + std::to_string(level->score);
        row += " " + std::to_string(level->moves);
        lines.push_back(row);
    }
    return lines;
}
