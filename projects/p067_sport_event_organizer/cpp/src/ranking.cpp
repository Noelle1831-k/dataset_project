#include <algorithm>

#include "app.hpp"

static int score_total(const Event &event) {
    return event.home_score + event.away_score;
}

void rank_indices(const Store &state, std::vector<int> &indices) {
    std::sort(indices.begin(), indices.end(), [&state](int left, int right) {
        const Event &first = state.events[static_cast<std::size_t>(left)];
        const Event &second = state.events[static_cast<std::size_t>(right)];
        if (first.date != second.date) {
            return first.date < second.date;
        }
        return first.id < second.id;
    });
}

int rank_top_played(const Store &state) {
    int best_id = 0;
    int best_score = -1;
    for (const Event &event : state.events) {
        if (!event.played) {
            continue;
        }
        int total = score_total(event);
        if (total > best_score) {
            best_score = total;
            best_id = event.id;
        } else if (total == best_score && (best_id == 0 || event.id < best_id)) {
            best_id = event.id;
        }
    }
    return best_id;
}
