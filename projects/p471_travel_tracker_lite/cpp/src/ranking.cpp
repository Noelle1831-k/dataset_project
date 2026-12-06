#include "app.hpp"

// Deterministic top-K ranking with a three-part tie-break key.

bool rank_less(const Trip *left, const Trip *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->budget != right->budget) {
        return left->budget < right->budget;
    }
    return left->id < right->id;
}

std::vector<const Trip *> select_top(Store &store, int k) {
    std::vector<const Trip *> ranked;
    for (size_t i = 0; i < store.trips.size(); i += 1) {
        ranked.push_back(&store.trips[i]);
    }
    std::sort(ranked.begin(), ranked.end(), rank_less);
    if (k < static_cast<int>(ranked.size())) {
        ranked.resize(static_cast<size_t>(k));
    }
    return ranked;
}

std::vector<std::string> render_top(Store &store, int k) {
    std::vector<std::string> lines;
    std::vector<const Trip *> rows = select_top(store, k);
    int pos = 1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back("RANK " + std::to_string(pos) + " " + rows[i]->id + " " +
            std::to_string(rows[i]->score) + " " + std::to_string(rows[i]->budget));
        pos += 1;
    }
    lines.push_back("TOPN " + std::to_string(lines.size()));
    return lines;
}
