#include "app.hpp"

#include <algorithm>

namespace ranking {

int chebyshev(int x1, int y1, int x2, int y2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx > dy ? dx : dy;
}

std::vector<Entity> top_enemies(const GameState &state, int limit) {
    std::vector<Entity> candidates;
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        if (state.entities[index].kind == 'E') {
            candidates.push_back(state.entities[index]);
        }
    }
    std::sort(candidates.begin(), candidates.end(), [](const Entity &left, const Entity &right) {
        if (left.threat != right.threat) {
            return left.threat > right.threat;
        }
        if (left.hp != right.hp) {
            return left.hp > right.hp;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(candidates.size()) > limit) {
        candidates.resize(static_cast<std::size_t>(limit));
    }
    return candidates;
}

int nearest_enemy(const GameState &state) {
    int best = 999;
    bool found = false;
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        const Entity &entity = state.entities[index];
        if (entity.kind != 'E') {
            continue;
        }
        int distance = chebyshev(entity.x, entity.y, state.ship.x, state.ship.y);
        if (!found || distance < best) {
            best = distance;
            found = true;
        }
    }
    return best;
}

ThreatSummary threat_summary(const GameState &state) {
    std::vector<int> threats;
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        if (state.entities[index].kind == 'E') {
            threats.push_back(state.entities[index].threat);
        }
    }
    std::sort(threats.begin(), threats.end());
    ThreatSummary summary;
    summary.total = 0;
    summary.average = 0;
    summary.median = 0;
    summary.high = 0;
    summary.maximum = 0;
    if (threats.empty()) {
        return summary;
    }
    for (std::size_t index = 0; index < threats.size(); index += 1) {
        summary.total += threats[index];
    }
    int count = static_cast<int>(threats.size());
    summary.average = summary.total / count;
    summary.median = threats[count / 2];
    if (count % 2 == 0) {
        summary.median = (threats[count / 2 - 1] + threats[count / 2]) / 2;
    }
    for (std::size_t index = 0; index < threats.size(); index += 1) {
        if (threats[index] > summary.average) {
            summary.high += 1;
        }
    }
    summary.maximum = threats[threats.size() - 1];
    return summary;
}

}
