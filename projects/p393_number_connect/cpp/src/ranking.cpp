#include "app.hpp"

int rank_center_distance(const Store &store, int r, int c) {
    return std::abs(2 * r - (store.rows + 1)) + std::abs(2 * c - (store.cols + 1));
}

std::vector<Candidate> rank_candidates(const Store &store, int limit) {
    std::vector<Candidate> scored = query_candidate_cells(store);
    if (scored.empty()) {
        return scored;
    }
    int expected = query_next_value(store);
    int following = expected + 1;
    for (std::size_t index = 0; index < scored.size(); index += 1) {
        scored[index].mobility = query_mobility(store, scored[index].r, scored[index].c, following);
        scored[index].distance = rank_center_distance(store, scored[index].r, scored[index].c);
    }
    std::sort(scored.begin(), scored.end(), [](const Candidate &a, const Candidate &b) {
        if (a.mobility != b.mobility) {
            return a.mobility > b.mobility;
        }
        if (a.distance != b.distance) {
            return a.distance < b.distance;
        }
        if (a.r != b.r) {
            return a.r < b.r;
        }
        return a.c < b.c;
    });
    int take = std::min(limit, static_cast<int>(scored.size()));
    std::vector<Candidate> result;
    for (int index = 0; index < take; index += 1) {
        Candidate item = scored[index];
        item.rank = index + 1;
        result.push_back(item);
    }
    return result;
}
