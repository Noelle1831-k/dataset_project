#include "app.hpp"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

namespace {

int entity_distance(const Entity &entity, const GameState &state) {
    int dx = entity.x - state.ship.x;
    int dy = entity.y - state.ship.y;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx > dy ? dx : dy;
}

}

namespace query {

std::vector<std::string> query_state(const GameState &state) {
    std::vector<std::string> lines;
    lines.push_back(analytics::state_line(state));
    return lines;
}

std::vector<std::string> query_list(const GameState &state) {
    std::vector<Entity> entities = state.entities;
    std::sort(entities.begin(), entities.end(), [](const Entity &left, const Entity &right) {
        return left.id < right.id;
    });
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(entities.size()));
    for (std::size_t index = 0; index < entities.size(); index += 1) {
        const Entity &entity = entities[index];
        lines.push_back("ENTITY " + entity.id + " " + std::string(1, entity.kind) +
                        " x=" + std::to_string(entity.x) + " y=" + std::to_string(entity.y) +
                        " hp=" + std::to_string(entity.hp) +
                        " maxhp=" + std::to_string(entity.max_hp) +
                        " threat=" + std::to_string(entity.threat) +
                        " dist=" + std::to_string(entity_distance(entity, state)));
    }
    return lines;
}

std::vector<std::string> query_rank(const GameState &state) {
    std::vector<Entity> selected = ranking::top_enemies(state, 5);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(selected.size()));
    for (std::size_t index = 0; index < selected.size(); index += 1) {
        const Entity &entity = selected[index];
        lines.push_back("R " + std::to_string(index + 1) + " " + entity.id +
                        " threat=" + std::to_string(entity.threat) +
                        " hp=" + std::to_string(entity.hp) +
                        " dist=" + std::to_string(entity_distance(entity, state)));
    }
    return lines;
}

std::vector<std::string> query_near(const GameState &state, int x_value,
                                    int y_value, int radius) {
    std::vector<std::pair<int, int> > hits;
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        const Entity &entity = state.entities[index];
        int distance = ranking::chebyshev(entity.x, entity.y, x_value, y_value);
        if (distance <= radius) {
            hits.push_back(std::make_pair(distance, static_cast<int>(index)));
        }
    }
    std::sort(hits.begin(), hits.end(), [&state](const std::pair<int, int> &left,
                                                  const std::pair<int, int> &right) {
        if (left.first != right.first) {
            return left.first < right.first;
        }
        return state.entities[left.second].id < state.entities[right.second].id;
    });
    std::vector<std::string> lines;
    lines.push_back("NEAR " + std::to_string(hits.size()));
    for (std::size_t index = 0; index < hits.size(); index += 1) {
        const Entity &entity = state.entities[hits[index].second];
        lines.push_back("N " + entity.id + " " + std::string(1, entity.kind) +
                        " dist=" + std::to_string(hits[index].first) +
                        " hp=" + std::to_string(entity.hp));
    }
    return lines;
}

std::vector<std::string> query_stats(const GameState &state) {
    std::vector<std::string> lines;
    lines.push_back(analytics::stats_line(state));
    return lines;
}

}
