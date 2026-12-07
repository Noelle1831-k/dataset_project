#include "app.hpp"

Totals subtree_totals(State &state) {
    Totals totals;
    std::size_t n = state.folders.size();
    totals.size.assign(n, 0);
    totals.files.assign(n, 0);
    for (std::size_t i = 0; i < n; i += 1) {
        totals.size[i] = state.folders[i].size;
        totals.files[i] = state.folders[i].files;
    }
    std::vector<int> order;
    order.reserve(n);
    for (std::size_t i = 0; i < n; i += 1) {
        order.push_back(static_cast<int>(i));
    }
    std::stable_sort(order.begin(), order.end(), [&state](int left, int right) {
        return folder_depth(state, state.folders[left]) > folder_depth(state, state.folders[right]);
    });
    for (std::size_t i = 0; i < order.size(); i += 1) {
        int at = order[i];
        int parent = state.folders[at].parent;
        if (parent == 0) {
            continue;
        }
        int up = folder_index(state, parent);
        if (up >= 0) {
            totals.size[up] += totals.size[at];
            totals.files[up] += totals.files[at];
        }
    }
    return totals;
}

std::vector<RankRow> ranked(State &state) {
    Totals totals = subtree_totals(state);
    std::vector<RankRow> rows;
    for (std::size_t i = 0; i < state.folders.size(); i += 1) {
        RankRow row;
        row.id = state.folders[i].id;
        row.path = folder_path(state, state.folders[i]);
        row.total = totals.size[i];
        row.files = totals.files[i];
        rows.push_back(row);
    }
    std::stable_sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        return left.path < right.path;
    });
    return rows;
}

std::vector<RankRow> top_k(State &state, long long count) {
    std::vector<RankRow> rows = ranked(state);
    std::size_t limit = rows.size();
    if (count >= 0 && static_cast<std::size_t>(count) < limit) {
        limit = static_cast<std::size_t>(count);
    }
    return std::vector<RankRow>(rows.begin(), rows.begin() + limit);
}
